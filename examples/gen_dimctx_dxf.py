#!/usr/bin/env python3
"""Synthesize the annotation scale context data of the angular, diametric,
ordinate, radial and large radial dimensions into a r2018 DXF of dwgadd.

Generates test/test-data/2018/*dimobjectcontextdata.dxf:

  cat >base.dwgadd <<EOD
  version 2018
  dimension_ang2ln (0 0 0) (10 0 0) (0 0 0) (0 10 0)
  dimension_diameter (20 0 0) (30 0 0) 2.5
  dimension_ordinate (40 0 0) (45 5 0) 0
  dimension_radius (60 0 0) (65 0 0) 2.5
  EOD
  dwgadd -o base.dwg base.dwgadd
  dwg2dxf -y -o base.dxf base.dwg
  for t in ANGDIM DMDIM ORDDIM RADIM RADIMLG; do
    t1=$(echo $t | tr A-Z a-z)
    gen_dimctx_dxf.py base.dxf full.dxf ACDB_${t}OBJECTCONTEXTDATA_CLASS
    reduce_dxf.py full.dxf ${t1}objectcontextdata.dxf \\
      ACDB_${t}OBJECTCONTEXTDATA_CLASS
  done

Each dimension gets an ACAD_XDICTIONARY with an AcDbContextDataManager,
ACDB_ANNOTATIONSCALES and its context data for the 1:1 SCALE in the
ACAD_SCALELIST. RADIMLG adds a LARGE_RADIAL_DIMENSION copy of the radial
one. Without the class argument, all are written into one file.
"""

import sys

src, dst = sys.argv[1], sys.argv[2]
want = sys.argv[3] if len(sys.argv) > 3 else None  # only this class
lines = open(src, "rb").read().decode("latin1").replace("\r", "").split("\n")
pairs = [(lines[i].strip(), lines[i + 1]) for i in range(0, len(lines) - 1, 2)]

seed = None
for i, (c, v) in enumerate(pairs):
    if c == "9" and v.strip() == "$HANDSEED":
        seed_idx = i + 1
        seed = int(pairs[i + 1][1].strip(), 16)
        break
nexth = [seed]


def newh():
    h = nexth[0]
    nexth[0] += 1
    return "%X" % h


def objects(ps):
    """split into (start, end) index ranges of the 0 records"""
    idx = [i for i, (c, _) in enumerate(ps) if c == "0"]
    return list(zip(idx, idx[1:] + [len(ps)]))


def get(rec, code):
    for c, v in rec:
        if c == code:
            return v.strip()
    return None


# the dimension types, by DXF 70 & 7, and their context data
CTX = {
    2: (
        "ACDB_ANGDIMOBJECTCONTEXTDATA_CLASS",
        "AcDbAngularDimensionObjectContextData",
        [("11", "13")],
    ),
    3: (
        "ACDB_DMDIMOBJECTCONTEXTDATA_CLASS",
        "AcDbDiametricDimensionObjectContextData",
        [("11", "15"), ("12", "10")],
    ),
    6: (
        "ACDB_ORDDIMOBJECTCONTEXTDATA_CLASS",
        "AcDbOrdinateDimensionObjectContextData",
        [("11", "13"), ("12", "14")],
    ),
    4: (
        "ACDB_RADIMOBJECTCONTEXTDATA_CLASS",
        "AcDbRadialDimensionObjectContextData",
        [("11", "15")],
    ),
}
# derived from the radial one, as ODA writes it
LG = (
    "ACDB_RADIMLGOBJECTCONTEXTDATA_CLASS",
    "AcDbRadialDimensionObjectContextData",
    [
        ("11", "15"),
        ("100", "AcDbRadialDimensionLargeObjectContextData"),
        ("12", "13"),
        ("13", "14"),
    ],
)

scale_dict = newh()
scale = newh()


def pt(rec, code):
    x = get(rec, code) or "0.0"
    y = get(rec, str(int(code) + 10)) or "0.0"
    z = get(rec, str(int(code) + 20)) or "0.0"
    return x, y, z


