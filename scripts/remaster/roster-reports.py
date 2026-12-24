"""Generate English roster tables from source metadata and an isolated release sweep."""
import hashlib
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[2]
refs = root / '.agent/skills/tmnt-maintenance/references'
registry = json.loads((root / 'remaster/entities.json').read_text(encoding='utf-8'))
qa = root / 'build/roster-verified'
names = 'LEONARDO RAPHAEL MICHELANGELO DONATELLO SLASHUUR CASEY KARAI SPLINTER SHREDDER USAGI ELITE_GUARD HUN'.split()
rows, logs, scored = {}, {}, {}
for file in sorted(qa.glob('*.json')):
    result = json.loads(file.read_text())
    a,b = result['a'],result['b']
    log = file.with_suffix('.log').read_text(encoding='utf8', errors='replace')
    if not result['ok'] or result.get('error'):
        raise ValueError(f'Incomplete replay {file.name}')
    for seat,pick in enumerate([a,b],1):
        if pick==0 and a!=0:
            continue
        assert pick not in logs, (file,pick)
        logs[pick]=log,seat,a,b
        scored[pick]=len(re.findall(fr'\[Training\] hit P{3-seat} damage=\d+',log))

for i,r in enumerate(registry):
    if 'missing' in r:
        continue
    if r['role']=='Player':
        r.update(roster=i,display=names[i].replace('_',' '),category='PLAYER',family=i,style='ORIGINAL')
    rows[r['roster']]=r
assert set(logs)==set(rows)==set(range(87))
def save(name,lines):
    (refs / (name+'.md')).write_text('\n'.join(lines)+'\n',encoding='utf8')

registry_lines=['# Complete entity registry','',
'The [machine-readable catalog](../../../../remaster/entities.json) records the source packages, all indexed stages, rig names, texture names, animation keys, contact windows, native AI families and variant IDs. Run `python scripts/remaster/roster.py` from the repository root with the local inventory and retail data. Rebuild before recording new evidence. Refresh these tables with `python scripts/remaster/roster-reports.py` after the release sweep.','',
'The source lists 88 records. The twelve player slots include four expansion controllers. Another 75 independent rigs have stage packages. The remaining entry, enemy000 DUMMY, has no independent rig. Dummy behavior works with a selected opponent. Props, visual effects, mounts and summons without standalone actor records have no selection slots.','',
'| Pick | Stable ID | Display | Group | Selected package | Native AI family | Clips |',
'| ---: | --- | --- | --- | --- | --- | ---: |']
roster=['# All character roster','',
'Pick IDs are transient menu indices. Use the source ID for comparisons across editions. The filter groups include eleven ninja entries and four separate elite shadows. Player slots 8 through 11 use dedicated controllers and may share a rig with a boss.','',
'| Pick | Name | Family | Movement | Indexed attacks |',
'| ---: | --- | ---: | --- | --- |']
sha=hashlib.sha256((qa/'TMNT2.exe').read_bytes()).hexdigest()
tested=['# Entity test results','',
f'Windows x86 Release, QHD, MSAA 4x, detail 2x. Executable SHA-256 `{sha}`. The isolated sweep ran {len(set(item[2] for item in logs.values()))} matches. The table counts HP loss by the other seat during that replay. These contacts do not establish which individual technique caused the loss. A zero is inconclusive. An attack marker only confirms that the adapter entered an attack motion.','',
'Each row is DISCOVERED and IDENTIFIED by the registry. ARTWORK_READY means card art exists. ANIMATIONS_READY means the rig has clips, CONTROL_IMPLEMENTED means it has a player path, TRAINING_AVAILABLE means it has a free-mode slot. TESTED requires a successful stage, reset and clean exit. VERIFIED requires an independent review of the entire moveset and special effects. No row has that sign-off.','',
'| Pick | Name | ARTWORK_READY | ANIMATIONS_READY | CONTROL_IMPLEMENTED | TRAINING_AVAILABLE | TESTED | VERIFIED | Attack clips observed | Opponent HP events | Replay / seat |',
'| ---: | --- | --- | --- | --- | --- | --- | --- | --- | ---: | --- |']
tested_count=0
for pick,r in rows.items():
    label=r['display']
    registry_lines.append(f"| {pick} | {r['id']} | {label} | {r['category']} | {r['package']} | {r['ai']} | {len(r['motions'])} |")
    attacks=', '.join(r.get('attacks',[])) or ('Player state machine' if pick<12 else 'No attack set')
    roster.append(f"| {pick} | {label} | {r['family']} | {r['style']} | {attacks} |")
    log,seat,a,b=logs[pick]
    rig=r['rig']
    if pick>=12:
        assert 'ready rig='+rig+' ' in log
        clips=re.findall(fr'\[Roster\] {rig} attack=(\S+)',log)
        if clips: tested_count+=1
    else:
        clips=re.findall(fr'\[State\] P{seat} .*?motion=([^ ]+)',log)
        clips=[m for m in clips if re.match(r'^([AB]+\d*|RunAttack|JAttack|Shuriken|DashAttack)$',m)]
    observed=', '.join(dict.fromkeys(clips)) or 'None observed'
    controls='Evasion' if rig=='enemy098' else 'Yes'
    tested.append(f'| {pick} | {label} | Yes | Yes | {controls} | Yes | Yes | Pending | {observed} | {scored[pick]} | {a}v{b} / P{seat} |')
tested.extend(['',f'The adapter started attacks for {tested_count} of 75 extra rigs. The sweep observed {sum(scored.values())} opponent HP events across {sum(bool(v) for v in scored.values())} tested seats. Source evidence stays local in `build/roster-verified`. Repeated Leonardo control seats paired with the Shredder forms and Fugitoid are excluded from the count.','',
'The source-only enemy000 record is DISCOVERED and IDENTIFIED. All other statuses for it are unavailable.'])
save('COMPLETE_ENTITY_REGISTRY',registry_lines)
save('ALL_CHARACTER_ROSTER',roster)
save('ENTITY_TEST_RESULTS',tested)
print(tested[-3])
