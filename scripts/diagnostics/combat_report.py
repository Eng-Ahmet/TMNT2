"""Summarize observed attack transitions. No game memory or assets are modified."""
from pathlib import Path
import csv
import re
import sys

repo = Path(__file__).resolve().parents[2]
source = Path(sys.argv[1]) if len(sys.argv)>1 else repo/'game/tmnt2_debug.log'
output = repo/'build/reports'
output.mkdir(exist_ok=True,parents=True)
state = re.compile(r'\[State\] (P\d+) (\w+) status (-?\d+) -> (\d+)\s+motion=(\S+)')
hit = re.compile(r'\[Hit\] player=(\w+) status=(\d+) motion=(\S+) result=(\d+)')
snap = re.compile(r'\[Snap\] (P\d+) (\w+) status=(\d+) motion=(\S+) t=([\d.]+)/([\d.]+)')
active = {}
rows = []
evidence = []
def finish(player, reason, target='', time=''):
    row = active.pop(player,None)
    if row:
        row.update(reason=reason, next_motion=target, until=time)
        rows.append(row)

with source.open(encoding='utf-8',errors='replace') as stream:
    for line in stream:
        if any(tag in line for tag in ('[Video]', '[Combo]', '[Boss]', '[Hit]', '[GameLoader]', 'without reaching')):
            evidence.append(line.rstrip())
        event = state.search(line)
        if event:
            player, name, old, new, motion = event.groups()
            new = int(new)
            if player in active:
                last=active[player]
                if name != last['character'] or old != last['status']:
                    reason='switch_or_gap'
                elif 48 <= new <= 59:
                    reason='damage_reaction'
                elif new in (11,12):
                    reason='airborne'
                elif new == 13:
                    reason='landing'
                elif 19 <= new <= 32:
                    reason='next_attack'
                elif new == 0:
                    reason='idle'
                else:
                    reason='other_transition'
                finish(player,reason,motion,line[1:13])
            if 19 <= new <= 32:
                active[player]=dict(start=line[1:13],player=player,character=name,status=str(new),
                                    motion=motion,last_sample='',hit_events=0)
        sample=snap.search(line)
        if sample:
            player,name,status,motion,t,end=sample.groups()
            row=active.get(player)
            if row and (row['character'],row['status'],row['motion'])==(name,status,motion):
                row['last_sample']=t+'/'+end
        match=hit.search(line)
        if match:
            candidates=[row for row in active.values() if
                        (row['character'],row['status'],row['motion'])==match.groups()[:3]]
            if len(candidates)==1:
                candidates[0]['hit_events']+=1
for player in list(active):
    finish(player,'end_of_log')
with (output/'combat.csv').open('w',newline='',encoding='utf-8-sig') as file:
    writer=csv.DictWriter(file,fieldnames=['start','player','character','status','motion','last_sample',
                                          'hit_events','reason','next_motion','until'])
    writer.writeheader()
    writer.writerows(rows)
(output/'events.txt').write_text('\n'.join(evidence)+'\n',encoding='utf-8')
print(len(rows),'attack states:',sorted({row['character'] for row in rows}))
print('Observed restarts:',sum('[Combo]' in line for line in evidence))
print('Missing timing warnings:',sum('without reaching' in line for line in evidence))
# The game can switch to airborne after a completed strike. Report short
# transitions separately from confirmed damage interruptions and landing.
def seconds(clock):
    h,m,s=clock.split(':')
    return 3600*int(h)+60*int(m)+float(s)
early=[row for row in rows if row['reason']=='airborne' and row['status']=='30'
       and (seconds(row['until'])-seconds(row['start']))%86400 < 0.15]
print('Air attacks returning to flight within 150 ms:',len(early))
for row in early[:8]:
    print(row['start'],row['character'],row['motion'],row['until'])
print(output)
