"""Everything that is painted by numbers: roasted maple, shrink paint, bakelite, the film, the wall, what the window lets through, the room that lacquer and chrome mirror. Linear colours, places in panel units / 100"""
import numpy as np, cv2, math
pi=math.pi
st=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((np.asarray(x,'f4')-a)/(b-a),0,1))
def field(shape,cx,cy,seed,oct=4,ro=.5):      # smooth noise around 0, spread about 1; cx, cy = size of its biggest lumps in pixels
    r=np.random.default_rng(seed); h,w=shape; z=np.zeros(shape,'f4'); a=1.; n=0.
    for _ in range(oct):
        gx,gy=max(3,int(w/cx)+4),max(3,int(h/cy)+4); g=r.normal(size=(gy,gx)).astype('f4'); mx,my=np.meshgrid((np.arange(w)/cx+1).astype('f4'),(np.arange(h)/cy+1).astype('f4')); z+=a*cv2.remap(g,mx,my,cv2.INTER_CUBIC,borderMode=cv2.BORDER_REFLECT); n+=a*a; a*=ro; cx=max(cx/2,1.); cy=max(cy/2,1.)
    return z/math.sqrt(n)*1.35
def lines(shape,n,L,seed,ang=.03,w=1,lo=.2,shift=4,base=0.):
    r=np.random.default_rng(seed); z=np.zeros(shape,'f4'); h,wd=shape
    for _ in range(n): x,y=r.uniform(0,wd),r.uniform(0,h); l=L*r.uniform(.25,1.6); a=base+r.normal(0,ang); cv2.line(z,(int(x*16),int(y*16)),(int((x+l*math.cos(a))*16),int((y+l*math.sin(a))*16)),float(r.uniform(lo,1)),w,cv2.LINE_AA,shift)
    return z
lerp=lambda a,b,t:np.asarray(a,'f4')*(1-t[...,None])+np.asarray(b,'f4')*t[...,None]
def ramp(t,stops): x=[s[0] for s in stops]; return np.stack([np.interp(t,x,[s[1][i] for s in stops]) for i in range(3)],-1).astype('f4')
soft=lambda a,s:cv2.GaussianBlur(np.asarray(a,'f4'),(0,0),s)

def maple(X,Y,ppu,seed=2):
    """a neck of roasted maple, X along the strings: honey, with brown veins and short dark pores -> colour, height, gloss"""
    sh=X.shape; f=lambda a,b,s,o=4,r=.5:field(sh,a*ppu,b*ppu,seed*100+s,o,r); w=Y+.05*f(3.4,.9,1,2); v=.5+.5*np.sin(2*pi*(w/.27+.55*f(4.2,.5,2,3))); fine=f(1.6,.014,3,4,.65); pa=f(2.2,.55,4,3); po=lines(sh,int(sh[0]*sh[1]/ppu**2*210),.07*ppu,seed+1,.02); t=np.clip(.50+.17*(v-.5)*1.6+.085*fine+.10*pa,0,1)
    c=ramp(t,[(0,(.250,.135,.066)),(.35,(.440,.265,.142)),(.62,(.600,.395,.228)),(1,(.730,.520,.330))]); c=lerp(c,(.230,.120,.058),np.clip(po*.55,0,1)); return c,.55+.05*fine-.22*po,np.clip(.5+.2*pa+.2*po,0,1)
def shrink(X,Y,ppu,seed=3):
    """black shrink paint, as on old projectors: short worms, close together -> height 0..1"""
    sh=X.shape; f=lambda a,s,o=2,r=.5:field(sh,a*ppu,a*ppu,seed*100+s,o,r); a=f(.031,1); b=f(.021,2); return np.clip(1-np.abs(a+.45*b)*1.25,0,1)**1.25
def bakelite(X,Y,ppu,seed=1):
    """marbled a little, brown black -> colour, clouds 0..1"""
    sh=X.shape; f=lambda a,b,s,o=4,r=.55:field(sh,a*ppu,b*ppu,seed*100+s,o,r); v=np.clip(.40+.17*f(.9,.4,1,3)+.10*f(.25,.12,2,3),0,1); return ramp(v,[(0,(.0085,.0076,.0074)),(.5,(.0150,.0124,.0115)),(1,(.0270,.0200,.0170))]),v
def wall(X,Y,ppu,seed=4):
    """a painted wall in a cheap room: roller marks, a stain where the water came in -> colour, height"""
    sh=X.shape; f=lambda a,b,s,o=4,r=.5:field(sh,a*ppu,b*ppu,seed*100+s,o,r); big=f(4.,3.,1,4,.55); run=np.clip(f(.30,3.6,2,4,.6)*.5+f(1.4,5.,3,2)*.6-.55,0,1); t=np.clip(.52+.13*big-.34*run,0,1); c=ramp(t,[(0,(.020,.0205,.0215)),(.5,(.058,.059,.061)),(1,(.092,.093,.095))]); return c,.5+.10*f(.045,.055,4,3,.6)+.10*f(.5,.6,5,3)
