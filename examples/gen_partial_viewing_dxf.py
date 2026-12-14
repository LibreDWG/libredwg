#!/usr/bin/env python3
"""Synthesize an OBJECT_PTR or a PARTIAL_VIEWING_INDEX into a r2018 DXF of
dwgadd, as ODA writes them.

Generates test/test-data/2018/{object_ptr,partial_viewing_index}.dxf:

  cat >base.dwgadd <<EOD
  version 2018
  line (0 0 0) (10 5 0)
  circle (2 3 0) 1
  EOD
  dwgadd -o base.dwg base.dwgadd
  dwg2dxf -y -o base.dxf base.dwg
  for t in OBJECT_PTR PARTIAL_VIEWING_INDEX; do
    t1=$(echo $t | tr A-Z a-z)
    gen_partial_viewing_dxf.py base.dxf full.dxf $t
    reduce_dxf.py full.dxf $t1.dxf $t
  done

The OBJECT_PTR (CAseDLPNTableRecord of ASE) has no fields. The
PARTIAL_VIEWING_INDEX has no DXF form: ODA writes it as an
ACAD_PROXY_OBJECT with its DWG data, the extents of the indexed entities,
and reads it back as such. Both are owned by the NOD.
"""

import struct
import sys

src, dst, which = sys.argv[1], sys.argv[2], sys.argv[3]
lines = open(src, "rb").read().decode("latin1").replace("\r", "").split("\n")
pairs = [(lines[i].strip(), lines[i + 1]) for i in range(0, len(lines) - 1, 2)]


def get(rec, code):
    for c, v in rec:
        if c == code:
            return v.strip()
    return None


def records(ps):
    idx = [i for i, (c, _) in enumerate(ps) if c == "0"]
    return list(zip(idx, idx[1:] + [len(ps)]))


seed = int(
    [
        pairs[i + 1][1]
        for i, (c, v) in enumerate(pairs)
        if c == "9" and v.strip() == "$HANDSEED"
    ][0].strip(),
    16,
)
h = "%X" % seed

# the entities to index, with their extents
ents = []
for s, e in records(pairs):
    rec = pairs[s:e]
    typ = rec[0][1].strip()
    if typ == "LINE":
        p = [float(get(rec, c)) for c in ("10", "20", "30", "11", "21", "31")]
        ents.append(
            (
                get(rec, "5"),
                [min(p[0], p[3]), min(p[1], p[4]), min(p[2], p[5])],
                [max(p[0], p[3]), max(p[1], p[4]), max(p[2], p[5])],
            )
        )
    elif typ == "CIRCLE":
        x, y, z, r = [float(get(rec, c)) for c in ("10", "20", "30", "40")]
        ents.append((get(rec, "5"), [x - r, y - r, z], [x + r, y + r, z]))


class Bits:
    """the DWG bitcodes, MSB first"""

    def __init__(self):
        self.b = ""

    def raw(self, value, n):
        self.b += format(value, "0%db" % n)

    def bytes_le(self, data):
        for byte in data:
            self.raw(byte, 8)

    def BL(self, v):
        if v == 0:
            self.b += "10"
        elif v < 256:
            self.b += "01"
            self.raw(v, 8)
        else:
            self.b += "00"
            self.bytes_le(struct.pack("<I", v))

    def B(self, v):
        self.b += "1" if v else "0"

    def BD(self, v):
        if v == 0.0:
            self.b += "10"
        elif v == 1.0:
            self.b += "01"
        else:
            self.b += "00"
            self.bytes_le(struct.pack("<d", v))

    def hex(self):
        b = self.b + "0" * (-len(self.b) % 8)
        return "".join("%02X" % int(b[i : i + 8], 2) for i in range(0, len(b), 8))


if which == "OBJECT_PTR":
    cls = [
        ("0", "CLASS"),
        ("1", "OBJECT_PTR"),
        ("2", "CAseDLPNTableRecord"),
        ("3", "ASE-LPNTableRecord"),
        ("90", "        1"),
        ("91", "        1"),
        ("280", "     0"),
        ("281", "     0"),
    ]
    key = "ASE_INDEX_DICTIONARY"
    obj = [("0", "OBJECT_PTR"), ("5", h)]
elif which == "PARTIAL_VIEWING_INDEX":
    cls = [
        ("0", "CLASS"),
        ("1", "PARTIAL_VIEWING_INDEX"),
        ("2", "OdDbPartialViewingIndex"),
        ("3", "ObjectDBX Classes"),
        ("90", "        0"),
        ("91", "        1"),
        ("280", "     1"),
        ("281", "     0"),
    ]
    key = "ACAD_PARTIAL_VIEWING_INDEX"
    bits = Bits()
    bits.BL(len(ents))
    if ents:
        bits.B(1)
    for _, lo, hi in ents:
        for v in lo + hi:
            bits.BD(v)
    obj = [("0", "ACAD_PROXY_OBJECT"), ("5", h)]
else:
    sys.exit("OBJECT_PTR or PARTIAL_VIEWING_INDEX")

out = []
nod = None
for s, e in records(pairs):
    rec = pairs[s:e]
    if rec[0][1].strip() == "DICTIONARY" and nod is None:
        nod = get(rec, "5")
        rec = rec + [("3", key), ("350", h)]
    out += rec
obj += [("102", "{ACAD_REACTORS"), ("330", nod), ("102", "}"), ("330", nod)]
if which == "PARTIAL_VIEWING_INDEX":
    # the class number is the position in the CLASSES
    ncls = sum(1 for c, v in out if c == "0" and v.strip() == "CLASS")
    obj += [
        ("100", "AcDbProxyObject"),
        ("90", "      499"),
        # the drawing format of the data, r2018
        ("91", "      %d" % (500 + ncls)),
        ("95", "       33"),
        ("70", "     0"),
        ("93", "      %d" % len(bits.b)),
    ]
    data = bits.hex()
    obj += [("310", data[i : i + 254]) for i in range(0, len(data), 254)]
    obj += [("340", ent) for ent, _, _ in ents]
    obj += [("94", "        0")]

i = [n for n, (c, v) in enumerate(out) if c == "2" and v.strip() == "CLASSES"][0]
end = [
    n for n, (c, v) in enumerate(out) if n > i and c == "0" and v.strip() == "ENDSEC"
][0]
out[end:end] = cls
objs = [n for n, (c, v) in enumerate(out) if c == "2" and v.strip() == "OBJECTS"][0]
end = [
    n for n, (c, v) in enumerate(out) if n > objs and c == "0" and v.strip() == "ENDSEC"
][0]
out[end:end] = obj
for n, (c, v) in enumerate(out):
    if c == "9" and v.strip() == "$HANDSEED":
        out[n + 1] = ("5", "%X" % (seed + 1))
        break

with open(dst, "wb") as f:
    for c, v in out:
        f.write(("%3s\r\n%s\r\n" % (c, v.strip() if c != "1" else v)).encode("latin1"))
