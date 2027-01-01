"""Generate short arcade SFX as fixed-size, mono PCM16 samples."""
import numpy as np
rng=np.random.default_rng(16)
t=np.arange(16000)/32000
def pulse(f,slide=0):
 return np.sin(2*np.pi*(f*t+slide*t*t*.5))
def noise(width):
 return np.convolve(rng.normal(size=len(t)),np.ones(width)/np.sqrt(width),'same')
def env(k):return np.exp(-k*t)*np.minimum(t*900,1)*np.minimum((.5-t)*200,1)
sounds=[
 pulse(230,3200)*env(21),noise(5)*env(32)*np.minimum(45*t,1),
 (noise(16)+pulse(192,-700))*env(16),
 (noise(4)+pulse(130,-450)+.32*pulse(1810))*env(24),
 (noise(13)+np.sign(pulse(205,-800)))*env(13),
 (pulse(1370)+pulse(2055)*.37)*env(18),
 (pulse(830)+pulse(1245)+pulse(1660))*env(7),
 pulse(930,-2200)*env(18),np.sign(pulse(320,270))*env(7),
 (pulse(540,45)+pulse(810,67)+noise(15)*.25)*env(6),
 (pulse(380,-680)+noise(19)*.45)*env(6),
 (pulse(660,500)+pulse(990,750))*env(19)]
np.concatenate([np.clip(a*7400,-26000,26000) for a in sounds]).astype('<i2').tofile('Content/Arcade/Effects.pcm')
