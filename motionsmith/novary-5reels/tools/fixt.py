# fixt.py '{"i,k":t,…}' : corrected word starts -> beats.json + beats_t.json (run in the project folder)
import json,sys
F=json.loads(sys.argv[1]); B=json.load(open('plan/beats.json')); P=B['phrases']
for q,t in F.items(): i,k=map(int,q.split(',')); P[i]['words'][k]['t']=t
fl=[w for p in P for w in p['words']]
for i in range(1,len(fl)-1):
    if fl[i]['t']-fl[i-1]['t']<0.07: fl[i]['t']=round((fl[i-1]['t']+fl[i+1]['t'])/2,3); print('spread',fl[i]['w'],fl[i]['t'])
for p in P: p['start']=p['words'][0]['t']
for i in range(len(P)-1): P[i]['end']=round(min(max(P[i]['end'],P[i]['words'][-1]['t']+.25),P[i+1]['start']),3)
bad=[(fl[i]['w'],fl[i]['t']) for i in range(1,len(fl)) if fl[i]['t']<=fl[i-1]['t']]; assert not bad,bad
json.dump(B,open('plan/beats.json','w'),ensure_ascii=False,indent=1); json.dump(B,open('plan/beats_t.json','w'),ensure_ascii=False,indent=1)
