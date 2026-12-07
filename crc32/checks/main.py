import time
import tokenize
from pathlib import Path

import check50
import check50.py

FILE_NAME = "crc32.py"
IMAGE_FILE = "Red_Apple_128px.bmp"
GENERATOR_POLYNOM = 0x04C11DB7
EXPECTED_BMP_CRC = 0x074E9BDF


@check50.check()
def exists():
    """crc32.py exists"""
    check50.exists(FILE_NAME)
    check50.include(f"checks/{IMAGE_FILE}")


@check50.check(exists)
def compiles():
    """crc32.py compiles"""
    check50.py.compile(FILE_NAME)


@check50.check(compiles)
def has_functions():
    """crc_slow and crc_fast functions defined"""
    module = check50.py.import_(FILE_NAME)
    for func_name in ("crc_slow", "crc_fast"):
        if not hasattr(module, func_name):
            msg = f"Function `{func_name}` not found in {FILE_NAME}"
            raise check50.Failure(msg)


@check50.check(has_functions)
def test_empty():
    """returns 0x00000000 on empty bytes"""
    module = check50.py.import_(FILE_NAME)
    for func_name in ("crc_slow", "crc_fast"):
        result = getattr(module, func_name)(b"")
        if result != 0x00000000:
            raise check50.Mismatch(
                "0x00000000",
                f"0x{result:08X}",
                help=f"{func_name}(b'') should return 0x00000000",
            )


@check50.check(has_functions)
def test_zero_bytes():
    """returns 0x00000000 on zero bytes"""
    module = check50.py.import_(FILE_NAME)
    for payload in (b"\x00", b"\x00\x00\x00\x00"):
        for func_name in ("crc_slow", "crc_fast"):
            result = getattr(module, func_name)(payload)
            if result != 0x00000000:
                raise check50.Mismatch(
                    "0x00000000",
                    f"0x{result:08X}",
                    help=f"{func_name}({payload!r}) should return 0x00000000",
                )


@check50.check(has_functions)
def test_single_bytes():
    """calculates single bytes (0x01, 0x02, 0x04) correctly"""
    module = check50.py.import_(FILE_NAME)
    cases = [
        (b"\x01", GENERATOR_POLYNOM),
        (b"\x02", 0x09823B6E),
        (b"\x04", 0x130476DC),
    ]
    for payload, expected in cases:
        for func_name in ("crc_slow", "crc_fast"):
            result = getattr(module, func_name)(payload)
            if result != expected:
                raise check50.Mismatch(
                    f"0x{expected:08X}",
                    f"0x{result:08X}",
                    help=f"{func_name}({payload!r}) failed",
                )


@check50.check(has_functions)
def test_bmp_slow():
    """crc_slow calculates Red_Apple_128px.bmp correctly"""
    module = check50.py.import_(FILE_NAME)
    data = Path(IMAGE_FILE).read_bytes()
    result = module.crc_slow(data)
    if result != EXPECTED_BMP_CRC:
        raise check50.Mismatch(
            f"0x{EXPECTED_BMP_CRC:08X}",
            f"0x{result:08X}",
            help=f"crc_slow failed on {IMAGE_FILE}",
        )


@check50.check(has_functions)
def test_bmp_fast():
    """crc_fast calculates Red_Apple_128px.bmp correctly"""
    module = check50.py.import_(FILE_NAME)
    data = Path(IMAGE_FILE).read_bytes()
    result = module.crc_fast(data)
    if result != EXPECTED_BMP_CRC:
        raise check50.Mismatch(
            f"0x{EXPECTED_BMP_CRC:08X}",
            f"0x{result:08X}",
            help=f"crc_fast failed on {IMAGE_FILE}",
        )


@check50.check(test_bmp_slow)
@check50.check(test_bmp_fast)
def test_efficiency():
    """crc_fast is faster than crc_slow on Red_Apple_128px.bmp"""
    module = check50.py.import_(FILE_NAME)
    data = Path(IMAGE_FILE).read_bytes()

    t0 = time.perf_counter()
    res_slow = module.crc_slow(data)
    t_slow = time.perf_counter() - t0

    t0 = time.perf_counter()
    res_fast = module.crc_fast(data)
    t_fast = time.perf_counter() - t0

    if res_slow != res_fast:
        raise check50.Mismatch(f"0x{res_slow:08X}", f"0x{res_fast:08X}")

    if t_fast >= t_slow:
        msg = (
            f"crc_fast ({t_fast * 1000:.2f} ms) was not faster than "
            f"crc_slow ({t_slow * 1000:.2f} ms)"
        )
        raise check50.Failure(msg)


@check50.check(has_functions)
def no_forbidden_modules():
    """does not use forbidden CRC libraries"""
    forbidden_tokens = {"zlib", "binascii", "crcmod"}

    with Path(FILE_NAME).open() as f:
        tokens = list(tokenize.generate_tokens(f.readline))

        for tok_type, tok_string, _, _, _ in tokens:
            if tok_type in (tokenize.COMMENT, tokenize.STRING):
                continue

            if tok_string in forbidden_tokens:
                msg = f"Found forbidden token '{tok_string}' in your code"
                raise check50.Failure(msg)