# ---------------------------------------------------------------- light through a blind, rain on the pane; places = where it falls on the ground
TH=math.radians(24); CT,ST=math.cos(TH),math.sin(TH)
def rain(u,v,ppu,seed=6):
    """water running down the pane (v upwards): dark cores, bright rims -> about 1"""
    sh=u.shape; r=np.random.default_rng(seed); h=np.zeros(sh,'f4'); H,W=sh; u0,v0=float(u[0,0]),float(v[0,0]); U1,V1=float(u.max()),float(v.max()); um,vm=float(u.min()),float(v.min())
    acc=np.zeros(sh,'f4'); P=np.stack([np.zeros(1)]*2)
    to=lambda uu,vv:((uu*CT-vv*ST),(uu*ST+vv*CT))
    for _ in range(int((U1-um)*5.2)):
        a=r.uniform(um,U1); b=r.uniform(vm,V1); L=r.uniform(.8,4.5); n=int(L*14); t=np.linspace(0,1,n); wob=np.cumsum(r.normal(0,.020,n)); wob=np.convolve(wob,np.ones(5)/5,'same'); x,y=to(a+wob,b-t*L); yield_=np.stack([(x-RX[0])*ppu,(RY[1]-y)*ppu],-1); k=r.uniform(.030,.095)*ppu; cv2.polylines(acc,[np.round(yield_*16).astype('i4')],False,float(r.uniform(.5,1.)),max(1,int(k)),cv2.LINE_AA,4); e=yield_[-1]; cv2.circle(acc,(int(e[0]*16),int(e[1]*16)),int(k*1.05*16),1.,-1,cv2.LINE_AA,4)
    for _ in range(int((U1-um)*(V1-vm)*1.6)): e=(r.uniform(0,W),r.uniform(0,H)); cv2.circle(acc,(int(e[0]*16),int(e[1]*16)),int(r.uniform(.015,.075)*ppu*16),float(r.uniform(.4,.9)),-1,cv2.LINE_AA,4)
    a=soft(acc,.012*ppu); rim=np.clip(soft(acc,.055*ppu)-a*.75,0,1); return np.clip(1-.80*a+1.9*rim,.10,1.7)
RX,RY=(-13.,14.),(-7.5,10.)
def gobo(ppu=70,wet=True):
    X,Y=np.meshgrid(np.arange(RX[0],RX[1],1/ppu,dtype='f4'),np.arange(RY[1],RY[0],-1/ppu,dtype='f4')); u=X*CT+Y*ST; v=-X*ST+Y*CT; r=np.random.default_rng(2); p=.86; k=np.floor(v/p); tilt=r.normal(0,.012,60)[(k.astype(int)+30)%60]; du=r.uniform(-.035,.035,60)[(k.astype(int)+30)%60]
    fr=(v+tilt*u)/p-k; hang=np.where(k==1,np.clip((u-1.2)*.075,0,.5),0); o=st(.0,.05,fr-.20-du-hang)*(1-st(-.05,0,fr-.80-du*.5)); cord=1-.75*(np.exp(-((u+3.55)/.035)**2)+np.exp(-((u-4.7)/.035)**2)); frame=st(-9.6,-9.3,u)*(1-st(-.05,.05,np.abs(u-.62)-.26)*0-(np.abs(u-.62)<.24)*1.)*(1-st(9.4,9.7,u)); z=np.clip(o*cord*frame,0,1)
    if wet: z=z*rain(u,v,ppu)
    z=z*(.30+.70*np.exp(-(np.maximum(X+2.5,0)/6.2)**2))*(.62+.38*st(-3.4,.6,Y)); return np.clip(z/1.7,0,1)
def room(n=1100,h=800):
    """what lacquer and chrome see: a dark room, one window with its blind, a lamp in the street, a door that stands ajar. n x h over X -15..15, Y -8..14 (first row = Y 14)"""
    y,x=np.mgrid[0:h,0:n].astype('f4'); X=x/n*30-15; Y=14-y/h*22; base=.010+.020*np.exp(-((X+7)/7)**2-((Y-9)/6)**2); z=base[...,None]*np.array([.90,.96,1.05],'f4'); u=X+.42*Y; wi=((u>-6.6)&(u<-1.4)&(Y>2.4)&(Y<12.8)).astype('f4'); fr=((Y+.03*X)/.62)%1; wi*=np.clip((fr-.30)/.08,0,1)*np.clip((1.-fr)/.08,0,1); wi[np.abs(u+4.0)<.17]=.02; gra=np.clip((Y-.5)/11,0,1)*np.clip(1.2-(u+6.6)/9,0,1); z+=(soft(wi,2.6)*gra*1.35)[...,None]*np.array([.97,.985,1.],'f4')
    bx=np.exp(-(((X+11.6)/1.45)**2+((Y-12.2)/1.25)**2)**3); z+=(soft(bx,7)*8.5)[...,None]*np.array([1.,.985,.95],'f4'); do=((np.abs(X-8.6-.05*Y)<.34)&(Y>-2)&(Y<11)).astype('f4'); z+=(soft(do,5)*.60)[...,None]*np.array([1.,.97,.90],'f4'); return np.clip(z,0,4)
