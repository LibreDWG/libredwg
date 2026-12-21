#!/usr/bin/env python3
"""Reduce a synthetic r2000+ DXF to the records some objects need.

  reduce_dxf.py in.dxf out.dxf TARGET[,TARGET...]

A TARGET is an OBJECTS or ENTITIES record name, like OBJECT_PTR or
POSITIONMARKER, or the class name of an ACAD_PROXY_OBJECT, like
PARTIAL_VIEWING_INDEX. Kept are:

  - the HEADER variables $ACADVER and $HANDSEED,
  - the CLASSES of the kept records, a proxy's 91 renumbered to match,
  - the BLOCK_RECORD and LAYER TABLES, with a dimension also DIMSTYLE,
    STYLE and LTYPE, with an embedded MTEXT also STYLE,
  - the BLOCKS the kept INSERTs and DIMENSIONs draw, also nested, and the
    ones the kept TABLES refer to, as the arrows of a DIMSTYLE. Then only
    their BLOCK_RECORDs are kept,
  - the ENTITIES and OBJECTS the targets reach by their 330, 340, 350 and
    360 handles,
  - the NOD with only the keys of kept objects.

A minimal DXF in the dwg2dxf --minimal sense has no CLASSES and OBJECTS,
and ODA reads a DXF without TABLES only as R12, dropping all objects. This
is the smallest form in which ODA keeps them.
"""

import sys

src, dst = sys.argv[1], sys.argv[2]
targets = set(sys.argv[3].split(","))
lines = open(src, "rb").read().decode("latin1").replace("\r", "").split("\n")
pairs = [(lines[i].strip(), lines[i + 1].strip()) for i in range(0, len(lines) - 1, 2)]


def get(rec, code):
    for c, v in rec:
        if c == code:
            return v
    return None


# section name -> (pairs, records)
sections = {}
i = 0
while i < len(pairs):
    if pairs[i] != ("0", "SECTION"):
        i += 1
        continue
    j = i + 2
    while pairs[j] != ("0", "ENDSEC"):
        j += 1
    body = pairs[i + 2 : j]
    recs = []
    for p in body:
        if p[0] == "0" or not recs:
            recs.append([p])
        else:
            recs[-1].append(p)
    sections[pairs[i + 1][1]] = (body, recs)
    i = j + 1

objs = sections["OBJECTS"][1]
ents = sections["ENTITIES"][1]
allcls = [r for r in sections["CLASSES"][1] if get(r, "1")]
clsname = {500 + n: get(r, "1") for n, r in enumerate(allcls)}
byh = {get(r, "5"): r for r in objs + ents if get(r, "5")}
nod = objs[0]
nodh = get(nod, "5")


def name(rec):
    if rec[0][1] == "ACAD_PROXY_OBJECT":
        return clsname.get(int(get(rec, "91") or 0), rec[0][1])
    return rec[0][1]


need = set()
todo = [get(r, "5") for r in objs + ents if name(r) in targets]
if not todo:
    sys.exit("no %s in %s" % (",".join(sorted(targets)), src))
while todo:
    h = todo.pop()
    if h in need or h not in byh:
        continue
    need.add(h)
    todo += [v for c, v in byh[h] if c in ("330", "340", "350", "360") and v != nodh]

# the classes of the kept records, and the new proxy class numbers
names = {byh[h][0][1] for h in need} | {name(byh[h]) for h in need}
cls = [r for r in allcls if get(r, "1") in names]
newnum = {get(r, "1"): 500 + n for n, r in enumerate(cls)}
for h in need:
    r = byh[h]
    if r[0][1] == "ACAD_PROXY_OBJECT":
        k = r.index(("91", get(r, "91")))
        r[k] = ("91", str(newnum[name(r)]))

tables = {"BLOCK_RECORD", "LAYER"}
if any(("100", "AcDbDimension") in byh[h] for h in need):
    tables |= {"DIMSTYLE", "STYLE", "LTYPE"}
if any(("101", "Embedded Object") in byh[h] for h in need):
    tables.add("STYLE")

# The BLOCKS the kept INSERTs and DIMENSIONs draw, also nested, and the
# ones the kept TABLES refer to by the handle of their BLOCK_RECORD.
blocks, brecs, table = {}, {}, None
for r in sections["BLOCKS"][1] if "BLOCKS" in sections else []:
    if r[0][1] == "BLOCK":
        cur = blocks.setdefault(get(r, "2"), [])
    cur.append(r)
refs = set()
for r in sections["TABLES"][1]:
    if r[0][1] == "TABLE":
        table = get(r, "2")
    elif r[0][1] == "BLOCK_RECORD":
        brecs[get(r, "5")] = get(r, "2")
    elif table in tables:
        refs |= {v for c, v in r if c.isdigit() and 340 <= int(c) <= 349}
todo = [byh[h] for h in need]
todo += [blocks[brecs[h]][0] for h in refs if brecs.get(h) in blocks]
used = set()
while todo:
    r = todo.pop()
    b = get(r, "2")
    if r[0][1] in ("INSERT", "DIMENSION", "BLOCK") and b in blocks and b not in used:
        used.add(b)
        todo += blocks[b]
if used:
    used |= {b for b in blocks if b.upper() in ("*MODEL_SPACE", "*PAPER_SPACE")}


def block_records(tab):
    """The BLOCK_RECORD table of the kept BLOCKS, with its count"""
    recs = []
    for p in tab:
        if p[0] == "0":
            recs.append([])
        recs[-1].append(p)
    recs = [r for r in recs if r[0][1] != "BLOCK_RECORD" or get(r, "2") in used]
    k = recs[0].index(("70", get(recs[0], "70")))
    recs[0][k] = ("70", str(len(recs) - 2))
    return [p for r in recs for p in r]


out = [("0", "SECTION"), ("2", "HEADER")]
hb = sections["HEADER"][0]
for k, (c, v) in enumerate(hb):
    if c == "9" and v in ("$ACADVER", "$HANDSEED"):
        out += hb[k : k + 2]
out += [("0", "ENDSEC"), ("0", "SECTION"), ("2", "CLASSES")]
out += [p for r in cls for p in r]
out += [("0", "ENDSEC"), ("0", "SECTION"), ("2", "TABLES")]
tb, k = sections["TABLES"][0], 0
while k < len(tb):
    if tb[k] != ("0", "TABLE"):
        k += 1
        continue
    j = tb.index(("0", "ENDTAB"), k)
    if tb[k + 1][1] == "BLOCK_RECORD" and used:
        out += block_records(tb[k : j + 1])
    elif tb[k + 1][1] in tables:
        out += tb[k : j + 1]
    k = j + 1
if used:
    out += [("0", "ENDSEC"), ("0", "SECTION"), ("2", "BLOCKS")]
    out += [p for b in blocks if b in used for r in blocks[b] for p in r]
out += [("0", "ENDSEC"), ("0", "SECTION"), ("2", "ENTITIES")]
out += [p for r in ents if get(r, "5") in need for p in r]
out += [("0", "ENDSEC"), ("0", "SECTION"), ("2", "OBJECTS")]
k = 0
while k < len(nod):
    if nod[k][0] == "3" and k + 1 < len(nod) and nod[k + 1][0] in ("350", "360"):
        if nod[k + 1][1] in need:
            out += nod[k : k + 2]
        k += 2
        continue
    out.append(nod[k])
    k += 1
out += [p for r in objs[1:] if get(r, "5") in need for p in r]
out += [("0", "ENDSEC"), ("0", "EOF")]
with open(dst, "wb") as f:
    for c, v in out:
        f.write(("%3s\r\n%s\r\n" % (c, v)).encode("latin1"))
