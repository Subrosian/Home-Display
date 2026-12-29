"""Copy ESPHome's Wi-Fi setup page (captive_portal) into components/ and add "Show password".

Re-run after upgrading ESPHome:  .venv/bin/python tools/make_setup_page.py
"""
import gzip
import re
import shutil
from pathlib import Path

import esphome

SRC = Path(esphome.__file__).parent / "components" / "captive_portal"
DST = Path(__file__).resolve().parent.parent / "components" / "captive_portal"

OLD = "<input id=psk name=psk length=64 type=password placeholder=Password><br>"
NEW = (
    "<input id=psk name=psk length=64 type=password placeholder=Password "
    "autocapitalize=none autocorrect=off autocomplete=off spellcheck=false><br>"
    "<label><input type=checkbox style=width:auto "
    "onclick=\"document.getElementById('psk').type=this.checked?'text':'password'\"> Show password</label><br>"
)

header = (SRC / "captive_index.h").read_text()
match = re.search(r"(INDEX_GZ\[\] PROGMEM = \{)(.*?)(\};)", header, re.S)
page = gzip.decompress(bytes(int(b, 16) for b in re.findall(r"0x[0-9a-f]{2}", match[2]))).decode()
if page.count(OLD) != 1:
    raise SystemExit("ESPHome changed its setup page; update OLD/NEW in this script.")
data = gzip.compress(page.replace(OLD, NEW).encode(), 9, mtime=0)
rows = [", ".join(f"0x{b:02x}" for b in data[i : i + 19]) for i in range(0, len(data), 19)]
header = header[: match.start(2)] + "\n    " + ",\n    ".join(rows) + header[match.start(3) :]

shutil.copytree(SRC, DST, dirs_exist_ok=True, ignore=shutil.ignore_patterns("__pycache__"))
header = header.replace(
    "#pragma once\n",
    "#pragma once\n// Modified for Home Display: \"Show password\" box added by tools/make_setup_page.py (2026-12-29).\n"
    "// Copyright (c) 2019 ESPHome, GPLv3. See LICENSES/ESPHome.txt.\n",
    1,
)
(DST / "captive_index.h").write_text(header)
print(f"Wrote {DST} ({len(data)} byte page)")