# ---------------------------------------------------------------- the pictures on the film
def frame(i,w=420,h=290):
    """tiny scenes, grey, 0..1: the leader, a street lamp in the rain, a staircase, a road, a window"""
    y,x=np.mgrid[0:h,0:w].astype('f4'); a=(x/w-.5)*w/h; b=y/h-.5; r=np.random.default_rng(30+i); z=np.zeros((h,w),'f4'); g=field((h,w),60,60,40+i,4)
    if i==0:
        d=np.hypot(a,b); z=.46+.05*g; ang=(np.arctan2(a,-b)/(2*pi))%1; z=z*(1-.30*(ang<.62)); z[(np.abs(d-.40)<.008)|(np.abs(d-.345)<.008)]=.10; z[(np.abs(a)<.0045)|(np.abs(b)<.0045)]=.10
    elif i==1:
        cx,cy=.34,-.30; t=np.clip(1-np.abs((a-cx)/np.maximum(b-cy,.001))/.62,0,1); z=.05+.50*st(0,.5,t)*(b>cy)*np.exp(-(b-cy)*1.5)+.9*np.exp(-((a-cx)**2+(b-cy)**2)/.0016); z+=.30*lines((h,w),420,46,5,.03,1,.1,base=1.72)*(.15+st(0,.6,t)); z[(np.abs(a-cx)<.009)&(b>cy+.03)]=.02; z[(b>.40)]=z[(b>.40)]*.6+.10; f=((np.abs(a+.06)<.040-.02*(b<.06))&(b>.02)&(b<.42))|(np.hypot((a+.06)/1.,(b+.005)/1.1)<.030)|((np.abs(a+.06)<.055)&(np.abs(b+.022)<.006)); z=np.where(soft(f,1.2)>.5,.012,z)
    elif i==2:
        d=np.hypot(a*1.05+.04,b*1.25-.03); an=np.arctan2(b*1.25-.03,a*1.05+.04); s=(np.log(np.maximum(d,.012))*1.55+an/(2*pi)); q=(s*1.)%1; step=((an/(2*pi)*22+np.floor(s)*.5)%1); z=.06+.55*(q>.42)*(.35+.65*step)*st(.02,.6,d); z+=.8*np.exp(-(d/.045)**2)
    elif i==3:
        e=b+.06; t=np.maximum(e,.0001); z=np.where(e<0,.10+.20*np.exp(-np.abs(e)*9)+.03*g,.05+.16*np.exp(-t*3)); mid=(np.abs(a)<t*.035)&(((.10/t)*2.2)%1<.55)&(e>0); z=np.where(mid,.72,z); z=np.where((np.abs(np.abs(a)-t*.95)<t*.030)&(e>0),.42,z); z+=.9*np.exp(-((a-.07)**2+(e-.012)**2)/.00022)+.9*np.exp(-((a-.115)**2+(e-.012)**2)/.00022)+.25*np.exp(-((a-.09)**2+(e-.03)**2)/.006); z+=.16*lines((h,w),320,40,8,.03,1,.1,base=1.68)
    else:
        q=((b+.03*a)/.085)%1; wi=(np.abs(a)<.46)&(np.abs(b)<.40); z=.03+.62*wi*(q>.45)*(.55+.45*np.exp(-((a+.2)**2+(b+.1)**2)/.12)); z[(np.abs(a)<.012)]=.02; f=((np.hypot((a-.17)/1.,(b-.02)/1.25)<.085)|((np.abs(a-.17)<.15)&(np.abs(b+.055)<.014))|((np.abs(a-.17)<.085)&(b<-.055)&(b>-.15))|((np.hypot((a-.17)/1.9,(b-.40)/1.45)<.18))); z=np.where(soft(f,1.6)>.5,.012,z)
    z=soft(z,1.3)+.018*r.normal(size=(h,w)); vig=1-.45*st(.32,.75,np.hypot(a/1.4,b)); z=z*vig; z+=.20*lines((h,w),3,h*1.2,60+i,.01,1,.3,base=pi/2); return np.clip(z,0,1)
