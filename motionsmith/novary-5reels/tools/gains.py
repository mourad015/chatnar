# gains.py project : set each act's music so that it sits 17.5 LU under the voice of the same act (measured), 2 rounds
import json,re,subprocess,sys,os
P='/home/user/chatnar/motionsmith/'+sys.argv[1]; os.chdir(P+'/audio'); FW=os.path.expanduser('~/.framewright/engines/motion-video-director/3.8.1/motion-video-director/framewright/fw-sfx.mjs')
src=open('build_cues.py').read(); keys=[(k,float(v)) for k,v in re.findall(r"g\('(\w+)',(-?\d+)\)",src)]
def lu(f,a,b):
    r=subprocess.run(['ffmpeg','-nostdin','-nostats','-ss',str(a),'-t',str(b-a),'-i',f,'-af',('pan=mono|c0=0.5*c0+0.5*c1,highpass=f=250,lowpass=f=8000,' if os.environ.get('PHONE') else '')+'ebur128','-f','null','-'],capture_output=True,text=True).stderr
    return float(re.findall(r'^\s+I:\s+(-?[\d.]+)',r,re.M)[-1])
if os.path.exists('music_gains.json'): os.remove('music_gains.json')
G=dict(keys)
for r in range(3):
    json.dump(G,open('music_gains.json','w')); subprocess.run(['python3','build_cues.py','music'],check=True,capture_output=True)
    subprocess.run(['node',FW,'_mus.json'],check=True,capture_output=True)
    C=[c for c in json.load(open('_mus.json'))['cues'] if '/music/' in c['file']]; assert len(C)==len(keys)
    out=[]
    for (k,_),c in zip(keys,C):
        a,b=c['t'],c['t']+c['dur']; v=lu('../assets/vo/vo_mix.wav',a,b); m=lu('../cache/mus/sfx.wav',a,b); d=v-m; out.append(f'{k} {v:.1f}/{m:.1f}={d:.1f}')
        if r<2: G[k]=round(G[k]+(d-17.5),1)
    print(sys.argv[1],r,' | '.join(out))
subprocess.run(['python3','build_cues.py'],check=True,capture_output=True); subprocess.run(['node',FW,'cues.json'],check=True,capture_output=True)
r=subprocess.run(['ffmpeg','-nostdin','-nostats','-i','../renders/audio/mix.wav','-af','ebur128=peak=true','-f','null','-'],capture_output=True,text=True).stderr
print(sys.argv[1],'MASTER',re.findall(r'^\s+(?:I|LRA|Peak):.*',r,re.M)[-3:])
