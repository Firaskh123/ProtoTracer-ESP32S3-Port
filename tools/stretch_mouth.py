#!/usr/bin/env python3
# [CUSTOM - Firaskh123 fork] Lengthen the mouth of data/universal_face.json toward the front (snoot).
# Usage: python tools/stretch_mouth.py <original universal_face.json> <output> <factor>
# The mouth vertices are the ones the "MouthS" morph moves. They are stretched along x about the
# mouth's back end, so the back end stays put and the front end moves forward. factor 1.0 = unchanged.
import json, sys

src, dst, k = sys.argv[1], sys.argv[2], float(sys.argv[3])
d = json.load(open(src, encoding="utf-8"))
mouth = next(m for m in d["morphs"] if m["name"] == "MouthS")["indices"]
v = d["vertices"]
anchor = min(v[3 * i] for i in mouth)
for i in mouth:
    v[3 * i] = round(anchor + (v[3 * i] - anchor) * k, 5)
with open(dst, "w", encoding="utf-8", newline="\n") as f:
    json.dump(d, f, indent=2)
print("anchor x = %.3f, mouth vertices = %d, factor = %.3f" % (anchor, len(mouth), k))
