# a picture as the plugin will show it: panel, embers up to the value, figures, names (only to look at; the plugin draws this itself later)
import sys,math; D,O,K=sys.argv[1],sys.argv[2],sys.argv[3]; sys.argv=['assets.py',D,O,K]; sys.path.insert(0,__import__('os').path.dirname(__import__('os').path.abspath(__file__))); from assets import *; K=float(K)
z,bl=picture('dark',False); g=np.clip(1-load('mask')[...,3:],0,1); l,b2=picture('lit',True)
A=show(z+behind(20)*g,bl,vig); B=show(l,b2,vig); m=np.zeros((H*S,W*S),'u1')
VAL=[.55,.30,.12,.45,0,.38,.42,1.,.36,.42,.5,.46,.55,.40,.62,.58]; PV=1; KEY=0
im=Image.fromarray(m); d=ImageDraw.Draw(im)
for i,v in enumerate(VAL):
    x,y=KX[i%8],KY[i//8]
    if v>0: d.pieslice([(x-60)*k,(y-60)*k,(x+60)*k,(y+60)*k],135,135+270*v,fill=255)
    d.ellipse([(x-20)*k,(y-20)*k,(x+20)*k,(y+20)*k],fill=0)
kx=lambda i:P(U(FX0+FIELD*(i+.5),613,SZ)[0],U(0,613,SZ)[1],SZ)
for i in (KEY,3): a,b=kx(i); d.rectangle([(a-60)*k,(b-26)*k,(a+60)*k,(b+26)*k],fill=255)
FR=[(791+119*i,499) for i in range(5)]; a,b=FR[PV]; d.rectangle([(a-54)*k,(b-37)*k,(a+54)*k,(b+37)*k],fill=255)
for i in (0,3,6,8,11,14,16,19,22,24,27,30): x=806+21*i; d.rectangle([(x-9)*k,440*k,(x+9)*k,458*k],fill=255)
for x,y in ((1262,860),(785,662)): d.ellipse([(x-12)*k,(y-12)*k,(x+12)*k,(y+12)*k],fill=255)
M=down(im); M=cv2.GaussianBlur(M,(0,0),.8*K)[...,None]; near=cv2.GaussianBlur(M[...,0],(0,0),14*K)[...,None]; C=A*(1-M)+B*M; C=1-(1-C)*(1-np.clip(near*(1-M),0,1)*np.array([.30,.065,.012]))
def text(C,items,col,glow=0.):
    q=new(); [put(q,*t) for t in items]; q=down(q)[...,None]
    if glow: h=cv2.GaussianBlur(q[...,0],(0,0),5*K)[...,None]; C=1-(1-C)*(1-np.clip(h*glow*np.array([1.,.25,.05]),0,1))
    return C*(1-q)+q*np.array(col)
CR=(.86,.83,.74); EM_=(1.,.52,.22)
def shade(C,items,a=.62): q=new(); [put(q,*t) for t in items]; q=np.clip(cv2.GaussianBlur(down(q),(0,0),4*K)*2.2,0,1)[...,None]; return C*(1-a*q)
nm=[('PATTERN','OFF'),('LAST','TRAIN'),('DEAD','END'),('NO','ALIBI'),('COLD','COFFEE')]; T1=[]; T2=[]
for i,((a,b),(p,q)) in enumerate(zip(FR,nm)):
    T=[(a,b-8,p,14.5,1.),(a,b+8,q,14.5,1.)]; C=shade(C,T,.75 if i!=PV else .35); (T2 if i==PV else T1).extend(T)
C=text(C,T1,CR); C=text(C,T2,(.10,.02,.005)) if 0 else text(C,T2,(1.,.93,.82))
C=text(C,[(1399,480,'AS PLAYED',13.5,1.),(1399,518,'NORMAL',13.5,1.),(1346,698,'INIT',17.5,1.6)],EM_,.35); C=text(C,[(881,805,'1/2 T',12.5,1.,'r')],EM_,.3)
q=Image.fromarray((np.clip(C,0,1)*255).astype('u1')).resize((W*2,H*2),Image.LANCZOS); d=ImageDraw.Draw(q); s2=2*K
for x,y,sg in ((1254,698,-1),(1438,698,1)): d.polygon([((x+sg*5)*s2,y*s2),((x-sg*4)*s2,(y-7)*s2),((x-sg*4)*s2,(y+7)*s2)],fill=(255,132,56))
for x,y in ((1459,481),(1459,519)): d.polygon([((x-4.5)*s2,(y-3)*s2),((x+4.5)*s2,(y-3)*s2),(x*s2,(y+3.5)*s2)],fill=(255,132,56))
def ptr(x,y,r0,r1,a,w,c): d.line([((x+r0*math.sin(a))*s2,(y-r0*math.cos(a))*s2),((x+r1*math.sin(a))*s2,(y-r1*math.cos(a))*s2)],fill=c,width=int(w*s2))
for i,v in enumerate(VAL): x,y=U(KX[i%8],KY[i//8],PZ); a,b=P(x,y,PZ+.14); ptr(a,b,31.5,36.5,math.radians(-135+270*v),2.4,(232,226,204))
d.rounded_rectangle([1382*s2,733*s2,1448*s2,759*s2],5*s2,outline=(196,188,164),width=int(1.2*s2)); f=ImageFont.truetype(F+'Barlow-SemiBold.ttf',int(14*s2)); d.text((1415*s2,746*s2),'SAVE',font=f,fill=(214,208,188),anchor='mm')
for x,t in ((1398,'?'),(1436,'')):
    d.ellipse([(x-12.5)*s2,(822-12.5)*s2,(x+12.5)*s2,(822+12.5)*s2],outline=(196,188,164),width=int(1.3*s2))
    if t: d.text((x*s2,822*s2),t,font=ImageFont.truetype(F+'Barlow-Bold.ttf',int(16*s2)),fill=(214,208,188),anchor='mm')
x,y=1436,822; d.rounded_rectangle([(x-6)*s2,(y-4)*s2,(x+3)*s2,(y+5)*s2],2*s2,fill=(214,208,188)); d.arc([(x+0)*s2,(y-3)*s2,(x+7)*s2,(y+3)*s2],-90,90,fill=(214,208,188),width=int(1.4*s2))
for (gx,gy),v in zip(GKN,(1.,.7,.55)):      # figures on the skirts of the guitar's knobs
    a0=math.radians(-135+270*v)
    for n in range(1,11):
        a=math.radians(-135+270*(n-1)/9)-a0+math.radians(35); r=.332; e=.8/100; cx,cy=G_(gx+r*100*math.sin(a),gy-r*100*math.cos(a),.13); t=Image.new('L',(60,60),0); ImageDraw.Draw(t).text((30,30),str(n),font=ImageFont.truetype(F+'Barlow-SemiBold.ttf',int(8.2*s2)),fill=255,anchor='mm'); t=t.rotate(-math.degrees(a),Image.BICUBIC); q.paste((66,64,60),(int(cx*s2)-30,int(cy*s2)-30),t)
    px,py=G_(gx+.33*0+42*math.sin(math.radians(35)),gy-42*math.cos(math.radians(35)),.10)
q=np.asarray(q.resize((W,H),Image.LANCZOS)).astype('f4')/255+grain; save(q,'mock.jpg',94)
