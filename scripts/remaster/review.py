"""Build the review queue from an isolated audit.py snapshot."""
import csv, sys
from pathlib import Path
from collections import Counter, defaultdict

base = Path(sys.argv[1])
def read(name):
    with (base/name).open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))

rows, links = read("inventory.csv"), read("links.csv")
assert not read("errors.csv")
owners = defaultdict(list)
stats = defaultdict(Counter)
for e in links:
    for package in e["packages"].split():
        owners[package].append(e["id"])
stats_all = Counter()
with (base/"review.csv").open("w",encoding="utf-8-sig",newline="") as f:
    writer = csv.writer(f)
    writer.writerow([*rows[0],"package_associations","target","dependency","usage_evidence","visual_review"])
    for r in rows:
        k, package, key = r["usage"],r["package"],r["set_or_rig"]
        stats[package][k]+=1
        stats_all[k]+=1
        target="retain pending review"
        dep="archive or source"
        if k=="RW_IMAGE":
            w,h=map(int,r["dimensions"].split("x"))
            dep="RenderWare texture dictionary"
            world=key.startswith("enemy0") or key in ("player","maptex","door1","gen_door","movefloor","console","box")
            if world and min(w,h)>=8 and max(w,h)<=1024 and r["format"].endswith(" 1 levels"):
                target=f"{2*w}x{2*h} candidate under detail2x budget"
            else:
                target=r["dimensions"]+" retain"
        elif k.startswith(("MODEL","MAP_MODEL","MOTION","EFFECT","UVANIM","ANIM2D")):
            dep="RenderWare / game loader"
        elif k=="KSS": dep="PC audio"
        writer.writerow([*r.values()," ".join(owners[package]),target,dep,
                         "on disk" if k in ("FILE","KSS") else "packed", "NOT INSPECTED"])
def report(name,body):
    (base/("ULTRA_REMASTER_"+name+".md")).write_text("# "+name.replace("_"," ").title()+"\n\n"+body+"\n",encoding="utf8")
report("ASSET_REGISTRY",f"""IN PROGRESS. The pre-edit tmnt2 snapshot contains {len(rows):,} records including files, containers and nested entries. Do not sum their sizes. The Git database and sibling folders are excluded. [Review queue](review.csv) retains inventory row numbers, byte offsets and hashes. Associations indicate shared packages only. Packed assets may be unused. All visual reviews remain open.

Validated archive structure and identical source hashes for 16 Elite, 3 Hun and 4 Splinter occurrences. Audio banks and movie payloads still need individual indexing. No original archive was replaced.

|Entry type|Count|
|---|---:|
"""+"\n".join(f"|{k}|{v}|" for k,v in stats_all.most_common()))
for stage in (True,False):
    if stage:
        intro="""IN PROGRESS. ST43N and ST49N contain the lamp false positives. ST50NB contains the rain overlay. Material selection tests passed. Inspect all three first in motion, then tiled floors, distant geometry and effects in each remaining stage. STTEST has no mapped release package."""
    else:
        intro="""IN PROGRESS. Package links and source inspected. Counts include shared content. Character cutouts use the revised alpha-aware edge metric. Offline tests passed. No character has visual approval.

KeyboardOptionDataWin.cpp maps R to Shot. EliteGuard.cpp registers Run then A for the knife state. D uses the energy-granted clone count. Zero spins with AAA, one splits with G2, two add AAC and three add AAA. Compare requested and granted levels before treating a fallback as random. Retest each level at low and full energy, moving attacks, wall contact, hit markers, airborne damage, stun and recovery. No gameplay changes in this batch."""
    table=["|Type|ID|Key|Packages|Images|Models|Motions|Effects|","|---|---|---|---:|---:|---:|---:|---:|"]
    for e in links:
        if e["type"]=="Group" or (e["type"]=="Stage")!=stage: continue
        c=sum((stats[p] for p in e["packages"].split()),Counter())
        models=sum(c[k] for k in ("MODEL","MAP_MODEL","MODEL_TOON","MODEL_BSP"))
        table.append(f"|{e['type']}|{e['id']}|{e['key_or_count']}|{e['package_count']}|{c['RW_IMAGE']}|{models}|{c['MOTION']}|{c['EFFECT']}|")
    report("STAGE_REPORT" if stage else "CHARACTER_REPORT",intro+"\n\n"+"\n".join(table))
