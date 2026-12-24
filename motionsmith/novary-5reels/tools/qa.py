# qa.py runId : confirmed findings, plus a short list of the ones the verifier turned down
import json,sys
R={};lab={}
for l in open('/root/.claude/projects/-home-user-chatnar/b70bbb4d-feb4-5508-9d74-b550e4cf58bb/subagents/workflows/'+sys.argv[1]+'/journal.jsonl'):
    d=json.loads(l)
    if d.get('type')=='started': lab[d['agentId']]=d.get('label') or d.get('key')
    if isinstance(d.get('result'),dict): R[lab[d['agentId']]]=d['result']
print(list(R)); no=[]
for k in [k for k in R if k.startswith('review:')]:
    v={x['index']:x for x in (R.get('verify:'+k[7:]) or {}).get('verdicts',[])}
    for i,f in enumerate(R[k]['findings']):
        w=v.get(i)
        if w is None or (w['real'] and w['worthFixing']): print(f"\n[{k[7:]}] {f['time']} {f['severity']}{'' if w else ' UNVERIFIED'}\n  {f['problem']}\n  FIX {f['fix']}\n  VERIFIER {w and w['why'][:500]}")
        else: no.append((f['time'],f['problem'][:110]))
print('\nturned down:'); [print(' ',*x) for x in no]
