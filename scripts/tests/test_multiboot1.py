import struct
import unittest

from scripts.check_multiboot1 import MAGIC, find_header


def header(flags: int = 3) -> bytes:
    checksum = (-MAGIC - flags) & 0xFFFFFFFF
    return struct.pack("<III", MAGIC, flags, checksum)


class MultibootHeaderTests(unittest.TestCase):
    def test_accepts_valid_header_at_aligned_offset_inside_first_8k(self):
        image = b"\0" * 4096 + header()
        self.assertEqual(find_header(image), (4096, 3))

    def test_rejects_header_after_first_8k(self):
        image = b"\0" * 8192 + header()
        self.assertIsNone(find_header(image))

    def test_rejects_bad_checksum(self):
        image = struct.pack("<III", MAGIC, 3, 0) + b"\0" * 16
        self.assertIsNone(find_header(image))

    def test_rejects_unsupported_reserved_flags(self):
        image = header(0x80000003)
        self.assertIsNone(find_header(image))

    def test_rejects_truncated_header(self):
        image = struct.pack("<II", MAGIC, 3)
        self.assertIsNone(find_header(image))

    def test_requires_complete_aout_kludge_header(self):
        image = header(0x00010003)
        self.assertIsNone(find_header(image))
        self.assertEqual(find_header(image + b"\0" * 20), (0, 0x00010003))


if __name__ == "__main__":
    unittest.main()
