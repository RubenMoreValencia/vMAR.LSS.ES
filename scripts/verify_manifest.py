"""Verify the byte-exact Spanish resource snapshot. Standard library only."""
import hashlib
import json
from pathlib import Path
import sys

root = Path(sys.argv[1]).resolve()
manifest = json.loads((root / "manifest.json").read_text(encoding="utf-8"))
assert manifest["schema_version"] == "lss.resources.v1"
assert manifest["language"] == "es"
for item in manifest["files"]:
    path = root / "resources" / "es" / item["name"]
    data = path.read_bytes()
    assert len(data) == item["bytes"], path
    assert hashlib.sha256(data).hexdigest() == item["sha256"], path
print(f"LSS-H03 SHA-256 PASS: {len(manifest['files'])} files")
