import time
from pathlib import Path

GENERATOR_POLYNOM = 0x04C11DB7
IMAGE_FILE = "Red_Apple_128px.bmp"


def _build_table() -> list[int]:
    """Vorgegebene Hilfsfunktion: Erzeugt die 256-Einträge-Lookup-Table."""
    table = []
    for byte in range(256):
        crc = byte << 24
        for _ in range(8):
            if crc & 0x80000000:
                crc = ((crc << 1) & 0xFFFFFFFF) ^ GENERATOR_POLYNOM
            else:
                crc = (crc << 1) & 0xFFFFFFFF
        table.append(crc)
    return table


# Vorgegebene Lookup-Table (256 Einträge) für crc_fast
CRC_TABLE = _build_table()


def crc_slow(data: bytes) -> int:
    """Berechnet die CRC-32-Prüfsumme bitweise (MSB zuerst)."""
    crc = 0
    # TODO: Implementiere die bitweise Berechnung
    raise NotImplementedError


def crc_fast(data: bytes) -> int:
    """Berechnet die CRC-32-Prüfsumme byteweise mit CRC_TABLE."""
    crc = 0
    # TODO: Implementiere die byteweise Berechnung
    raise NotImplementedError


def main() -> None:
    data = Path(IMAGE_FILE).read_bytes()

    t0 = time.perf_counter()
    res_slow = crc_slow(data)
    t_slow = time.perf_counter() - t0

    t0 = time.perf_counter()
    res_fast = crc_fast(data)
    t_fast = time.perf_counter() - t0

    print(f"crc_slow: 0x{res_slow:08X} ({t_slow * 1000:.2f} ms)")
    print(f"crc_fast: 0x{res_fast:08X} ({t_fast * 1000:.2f} ms)")
    print(f"Zeitunterschied der Berechnung: {t_slow / t_fast:.2f}x")


if __name__ == "__main__":
    main()