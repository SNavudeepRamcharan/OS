from pathlib import Path
from statistics import median
from subprocess import check_output
import re
for n in (105, 100000):
    for mode in ("write", "fwrite"):
        times, counts = [], []
        for _ in range(5):
            out = check_output(["./compare", mode, str(n)], text=True)
            m = re.search(r"([\d.]+) ms, syscw=(\d+)", out)
            times.append(float(m[1])); counts.append(int(m[2]))
        assert len(set(counts)) == 1
        assert Path(mode + ".bin").read_bytes() == b"X" * n
        print(f"{n:6} {mode:6} median={median(times):8.3f} ms "
              f"syscw={counts[0]:6}  PASS (5 runs)")
    assert Path("write.bin").read_bytes() == Path("fwrite.bin").read_bytes()
