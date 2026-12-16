import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import scipy.fft
from PIL import Image

# Standard JPEG-Quantisierungstabelle für Helligkeit (Luminanz)
JPEG_QUANT_TABLE = np.array([
    [16, 11, 10, 16, 24, 40, 51, 61],
    [12, 12, 14, 19, 26, 58, 60, 55],
    [14, 13, 16, 24, 40, 57, 69, 56],
    [14, 17, 22, 29, 51, 87, 80, 62],
    [18, 22, 37, 56, 68, 109, 103, 77],
    [24, 35, 55, 64, 81, 104, 113, 92],
    [49, 64, 78, 87, 103, 121, 120, 101],
    [72, 92, 95, 98, 112, 100, 103, 99],
], dtype=np.float32)


def load_grayscale_image(filepath):
    """Lädt ein Bild als S/W-Bild (Graustufen) und gibt es als float32-Array zurück."""
    img = Image.open(filepath).convert("L")
    return np.array(img, dtype=np.float32)


def split_into_blocks(image):
    """Teilt das Bild in 8x8-Blöcke auf und führt das Level-Shifting (-128) durch."""
    h, w = image.shape
    assert h % 8 == 0 and w % 8 == 0, "Bilddimensionen müssen durch 8 teilbar sein!"

    blocks = []
    for i in range(0, h, 8):
        for j in range(0, w, 8):
            block = image[i : i + 8, j : j + 8] - 128.0
            blocks.append(block)

    return np.array(blocks), image.shape


def merge_blocks(blocks, original_shape):
    """Fügt 8x8-Blöcke wieder zu einem Bild zusammen (inkl. +128 und Clipping)."""
    h, w = original_shape
    reconstructed = np.zeros((h, w), dtype=np.float32)

    idx = 0
    for i in range(0, h, 8):
        for j in range(0, w, 8):
            reconstructed[i : i + 8, j : j + 8] = blocks[idx] + 128.0
            idx += 1

    return np.clip(reconstructed, 0, 255)


# =====================================================================
# Vorbereitungsaufgabe Praktikum (Grundlagen der Bildkompression)
# =====================================================================

def apply_dct(block):
    """2D-DCT Typ II auf einen 8x8-Block (block) anwenden"""
    # TODO: 2D-DCT des Typs II mit scipy wie in der Vorlesung beschrieben anwenden und als "return"-Wert zurückgeben
    return



def quantize(dct_block, q_table):
    """Quantisierung die DCT-Koeffizienten (dct_block) mithilfe der Quantisierungstabelle (q_table)"""
    # TODO: dct_block elementweise durch q_table teilen, mit np.round runden und als "return"-Wert zurückgeben
    return



def apply_idct(dct_block):
    """Inverse des Typs II auf einen 8x8-Block (dct_block) anwenden"""
    # TODO: Inverse 2D-DCT des Typs II mit scipy wie in der Vorlesung beschrieben anwenden und als "return"-Wert zurückgeben
    return


# ===========================================================================================
# main() gegeben, quality_factor ändern, Ausgabe als "ergebnis.png" Bilddatei im Arbeitsverz.
# ===========================================================================================

def main():
    # 1. S/W-Bild laden
    original = load_grayscale_image("Red_Apple_512px_sw.bmp")

    # 2. In 8x8-Blöcke zerlegen
    blocks, shape = split_into_blocks(original)

    # Quantisierungstabelle skalieren (höher = stärkere Kompression)
    quality_factor = 1  # Zum Testen z. B. 1, 10, 25, 50, 100, 150, 300, 500
    q_table = JPEG_QUANT_TABLE * quality_factor

    # 3. Verarbeitung: DCT -> Quantisierung -> Dequantisierung -> IDCT
    reconstructed_blocks = []
    zero_count = 0
    total_coeffs = blocks.size

    for block in blocks:
        dct_block = apply_dct(block)
        q_block = quantize(dct_block, q_table)

        # Anzahl der Elemente == 0 in diesem Block zählen
        zero_count += int(np.sum(q_block == 0))

        # Dequantisierung (vorgegeben)
        dequant_block = q_block * q_table

        spatial_block = apply_idct(dequant_block)
        reconstructed_blocks.append(spatial_block)

    # Kompressionsergebnis in der Konsole ausgeben
    zero_percent = (zero_count / total_coeffs) * 100
    print(f"Quality-Faktor: {quality_factor}")
    print(f"Koeffizienten gleich 0: {zero_count} von {total_coeffs} ({zero_percent:.2f} %)")

    # 4. Bild wieder zusammensetzen
    reconstructed = merge_blocks(reconstructed_blocks, shape)

    # 5. Ergebnis anzeigen
    plt.figure(figsize=(10, 5))
    plt.subplot(1, 2, 1)
    plt.imshow(original, cmap="gray", vmin=0, vmax=255)
    plt.title("Original (S/W)")
    plt.axis("off")

    plt.subplot(1, 2, 2)
    plt.imshow(reconstructed, cmap="gray", vmin=0, vmax=255)
    plt.title(f"Rekonstruiert (Q.-Faktor={quality_factor}, Anteil Nullen={zero_percent:.1f} %)")
    plt.axis("off")

    plt.tight_layout()
    plt.savefig("ergebnis.png", dpi=150)
    plt.close()


if __name__ == "__main__":
    main()