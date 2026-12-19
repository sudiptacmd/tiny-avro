"""Pack actual-size PNGs as a Windows icon, using DIBs for small sizes."""
import struct
import subprocess
import sys
from pathlib import Path

images = []
for filename in sys.argv[2:]:
    data = Path(filename).read_bytes()
    size, height = struct.unpack_from(">II", data, 16)
    assert size == height and 0 < size <= 256
    if size <= 48:
        ico = subprocess.check_output(["magick", filename, "-depth", "8", "ico:-"])
        length, start = struct.unpack_from("<II", ico, 14)
        data = ico[start:start+length]
    images.append((size, data))

with open(sys.argv[1], "wb") as output:
    output.write(struct.pack("<HHH", 0, 1, len(images)))
    offset = 6 + 16 * len(images)
    for size, data in images:
        output.write(struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0,
                                 1, 32, len(data), offset))
        offset += len(data)
    for _, data in images:
        output.write(data)
