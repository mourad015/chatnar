# heartbeat-phone.wav: the same heartbeat plus its own harmonics at 250-900 Hz, so a phone speaker can play it
import subprocess
subprocess.run(['ffmpeg','-v','error','-y','-i','../assets/sfx/heartbeat.mp3','-filter_complex','[0:a]asplit=2[a][b];[b]lowpass=f=220,volume=26dB,asoftclip=type=atan,highpass=f=250,highpass=f=250,lowpass=f=900,volume=11dB[h];[a]volume=-9dB[l];[l][h]amix=inputs=2:normalize=0,alimiter=limit=0.8:level=0','-ar','48000','../assets/sfx/heartbeat-phone.wav'],check=True)
