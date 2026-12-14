"""Build transparent flipbooks for the approved Steel Dragon artificial sun."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter
import math as m
import random
import numpy as np
P=Path(__file__).resolve().parents[1]/'assets/dragons/steel_dragon'
D=P/'artificial_sun'
Q=Image.Resampling.LANCZOS
raw=Image.open(D/'source_core.png').convert('RGBA')
SPECS={'core':(128,128,24,6),'form':(400,238,40,5),'ground':(248,72,16,4),
       'feed':(164,120,24,6),'outro':(164,120,24,6),'flare':(166,166,24,6),
       'charge':(174,174,6,3),'ring':(224,224,7,4),'stream':(132,36,8,4),
       'sparks':(164,120,7,4),'shock_hit':(170,172,13,4),'anchor':(280,152,16,4),
       'roar':(208,134,15,5),'haze':(240,112,14,4)}
def c(v):return min(1.,max(0.,v))
def ss(v):v=c(v);return v*v*(3-2*v)
def alpha(col,a):return (*col,round(255*c(a)))
def fresh(w,h):return Image.new('RGBA',(w,h))
def line(d,p,w,col):
 if len(p)>1:d.line(p,fill=col,width=max(1,round(w)),joint='curve')
def hot(ds,p,w,a):
 if a<.035 or len(p)<2:return
 line(ds[0],p,w+4.2,alpha((244,51,5),a*.75))
 line(ds[1],p,w+1.25,alpha((255,123,19),a))
 line(ds[2],p,max(.9,w-.25),alpha((255,224,117),a*.94))
def layers(w,h):
 ls=[fresh(w,h) for _ in range(3)];return ls,[ImageDraw.Draw(i) for i in ls]
def combine(ls,blur=4):
 a=ls[0].filter(ImageFilter.GaussianBlur(blur));a.alpha_composite(ls[0].filter(ImageFilter.GaussianBlur(1.5)))
 a.alpha_composite(ls[1]);a.alpha_composite(ls[2]);return a
def bez(a,b,d,e,u):
 v=1-u;return tuple(v**3*A+3*v*v*u*B+3*v*u*u*C+u**3*E for A,B,C,E in zip(a,b,d,e))
def jagged(d,x,y,theta,length,width,op,bright):
 vx,vy=m.cos(theta),m.sin(theta);nx,ny=-vy,vx
 def p(a,b):return (x+a*length*vx+b*width*nx,y+a*length*vy+b*width*ny)
 d.polygon([p(-.68,0),p(-.13,-.88),p(.08,-.51),p(.58,0),p(-.02,.77)],fill=alpha((255,103,10),op))
 d.polygon([p(-.49,0),p(-.03,-.37),p(.52,0),p(-.07,.26)],fill=alpha((255,247,207) if bright else (255,197,69),op*.94))
def core(w,h,f,n):
 u=f/n*m.tau
 # The same photographic plasma from the approved original; displace the surface without shifting its silhouette.
 a=np.asarray(raw.resize((112,112),Q)).copy()
 yy,xx=np.mgrid[:112,:112];dx=xx-55.5;dy=yy-55.5;r=np.hypot(dx,dy);th=np.arctan2(dy,dx)
 k=(1-np.clip((r-44)/13,0,1))
 X=np.clip(xx+k*(2.6*np.sin(u+dy*.15)+1.9*np.sin(2*u+th*5)),0,110.99);Y=np.clip(yy+k*(2.6*np.sin(u-dx*.16)+1.2*np.cos(2*u+th*4)),0,110.99)
 ix=X.astype(int);iy=Y.astype(int);x=(X-ix)[...,None];y=(Y-iy)[...,None]
 p=(1-y)*((1-x)*a[iy,ix]+x*a[iy,ix+1])+y*((1-x)*a[iy+1,ix]+x*a[iy+1,ix+1])
 rgb=p[:,:,:3]+(np.sin(th*5+u+3*r/55)*.5+.5)[...,None]*np.array([10,4,1])
 a[:,:,:3]=np.clip(rgb,0,255).astype('uint8')
 t=fresh(w,h);t.alpha_composite(Image.fromarray(a),(8,8));return t
def form(w,h,f,n):
 t=3.52*f/(n-1); ls,ds=layers(w,h); root=200; G=221; sy=44
 rng=random.Random(5126)
 for j,r in enumerate([-157,-118,-71,73,120,159]):
  born=.49+j%3*.067+(j%2)*.09;z=ss((t-born)/.44)
  if z<=0:continue
  for k in range(9):
   jx=rng.uniform(-6,6);a=(root+r+jx,G+rng.uniform(-6,4))
   b=(root+r*(.65+(.62*(j%3))/2)+rng.uniform(-18,18),G-76-(j%3)*31+rng.uniform(-8,8))
   d=(root+r*.58+rng.uniform(-15,15),sy-34+(j%3)*27+rng.uniform(-8,8))
   e=(root+(.19*r)*ss((t-.98)/1.68)+jx*.62,sy+rng.uniform(-9,16))
   fore=ss((t-born-k*.009)/(.49+.08*k%3))
   tail=ss((t-2.67-j*.061-k*.009)/(.39+.087*(j%3)))
   if fore<=tail:continue
   for k2 in range(2,40,3):
    u=(k2+.5)/40
    if u<tail or u>fore:continue
    pts=[]
    for p in range(k2-1,min(k2+3,41)):
     q=p/40; x,y=bez(a,b,d,e,q); dither=m.sin(q*14+t*14+k*3)*m.sin(m.pi*q)
     pts.append((x+dither*2.8,y+dither*1.9))
    flick=.42+.58*m.exp(-((u-(t*(.9+.03*k)+j*.13+k*.19)%1)/.16)**2)
    hot(ds,pts,1.35+(k%6)*.19,z*flick)
 return combine(ls,5.3)
def ground(w,h,f,n):
 ls,ds=layers(w,h);g=36; rng=random.Random(411)
 for j in range(15):
  a=[]
  for k in range(10):
   d=k/9; side=-1 if j%2 else 1
   x=w/2+side*d*(70+(j%6)*8);y=g+d*(j-7)*2.3+rng.uniform(-5,5)*d**.3
   a.append((x,y))
  line(ds[1],a,2,alpha((41,12,9),.66))
  for k in range(9):
   a1=(.55+.35*m.sin(f/n*m.tau*2+k*.8+j)**2)*(1-.46*k/9)
   hot(ds,a[k:k+2],1.26,a1*.65)
 return combine(ls,4)
def feed(w,h,f,n,dying):
 ls,ds=layers(w,h); G=103; sy=49; X=w/2; rng=random.Random(10649)
 t=(f/(n-1)*3.23 if dying else f/n*2.4)
 for j,d in enumerate([-63,-39,-17,16,37,62]):
  for k in range(5):
   jx=rng.uniform(-4,4);s=rng.uniform(0.8,1.26); ph=rng.random()
   q=ss((t-(.25,.55,.81,.64,.40,.72)[j]-k*.012)/(.31+j%3*.048)) if dying else 0.
   if q>=1:continue
   a=(X+d+jx,G+3+jx*.34);b=(X+d+jx*1.8,G-20-abs(d)*.17);v=(X+d*.40+jx*1.3,sy+11);e=(X+d*.37+jx,sy-3)
   for h0 in range(0,27,3):
    u=h0/27
    if u<q:continue
    pts=[]
    for l in range(h0,h0+4):
     z=l/27;x,y=bez(a,b,v,e,z)
     pts.append((x+m.sin(l*.44+t*9+ph*5)*m.sin(m.pi*z)*2.6,y))
    l=1-abs(u-((t*s+ph)%1));hot(ds,pts,1+(k%3)*.4,(.25+.57*l**3)*(1-q)**.66)
 return combine(ls,4)
def flare(w,h,f,n,charge):
 ls,ds=layers(w,h);x=w/2;y=h/2; rng=random.Random(4430)
 u=(f/(n-1) if charge else f/n); phase=u*m.tau
 for j in range(23):
  a=rng.random()*m.tau;span=rng.uniform(.21,.82); height=rng.uniform(7,25);off=rng.random()
  if charge:
   born=ss((u-off*.22)/.8); r0=47-20*born; height*=1-.77*born
   pts=[(x+(r0+height*m.sin(m.pi*z))*m.cos(a+span*z+.31*born),y+(r0+height*m.sin(m.pi*z))*m.sin(a+span*z+.31*born)) for z in np.linspace(0,1,23)]
  else:
   r0=47; height*=.54+.46*m.sin(phase+(off*m.tau))**2
   pts=[(x+(r0+height*m.sin(m.pi*z))*m.cos(a+span*z),y+(r0+height*m.sin(m.pi*z))*m.sin(a+span*z)) for z in np.linspace(0,1,23)]
  hot(ds,pts,.75+(j%3)*.32,.19+.57*m.sin(phase+off*5)**2)
 if charge:
  for j in range(11):
   a=j*.571+u*.44;rr=74-55*ss(u)
   pts=[(x+(rr+16*(1-z))*m.cos(a+.29*(1-z)),y+(rr+16*(1-z))*m.sin(a+.29*(1-z))) for z in np.linspace(0,1,16)]
   hot(ds,pts,2.15,.35+.53*u)
 return combine(ls,4.4)
def ring(w,h,f,n):
 ls,ds=layers(w,h);X=w/2;Y=h/2;u=f/(n-1); rng=random.Random(2411)
 for j in range(150):
  a=j/150*m.tau;b=(j+1.44)/150*m.tau
  rg=91+2*m.sin(a*17+u*8)+1.7*m.sin(a*37-4*u)
  pts=[(X+rg*m.cos(v),Y+rg*m.sin(v)) for v in [a,(a+b)/2,b]]
  hot(ds,pts,2.1+(j%3)*.55,(.91-.46*u)*(.75+.25*m.sin(a*6)**2))
  rad=rg+rng.uniform(3,14);en=rng.uniform(.25,.91)*(1-u*.65)
  if j%2:hot(ds,[pts[1],(X+rad*m.cos((a+b)/2+.017),Y+rad*m.sin((a+b)/2+.017))],.86+(j%3)*.41,en)
 return combine(ls,3.7)
def stream(w,h,f,n):
 ls,ds=layers(w,h);y=h/2; i0=4; i1=w-3
 r=random.Random(5911)
 for j in range(8):
  ht=(8-j*.73); pts=[]
  for i in range(i0,i1,4):
   u=(i-i0)/(i1-i0);env=m.sin(m.pi*u**1.55)**.54
   s=(-1 if j%2 else 1)
   pts.append((i,y+s*ht*env+m.sin(i*.083+j*1.8)*env*2))
  for k in range(0,len(pts)-1,2):
   a=.74+.23*m.sin(k*.28-f/n*m.tau+j*.41)
   hot(ds,pts[k:k+3],3.0 if j<3 else 2.0,a)
 tip=ds[2]
 for j in range(17):
  a=(r.random()+f/n)%1;x=18+a*(w-29);dy=r.uniform(-3.4,3.4)
  line(tip,[(x-7,y+dy-1),(x+9,y+dy+.5)],1,alpha((255,244,177),.14+.45*m.sin(m.pi*a)))
 return combine(ls,3.6)
def impact(key,w,h,f,n):
 ls,ds=layers(w,h);X=w/2; Y=93 if key=='shock_hit' else h/2
 rng=random.Random(47920 if key=='sparks' else 10870);t=f/30
 if key=='shock_hit':
  for j,(u,v,L,t0,wd) in enumerate([(-18,3,58,-2.13,5),(7,5,67,-1.24,8),(21,14,51,-.79,6),(26,17,38,-.46,4),(4,-1,53,-1.63,5),(-15,15,36,-2.31,4)]):
   q=max(0,1-t/.232)**1.04
   if q<=0:continue
   tx=X+u+16*ss(t/.21);ty=Y+v-5*ss(t/.19);l=L*(.65+.35*ss(t/.062))*(.7+.3*q)
   vx,vy=m.cos(t0),m.sin(t0);nx,ny=-vy,vx
   def Z(a,b):return tx+a*l*vx+b*wd*nx,ty+a*l*vy+b*wd*ny
   for dd,wid,col,op in [(ds[0],1.35,(251,65,3),.68),(ds[1],1.18,(54,10,9),.99),(ds[1],1.,(255,108,17),1),(ds[2],.53,(255,246,210),1)]:
    dd.polygon([Z(-.24,0),Z(.12,.99*wid),Z(.26,.62*wid),Z(.74,0),Z(.38,-.29*wid),Z(.23,-.68*wid)],fill=alpha(col,q*op))
 for j in range(52 if key=='shock_hit' else 35):
  lag=rng.uniform(-.019,.044);age=t-lag
  a=rng.uniform(-2.13,-.06) if key=='shock_hit' else rng.uniform(-1.14,.83)
  v=rng.uniform(91,255); life=rng.uniform(.13,.39 if key=='shock_hit' else .23)
  r=rng.uniform(.62,1.89); l=rng.uniform(6,19);xo=rng.uniform(-12,10);yo=rng.uniform(-12,8)
  if not 0<=age<=life:continue
  vx=m.cos(a)*v;vy=m.sin(a)*v; x=X+xo+vx*age;y=Y+yo+vy*age+335*age*age
  e=(1-age/life)**1.1
  jagged(ds[1],x,y,m.atan2(vy+670*age,vx),l,r,e,j%3!=0)
  if j%4==0:jagged(ds[0],x,y,a,l*1.15,r*2.2,e*.8,False)
 return combine(ls,4.0)
def sweep(key,w,h,f,n):
 ls,ds=layers(w,h);rng=random.Random(8821);u=f/(n-1);x=w/2;y=(h-20 if key=='anchor' else h*.55)
 if key=='haze':
  for j in range(11):
   a=j*.59;span=.34+(j%3)*.21
   pts=[]
   for d in range(15):
    th=a+span*d/14
    pts.append((x+(.21+.72*u)*w*.49*m.cos(th),y+(.21+.72*u)*h*.42*m.sin(th)))
   line(ds[0],pts,6,alpha((255,130,48),m.sin(m.pi*u)*.23))
  return ls[0].filter(ImageFilter.GaussianBlur(3.1))
 if key=='roar':
  for j in range(2):
   a0=(u-j*.22)/.72
   if not 0<a0<1:continue
   for k in range(10):
    a=-.96+k*.214; pts=[]
    for v in np.linspace(a,a+.156,14):
     pts.append((x+16+(27+53*a0)*m.cos(v),y+(22+52*a0)*m.sin(v)))
    line(ds[0],pts,4,alpha((255,156,55),(1-a0)**1.3*.53))
    line(ds[1],pts,1,alpha((255,217,162),(1-a0)**1.3*.45))
 for j in range(70 if key=='anchor' else 40):
  side=-1 if j%2 else 1;v=rng.uniform(45,178);s=rng.uniform(14,133);ox=rng.uniform(4,29);delay=rng.random()*.15
  e=u-delay
  if e<0:continue
  xx=x+side*(ox+v*e*.82); yy=y-s*e+90*e*e
  if key=='roar':xx=x+(side*.68+.27)*(ox+v*e*.58);yy-=10
  if yy>y+7:continue
  theta=m.atan2(-s+180*e,side*v*.82)
  jagged(ds[1],xx,yy,theta,14*(1-u)+3,1.5,(1-u)**1.15,j%4!=0)
  if j%5==0:jagged(ds[0],xx,yy,theta,22*(1-u)+4,3,(1-u)*.8,False)
 if key=='anchor':
  for j in range(12):
   for side in [-1,1]:
    end=33+78*ss(u/.74)+j*1.2
    a=[(x+side*(end-v*1.8),y-(4+j)*m.sin(v*m.pi/18)+1.2*m.sin(v+j)) for v in range(19)]
    hot(ds,a,2.1,(1-u)**1.3*(.65-.024*j))
 return combine(ls,4.0)
def make(k,w,h,f,n):
 if k=='core':return core(w,h,f,n)
 if k=='form':return form(w,h,f,n)
 if k=='ground':return ground(w,h,f,n)
 if k in ('feed','outro'):return feed(w,h,f,n,k=='outro')
 if k in ('flare','charge'):return flare(w,h,f,n,k=='charge')
 if k=='ring':return ring(w,h,f,n)
 if k=='stream':return stream(w,h,f,n)
 if k in ('sparks','shock_hit'):return impact(k,w,h,f,n)
 return sweep(k,w,h,f,n)

for key,(w,h,n,cols) in SPECS.items():
 sheet=fresh(w*cols,h*((n+cols-1)//cols))
 for f in range(n):sheet.alpha_composite(make(key,w,h,f,n),((f%cols)*w,(f//cols)*h))
 sheet.save(D/(key+'.png'),optimize=True)
icon=fresh(128,128);d=ImageDraw.Draw(icon)
d.rounded_rectangle((4,4,123,123),radius=19,fill=(31,15,15,255),outline=(144,74,42,255),width=3)
icon.alpha_composite(make('flare',166,166,4,24).resize((123,119),Q),(2,0))
icon.alpha_composite(raw.resize((68,68),Q),(30,24))
s=make('feed',164,120,7,24).resize((115,84),Q);icon.alpha_composite(s,(6,41))
icon.save(P/'icon_11.png',optimize=True)
