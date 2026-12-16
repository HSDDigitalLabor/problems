from pathlib import Path

import check50
import check50.py
import numpy as np
import scipy.fft

FILE_NAME = "jpeg.py"
IMAGE_FILE = "Red_Apple_512px_sw.bmp"
QUALITY_FACTOR = 1


@check50.check()
def exists():
    """jpeg.py exists"""
    check50.exists(FILE_NAME)
    check50.include(f"checks/{IMAGE_FILE}")


@check50.check(exists)
def compiles():
    """jpeg.py compiles"""
    check50.py.compile(FILE_NAME)


@check50.check(compiles)
def has_functions():
    """apply_dct, quantize, and apply_idct functions defined"""
    module = check50.py.import_(FILE_NAME)
    for func_name in ("apply_dct", "quantize", "apply_idct"):
        if not hasattr(module, func_name):
            msg = f"Function `{func_name}` not found in {FILE_NAME}"
            raise check50.Failure(msg)


@check50.check(has_functions)
def test_apply_dct():
    """apply_dct calculates 2D-DCT-II (norm='backward') correctly"""
    module = check50.py.import_(FILE_NAME)

    blocks = [
        np.zeros((8, 8), dtype=np.float32),
        np.full((8, 8), 10.0, dtype=np.float32),
        np.arange(64, dtype=np.float32).reshape(8, 8) - 32.0,
    ]

    for block in blocks:
        result = module.apply_dct(block)
        expected = scipy.fft.dctn(block, type=2, norm="backward")

        if result is None:
            raise check50.Failure("apply_dct returned None")
        if result.shape != (8, 8):
            raise check50.Mismatch(
                "(8, 8)",
                str(result.shape),
                help="apply_dct should return an 8x8 array",
            )
        if not np.allclose(result, expected, atol=1e-4):
            raise check50.Mismatch(
                f"DC={expected[0, 0]:.2f}",
                f"DC={result[0, 0]:.2f}",
                help="Check scipy.fft.dctn parameters (type=2, norm='backward')",
            )


@check50.check(has_functions)
def test_quantize():
    """quantize divides element-wise by q_table and rounds correctly"""
    module = check50.py.import_(FILE_NAME)
    q_table = module.JPEG_QUANT_TABLE * QUALITY_FACTOR

    dct_block = np.arange(-32, 32, dtype=np.float32).reshape(8, 8) * 10.0
    result = module.quantize(dct_block, q_table)
    expected = np.round(dct_block / q_table)

    if result is None:
        raise check50.Failure("quantize returned None")
    if not np.array_equal(result, expected):
        raise check50.Mismatch(
            str(expected[0, :4]),
            str(result[0, :4]),
            help="quantize should compute np.round(dct_block / q_table)",
        )


@check50.check(has_functions)
def test_apply_idct():
    """apply_idct inverts 2D-DCT-II (norm='backward') correctly"""
    module = check50.py.import_(FILE_NAME)
    spatial_block = np.arange(64, dtype=np.float32).reshape(8, 8) - 32.0
    dct_block = scipy.fft.dctn(spatial_block, type=2, norm="backward")

    result = module.apply_idct(dct_block)
    expected = scipy.fft.idctn(dct_block, type=2, norm="backward")

    if result is None:
        raise check50.Failure("apply_idct returned None")
    if not np.allclose(result, expected, atol=1e-4):
        raise check50.Mismatch(
            f"{expected[0, 0]:.2f}",
            f"{result[0, 0]:.2f}",
            help="Check scipy.fft.idctn parameters (type=2, norm='backward')",
        )


@check50.check(has_functions)
def test_pipeline_qfactor_1():
    """full JPEG pipeline on Red_Apple_512px_sw.bmp with quality_factor=1"""
    module = check50.py.import_(FILE_NAME)
    original = module.load_grayscale_image(IMAGE_FILE)
    blocks, shape = module.split_into_blocks(original)
    q_table = module.JPEG_QUANT_TABLE * QUALITY_FACTOR

    student_blocks = []
    student_zeros = 0
    expected_blocks = []
    expected_zeros = 0

    for block in blocks:
        s_dct = module.apply_dct(block)
        s_q = module.quantize(s_dct, q_table)
        student_zeros += int(np.sum(s_q == 0))
        student_blocks.append(module.apply_idct(s_q * q_table))

        e_dct = scipy.fft.dctn(block, type=2, norm="backward")
        e_q = np.round(e_dct / q_table)
        expected_zeros += int(np.sum(e_q == 0))
        expected_blocks.append(scipy.fft.idctn(e_q * q_table, type=2, norm="backward"))

    if student_zeros != expected_zeros:
        raise check50.Mismatch(
            str(expected_zeros),
            str(student_zeros),
            help=f"Zero-coefficient count mismatch on {IMAGE_FILE} (quality_factor={QUALITY_FACTOR})",
        )

    student_img = module.merge_blocks(student_blocks, shape)
    expected_img = module.merge_blocks(expected_blocks, shape)

    if not np.allclose(student_img, expected_img, atol=1e-3):
        raise check50.Failure(
            f"Reconstructed image does not match reference for quality_factor={QUALITY_FACTOR}"
        )


@check50.check(test_pipeline_qfactor_1)
def test_output_png():
    """running jpeg.py creates ergebnis.png"""
    check50.run(f"python3 {FILE_NAME}").exit(0)
    if not Path("ergebnis.png").is_file():
        raise check50.Failure("ergebnis.png was not created")