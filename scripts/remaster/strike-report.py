"""Validate complete isolated combat logs against the current Win32 release."""
import hashlib
import json
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
batch = sys.argv[1] if len(sys.argv) > 1 else 'strikes-final'
if not re.fullmatch('[a-z0-9-]+', batch):
    raise ValueError('invalid QA batch')
folder = root / 'build' / batch
digest = hashlib.sha256((root / 'bin/win/d3d9/release/TMNT2.exe').read_bytes()).hexdigest()
catalog = json.loads((root / 'remaster/entities.json').read_text())
extras = {r['roster']: r for r in catalog if 'roster' in r}
heroes = ['Leonardo','Raphael','Michelangelo','Donatello','Slashuur','Casey','Karai',
          'Splinter','Shredder','Usagi','Elite Guard','Hun']
native = 'A AA AAB AAC AABB AABC AABBB AABBC B RunAttack JAttack Shuriken JShuriken Charge1 Charge2 Charge3'.split()
rows, unconfirmed = [], []
damage = utility = attempts = charges = 0
for pick in range(87):
    result = json.loads((folder / f'{pick}.json').read_text())
    rig = extras.get(pick)
    expected = rig['attacks'] if rig else native
    title = rig['display'] if rig else heroes[pick]
    log = (folder / f'{pick}.log').read_text(encoding='utf-8',errors='replace')
    if not (result['a'] == pick and result['ok'] and result['hash'] == digest
            and result['count'] == len(expected) and 'framebuffer=2560x1440' in log):
        raise RuntimeError(f'Incomplete run or wrong build for {pick}')
    if 'Magic NOT FOUND' in log:
        raise RuntimeError(f'Missing magic for {pick}')
    if not expected:
        rows.append(f'| {pick} {title} | No authored attack | — | — | — | — | Movement only |')
    for index,key in enumerate(expected):
        trials = [s for s in result['samples'] if s['index']==index]
        if not trials or any(s['request']!=key for s in trials):
            raise RuntimeError(f'Wrong request for {pick} {key}')
        attempts += len(trials)
        s = trials[-1]
        if key.startswith('Charge'):
            if s['phase'] != int(key[-1]):
                raise RuntimeError(f'Wrong charge for {pick} {key}')
            charges += 1
        if rig and s['played']!=rig['sequences'][key][0]:
            raise RuntimeError(f'Wrong opening motion for {pick} {key}')
        if s['damage']>0:
            damage += 1
            outcome = str(s['damage'])+' HP'
            if s['sleep']: outcome += ' + sleep'
            if s['bind']: outcome += ' + bind'
        elif s['thrown'] and s['contacts']:
            utility += 1
            outcome = 'Throw reaction'
        elif s['sleep'] and s['contacts']:
            utility += 1
            outcome = 'Sleep'
        elif s['warp'] and s['effects']>=2:
            utility += 1
            outcome = 'Switched sides'
        else:
            unconfirmed.append((pick,key))
            outcome = 'Unconfirmed'
        rows.append(f"| {pick} {title} | {key} | {s['played']} | {s['range']} | {s['contacts']} | {s['shots']} / {s['effects']} | {outcome} |")
count = damage+utility+len(unconfirmed)
report = f"""# Training combat verification

Windows Release SHA-256 `{digest}`. The isolated game ran at 2560×1440. Each slot was loaded as P1 against Leonardo, or Raphael when P1 was Leonardo. The test used Warehouse and the Drainage arena for Leather Head.

- {len(heroes)} player slots, {len(extras)} additional slots, {count} commands, {attempts} attempts and {charges} charged commands.
- {damage} commands reduced P2's training HP, {utility} produced a measured non-damage outcome and {len(unconfirmed)} remain unconfirmed. Fugitoid has no authored attack set.
- The [runner](../../../../scripts/qa/strikes.mjs) records separate process logs and JSON in `build/{batch}/`. Rebuild this report with `python -B scripts/remaster/strike-report.py {batch}`.

The [stage probe](../../../../src/Game/Sequence/Stage/TrainingStrikeQA.inl) issues commands through player states or the same technique selector as guard plus attack. It prepares legal prerequisite states without scoring earlier combo stages. It checks all three charge levels. These are isolated action tests. They do not measure key timing, every phase of every combo, free play or visual fidelity. The extra roster uses [adapted actions](../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingActions.inl). Some throws use launch reactions. The dragon, water movement and drain do not replicate every story script. Projectile and effect counts are observations during the test window and do not establish which individual effect dealt damage.

Rows show the successful attempt or last retry. The opening motion can differ from the command. Trials 0, 1 and 2 start on the ground at nominal distances 1.52 (3.70 for ranged rigs), 2.45 and 1.03. Trials 3 and 4 use a jumping target at 3.85 and 1.55. Movement and body collisions can change separation. Sleep, throw and relocation have separate checks. HP is the actual damage recorded by the training health handler.

| Slot and fighter | Command | Opening motion | Trial | Contacts | Shots / effects | Result |
|---|---|---|---:|---:|---:|---|
""" + '\n'.join(rows)+'\n'
(root / '.agent/skills/tmnt-maintenance/references/TRAINING_ATTACK_RESULTS.md').write_text(report,encoding='utf-8')
print(report.split('The [runner]')[0])
if unconfirmed:
    raise SystemExit(f'Unconfirmed {unconfirmed}')
