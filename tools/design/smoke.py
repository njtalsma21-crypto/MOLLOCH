"""The smoke behind the guitar, a small simulation: ribbons that rise and curl up. smoke.py OUT.npy   -> 96 pictures of 530 x 291 (panel 440..1500 x 0..582, half size), 0..1, a loop"""
import sys,os,numpy as np,cv2
Q=[float(v) for v in os.environ.get("SMOKE","2 .022 .0015 .9988 1.5").split()]      # how syrupy, how it rises, how it is stirred, how long it stays, how wide the sources are
W,H=530,291; S=2; w,h=W*S,H*S; N,M=96,24; r=np.random.default_rng(11); PX,PY=140,60      # a margin all around, so nothing wraps into view
gw,gh=(w+2*PX)//4,(h+2*PY)//4; u=np.zeros((gh,gw),'f4'); v=np.zeros((gh,gw),'f4'); D=np.zeros((h+2*PY,w+2*PX),'f4'); T=np.zeros((gh,gw),'f4')
fx,fy=np.meshgrid(np.fft.rfftfreq(gw),np.fft.fftfreq(gh)); k2=fx**2+fy**2; k2[0,0]=1; VIS=np.exp(-k2*Q[0]); gx,gy=np.meshgrid(np.arange(gw,dtype='f4'),np.arange(gh,dtype='f4')); X,Y=np.meshgrid(np.arange(w+2*PX,dtype='f4'),np.arange(h+2*PY,dtype='f4'))
def project(u,v): a,b=np.fft.rfft2(u)*VIS,np.fft.rfft2(v)*VIS; d=(fx*a+fy*b)/k2; return np.fft.irfft2(a-fx*d,s=u.shape).astype('f4'),np.fft.irfft2(b-fy*d,s=u.shape).astype('f4')
EM=[(420,642,15,1.0,.0),(560,646,8,1.1,1.1),(705,642,20,1.0,2.0),(850,646,10,1.1,3.3),(985,642,17,1.0,4.1),(1100,646,9,1.0,5.2),(250,500,12,.7,.6),(1240,560,14,.8,2.7)]
base=[(r.uniform(.6,2.4),r.uniform(0,6.28),r.uniform(0,6.28),r.uniform(-.5,.5)) for _ in range(9)]
def step(t):
    global u,v,D,T
    s=np.zeros_like(D)
    for x,y,rad,a,ph in EM: rad*=Q[4]; xx=x+20*np.sin(t*.031+ph)+9*np.sin(t*.083+2*ph); s+=a*(.72+.28*np.sin(t*.05+3*ph))*np.exp(-(((X-xx)/rad)**2+((Y-y)/(rad*.8))**2))
    D=np.maximum(cv2.GaussianBlur(D,(0,0),.45),s); T=np.maximum(T,cv2.resize(s,(gw,gh),interpolation=cv2.INTER_AREA)); v-=Q[1]*T
    for i,(k,p,q,e) in enumerate(base): v+=Q[2]*np.sin(k*gx/gw*6.28+p+t*.011*(1+e))*np.cos((3-k)*gy/gh*6.28+q); u+=1.2*Q[2]*np.sin(k*gy/gh*6.28+q-t*.013)*np.cos((3-k)*gx/gw*6.28+p)
    u,v=project(u,v); u*=.997; v*=.997
    ad=lambda q:cv2.remap(q,gx-u,gy-v,cv2.INTER_CUBIC,borderMode=cv2.BORDER_CONSTANT); u,v,T=ad(u),ad(v),np.maximum(ad(T)*.990,0); U,V=cv2.resize(u,(D.shape[1],D.shape[0]),interpolation=cv2.INTER_CUBIC)*4,cv2.resize(v,(D.shape[1],D.shape[0]),interpolation=cv2.INTER_CUBIC)*4; D=np.clip(cv2.remap(D,X-U,Y-V,cv2.INTER_CUBIC,borderMode=cv2.BORDER_CONSTANT)*Q[3],0,1.4)
out=[]; t=0
if len(sys.argv)>2:      # one picture, to look at
    for i in range(int(sys.argv[2])): step(t); t+=1
    q=np.clip(D[PY:PY+h,PX:PX+w],0,1.2)**1.15; cv2.imwrite(sys.argv[1],(np.clip(cv2.resize(.80*q+.34*cv2.GaussianBlur(q,(0,0),26),(W,H),interpolation=cv2.INTER_AREA),0,1)*255).astype('u1')); sys.exit()
for i in range(1000): step(t); t+=1
for i in range((N+M)*2):
    step(t); t+=1
    if i%2==0: q=D[PY:PY+h,PX:PX+w]; q=np.clip(q,0,1.2)**1.15; out.append(cv2.resize(.80*q+.34*cv2.GaussianBlur(q,(0,0),26),(W,H),interpolation=cv2.INTER_AREA))
out=np.array(out); a=np.linspace(0,1,M+2)[1:-1][:,None,None]; a=a*a*(3-2*a); loop=out[:N].copy(); loop[:M]=out[:M]*a+out[N:N+M]*(1-a); np.save(sys.argv[1],np.clip(loop,0,1).astype('f4')); print('smoke',loop.shape,loop.mean(),loop.max(),np.abs(np.diff(loop,axis=0)).mean(),np.abs(loop[-1]-loop[0]).mean())
