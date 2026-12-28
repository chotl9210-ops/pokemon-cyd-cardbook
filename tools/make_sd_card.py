#!/usr/bin/env python3
"""Download PokeAPI pixel sprites and convert them to SD-card .bin files.

Usage:
    pip install Pillow
    python tools/make_sd_card.py

Output: sd/poke/*.bin  -> copy the whole "poke" folder to the SD card root.
Sprites are downloaded from PokeAPI for your own use; they are not
redistributed with this project.
"""
import io, os, re, struct, urllib.request
from concurrent.futures import ThreadPoolExecutor
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
header = open(os.path.join(ROOT, "src", "forms.h"), encoding="utf-8").read()
entries = [(int(n), int(sid), int(f)) for n, sid, f in
           re.findall(r"\{(\d+),(\d+),(\d+)\}", header)]
out = os.path.join(ROOT, "sd", "poke")
os.makedirs(out, exist_ok=True)
print(f"{len(entries)} sprites to make")

def job(entry):
    num, sprite_id, form = entry
    name = f"{num:04d}.bin" if form == 0 else f"{num:04d}f{form}.bin"
    path = os.path.join(out, name)
    if os.path.exists(path) and os.path.getsize(path) == 48 * 48 * 2:
        return name, True, ""
    url = f"https://raw.githubusercontent.com/PokeAPI/sprites/master/sprites/pokemon/{sprite_id}.png"
    try:
        req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        data = urllib.request.urlopen(req, timeout=30).read()
        im = Image.open(io.BytesIO(data)).convert("RGBA").resize((48, 48), Image.NEAREST)
        buf = bytearray()
        for r, g, b, a in im.getdata():
            v = 0xF81F if a < 128 else ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
            buf += struct.pack("<H", v)
        open(path, "wb").write(buf)
        return name, True, ""
    except Exception as ex:
        return name, False, str(ex)

fails = []
with ThreadPoolExecutor(8) as ex:
    for name, ok, err in ex.map(job, entries):
        if not ok:
            fails.append((name, err))
print(f"done: {len(entries) - len(fails)} ok, {len(fails)} failed")
for name, err in fails:
    print("FAIL", name, err)
print("Copy the sd/poke folder to the root of your SD card.")
