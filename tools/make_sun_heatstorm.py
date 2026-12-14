"""Transparent hand-shaped hot-wind layers for Artificial Sun's casting ward."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFilter
from math import sin,cos,pi,tau
import random
W,H,N,C=288,224,20,5
D=Path(__file__).resolve().parents[1]/'assets/dragons/steel_dragon/artificial_sun'
def layer():return Image.new('RGBA',(W,H))
def cl(c,a):return (*c,round(255*max(0,min(1,a))))
def sheet(front):
 out=Image.new('RGBA',(W*C,H*(N//C)))
 for f in range(N):
  t=f/N*tau;r=random.Random(9173)
  diffuse,wind,sparks=layer(),layer(),layer()
  d=ImageDraw.Draw(diffuse);l=ImageDraw.Draw(wind);p=ImageDraw.Draw(sparks)
  for j in range(24):
   phase=r.random()*tau;r0=r.uniform(89,107);yg=r.uniform(-19,38);span=r.uniform(.21,.67)
   a=phase+t*(1 if j%4 else 2);e=.41+.52*sin(1.5*phase+t)**2
   rr=r0+(5+4*sin(phase))*sin(t*2+j)
   for k in range(16):
    u=k/16;b=a+span*u;b2=a+span*(k+1)/16
    if (sin((b+b2)/2)>0)!=front:continue
    y=lambda b,u:111+yg+47*sin(b)-18*u+5*sin(t+b*8)*sin(pi*u)
    x=lambda b,u:144+(rr+5*sin(b*7-t)*sin(pi*u))*cos(b)
    pts=[(x(b,u),y(b,u)),(x(b2,(k+1)/16),y(b2,(k+1)/16))]
    a0=e*sin(pi*(k+.5)/16)**.85
    d.line(pts,fill=cl((248,55,6),a0*.77),width=9-(j%3))
    l.line(pts,fill=cl((255,113,20),a0),width=4-(j%2))
    if j%4!=2:l.line(pts,fill=cl((255,212,116),a0*.85),width=1)
  for j in range(98):
   q=r.random();rho=r.uniform(25,109);hei=r.uniform(-56,25);lag=r.random()*tau;span=r.uniform(1.7,9.6)
   a=lag+t*(1 if j%3 else 2)
   if (sin(a)>0)!=front:continue
   x=144+rho*cos(a);y=117+hei+31*sin(a)+5*sin(a*2+t)
   z=(.28+.68*sin(t*2+lag*3)**2)*q
   points=[(x,y),(x+sin(a)*span,y-1-(cos(a)*span*.55))]
   p.line(points,fill=cl((255,132,21),z),width=2 if j%7 else 3)
   if j%3==0:p.point((x,y),fill=cl((255,239,177),z))
  a=diffuse.filter(ImageFilter.GaussianBlur(5.2))
  a.alpha_composite(diffuse.filter(ImageFilter.GaussianBlur(2.05)));a.alpha_composite(wind);a.alpha_composite(sparks)
  out.alpha_composite(a,((f%C)*W,(f//C)*H))
 return out
for side in ('front','back'):sheet(side=='front').save(D/f'storm_{side}.png',optimize=True)