new_objs = []
out = []
recs = objects(pairs)
nod = None
for s, e in recs:
    rec = pairs[s:e]
    typ = rec[0][1].strip()
    if typ == "DIMENSION":
        orig = list(rec)
        dimtype = int(get(rec, "70") or 0) & 7
        dim_h = get(rec, "5")
        blk = get(rec, "2")
        variants = [CTX[dimtype]] if dimtype in CTX else []
        if dimtype == 4:  # also a jogged LARGE_RADIAL_DIMENSION copy
            variants.append(LG)
        variants = [v for v in variants if not want or v[0] == want]
        new_ents = None
        for k, (cls, sub, pts) in enumerate(variants):
            if cls == LG[0]:
                # the LARGE_RADIAL_DIMENSION, with the radial dimension's
                # points and block
                ent = list(orig)
                ent[0] = ("0", "LARGE_RADIAL_DIMENSION")
                ent_h = newh()
                # dimension type 9, a large radial one
                ent = [
                    (c, ent_h if c == "5" else ("   137" if c == "70" else v))
                    for c, v in ent
                ]
                i = [
                    n
                    for n, (c, v) in enumerate(ent)
                    if c == "100" and v.strip() == "AcDbRadialDimension"
                ][0]
                cx, cy, cz = pt(rec, "10")
                ent = ent[:i] + [
                    ("100", "AcDbRadialDimensionLarge"),
                    ("13", cx),
                    ("23", cy),
                    ("33", cz),
                    ("14", cx),
                    ("24", cy),
                    ("34", cz),
                    ("15", "65.0"),
                    ("25", "0.0"),
                    ("35", "0.0"),
                    ("40", "0.7853981633974483"),
                ]
                rec_owner, src_rec = ent_h, ent
            else:
                rec_owner, src_rec = dim_h, rec
            xd, cdm, asc, ctx = newh(), newh(), newh(), newh()
            ent = list(src_rec)
            ent[2:2] = [("102", "{ACAD_XDICTIONARY"), ("360", xd), ("102", "}")]
            if cls == LG[0]:
                new_ents = ent
            else:
                rec = ent
            new_objs += (
                [
                    ("0", "DICTIONARY"),
                    ("5", xd),
                    ("330", rec_owner),
                    ("100", "AcDbDictionary"),
                    ("280", "     1"),
                    ("281", "     1"),
                    ("3", "AcDbContextDataManager"),
                    ("360", cdm),
                    ("0", "DICTIONARY"),
                    ("5", cdm),
                    ("102", "{ACAD_REACTORS"),
                    ("330", xd),
                    ("102", "}"),
                    ("330", xd),
                    ("100", "AcDbDictionary"),
                    ("281", "     1"),
                    ("3", "ACDB_ANNOTATIONSCALES"),
                    ("350", asc),
                    ("0", "DICTIONARY"),
                    ("5", asc),
                    ("102", "{ACAD_REACTORS"),
                    ("330", cdm),
                    ("102", "}"),
                    ("330", cdm),
                    ("100", "AcDbDictionary"),
                    ("281", "     1"),
                    ("3", "*A1"),
                    ("350", ctx),
                    ("0", cls),
                    ("5", ctx),
                    ("102", "{ACAD_REACTORS"),
                    ("330", asc),
                    ("102", "}"),
                    ("330", asc),
                    ("100", "AcDbObjectContextData"),
                    ("70", "     4"),
                    ("290", "     1"),
                    ("100", "AcDbAnnotScaleObjectContextData"),
                    ("340", scale),
                    ("100", "AcDbDimensionObjectContextData"),
                ]
                + ([("2", blk)] if blk else [])
                + [
                    ("293", "     0"),
                ]
                + list(zip(("10", "20"), pt(src_rec, "11")[:2]))
                + [
                    ("294", "     1"),
                    ("140", "0.0"),
                    ("298", "     0"),
                    ("291", "     0"),
                    ("70", "     0"),
                    ("292", "     0"),
                    ("71", "     0"),
                    ("280", "     0"),
                    ("295", "     0"),
                    ("296", "     0"),
                    ("297", "     0"),
                    ("100", sub),
                ]
            )
            for dst_code, src_code in pts:
                if dst_code == "100":
                    new_objs += [(dst_code, src_code)]
                    continue
                x, y, z = pt(src_rec, src_code)
                d = int(dst_code)
                new_objs += [(dst_code, x), (str(d + 10), y), (str(d + 20), z)]
        out += rec
        if new_ents:
            out += new_ents
        continue
    if typ == "DICTIONARY" and nod is None:
        nod = get(rec, "5")
        rec = rec + [("3", "ACAD_SCALELIST"), ("350", scale_dict)]
    out += rec

# CLASSES
classes = (
    [("SCALE", "AcDbScale", "1153", "0")]
    + [(c, s, "1153", "0") for c, s, _ in CTX.values()]
    + [(LG[0], "AcDbRadialDimensionLargeObjectContextData", "1153", "0")]
    + [("LARGE_RADIAL_DIMENSION", "AcDbRadialDimensionLarge", "1025", "1")]
)
cls_pairs = []
for name, cpp, flags, ent in classes:
    cls_pairs += [
        ("0", "CLASS"),
        ("1", name),
        ("2", cpp),
        ("3", "ObjectDBX Classes"),
        ("90", "     " + flags),
        ("91", "        1"),
        ("280", "     0"),
        ("281", "     " + ent),
    ]
i = [n for n, (c, v) in enumerate(out) if c == "2" and v.strip() == "CLASSES"][0]
out[i + 1 : i + 1] = cls_pairs

new_objs = [
    ("0", "DICTIONARY"),
    ("5", scale_dict),
    ("102", "{ACAD_REACTORS"),
    ("330", nod),
    ("102", "}"),
    ("330", nod),
    ("100", "AcDbDictionary"),
    ("281", "     1"),
    ("3", "A0"),
    ("350", scale),
    ("0", "SCALE"),
    ("5", scale),
    ("102", "{ACAD_REACTORS"),
    ("330", scale_dict),
    ("102", "}"),
    ("330", scale_dict),
    ("100", "AcDbScale"),
    ("70", "     0"),
    ("300", "1:1"),
    ("140", "1.0"),
    ("141", "1.0"),
    ("290", "     1"),
] + new_objs
# append the new objects at the end of the OBJECTS section
objs = [n for n, (c, v) in enumerate(out) if c == "2" and v.strip() == "OBJECTS"][0]
end = [
    n for n, (c, v) in enumerate(out) if n > objs and c == "0" and v.strip() == "ENDSEC"
][0]
out[end:end] = new_objs
# $HANDSEED
for n, (c, v) in enumerate(out):
    if c == "9" and v.strip() == "$HANDSEED":
        out[n + 1] = ("5", "%X" % nexth[0])
        break

with open(dst, "wb") as f:
    for c, v in out:
        f.write(("%3s\r\n%s\r\n" % (c, v.strip() if c != "1" else v)).encode("latin1"))
