import csv
import io
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

cli, root = sys.argv[1], Path(sys.argv[2])
files = sorted(root.glob("*.csv"))
assert len(files) == 5
expected = [1018, 1018, 1018, 60, 278]
for i, path in enumerate(files):
    with path.open(encoding="utf-8-sig", newline="") as f:
        original = list(csv.reader(f))
    exported = subprocess.check_output([cli, str(root), "--dump", str(i)]).decode("utf-8")
    actual = list(csv.reader(io.StringIO(exported, newline="")))
    assert actual == original, path
    assert len(actual) - 1 == expected[i], path

def bad_case(index, change, status):
    with tempfile.TemporaryDirectory() as tmp:
        dst = Path(tmp) / "es"
        shutil.copytree(root, dst)
        path = dst / files[index].name
        path.write_bytes(change(path.read_bytes()))
        p = subprocess.run([cli, str(dst)], capture_output=True)
        assert p.returncode != 0 and status.encode() in p.stderr, p.stderr

bad_case(0, lambda b: b.replace(b"id_palabra", b"id_invalido", 1), "schema")
bad_case(0, lambda b: b.replace(b"P0002,", b"P0001,", 1), "duplicate")
bad_case(1, lambda b: b.replace(b"P0001,", b"P9999,", 1), "reference")
bad_case(4, lambda b: b.replace(b"P0130,", b"P9999,", 1), "reference")
bad_case(2, lambda b: b + b"\xff", "encoding")
bad_case(3, lambda b: b + b'"unterminated', "csv")
print("LSS-H03 CSV parity and negative tests PASS")
