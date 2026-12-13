#!/usr/bin/env python3
"""Inkdeck: fetches Nayuki's QR Code generator, the C++ version (MIT, https://github.com/nayuki/QR-Code-generator),
for the QR codes of the Wi-Fi screen (src/ui/QrCode.*), into src/ui/qr/ unchanged.

    python scripts/import_qrcodegen.py           # fetch when missing (a no-op once the files are there)
    python scripts/import_qrcodegen.py --force   # fetch again

The C++ version, not the C one: it includes only C++ standard headers (<vector>, <cstdint>, ...), which is what
scripts/check_layers.py allows under src/. Tag v1.8.0. The SHA-256 of each file is written to
src/ui/qr/SHA256SUMS on the first fetch and checked on every later one. The licence travels in the files' headers.
"""
import hashlib
import io
import os
import sys
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "src", "ui", "qr")
TAG = "v1.8.0"
URL = "https://raw.githubusercontent.com/nayuki/QR-Code-generator/{tag}/cpp/{name}"
FILES = ["qrcodegen.hpp", "qrcodegen.cpp"]


def read_sums(path):
    sums = {}
    if os.path.exists(path):
        with io.open(path, encoding="utf-8") as f:
            for line in f:
                parts = line.split()
                if len(parts) == 2:
                    sums[parts[1]] = parts[0]
    return sums


def main():
    force = "--force" in sys.argv
    os.makedirs(OUT, exist_ok=True)
    if not force and all(os.path.exists(os.path.join(OUT, n)) for n in FILES):
        print("import_qrcodegen: src/ui/qr is there (%s)" % TAG)
        return
    sums_path = os.path.join(OUT, "SHA256SUMS")
    known = read_sums(sums_path)
    sums = {}
    for name in FILES:
        url = URL.format(tag=TAG, name=name)
        try:
            with urllib.request.urlopen(url, timeout=60) as r:
                data = r.read()
        except Exception as e:
            raise SystemExit("import_qrcodegen: could not fetch %s (%s)" % (url, e))
        digest = hashlib.sha256(data).hexdigest()
        if name in known and known[name] != digest:
            raise SystemExit("import_qrcodegen: %s differs from the file fetched before; not used" % url)
        sums[name] = digest
        with open(os.path.join(OUT, name), "wb") as f:
            f.write(data)
        print("import_qrcodegen: %s (%d bytes)" % (name, len(data)))
    with io.open(sums_path, "w", encoding="utf-8", newline="\n") as f:
        for name, digest in sums.items():
            f.write("%s %s\n" % (digest, name))


if __name__ == "__main__":
    main()
