"""Usage: python3 tests/idle-linux.py PID [seconds]. Read-only sampling."""
import sys
import time
from pathlib import Path

root = Path("/proc") / str(int(sys.argv[1]))
seconds = int(sys.argv[2]) if len(sys.argv) > 2 else 60
assert (root / "exe").resolve().name == "tiny-avro"


def snapshot():
    cpu = switches = 0
    for thread in (root / "task").iterdir():
        run, _, runs = map(int, (thread / "schedstat").read_text().split())
        cpu += run
        switches += runs
    mem = {}
    for line in (root / "smaps_rollup").read_text().splitlines()[1:]:
        key, count, _ = line.split()
        mem[key[:-1]] = int(count)
    io = dict(line.split(": ") for line in (root / "io").read_text().splitlines())
    print(f"RSS {mem['Rss']} KiB, PSS {mem['Pss']} KiB, "
          f"private {mem['Private_Clean'] + mem['Private_Dirty']} KiB")
    return time.monotonic(), cpu, switches, int(io["read_bytes"]), int(io["write_bytes"])


start = snapshot()
time.sleep(seconds)
elapsed, ns, switches, reads, writes = (b-a for a, b in zip(start, snapshot()))
print(f"{elapsed:.2f} seconds, {ns/1e6:.6f} ms CPU, {ns/elapsed/1e7:.6f}% of one core, "
      f"{switches} scheduled runs, {reads} bytes disk read, {writes} bytes disk written")
