"""Draw the original pixel sprite atlas, including its type and menu art."""
from PIL import Image, ImageDraw, ImageFilter, ImageChops
from math import sin,cos,pi
import random
random.seed(43)
atlas=Image.new('RGBA',(2048,2048))
out=open("Source/GoGoNinjaBlast/Sprites.h","w")
print("#pragma once\nnamespace blast { struct Tile {int x,y,w,h;};",file=out)
X=Y=H=0
def new(w,h):
 global im,d
 im=Image.new('RGBA',(w,h))
 d=ImageDraw.Draw(im)
def save(name):
 global X,Y,H
 w,h=im.size
 if X+w>=2048: X=0;Y+=H+2;H=0
 assert Y+h<2048
 atlas.paste(im,(X,Y))
 print(f'inline constexpr Tile {name} = {{{X},{Y},{w},{h}}};',file=out)
 X+=w+2;H=max(h,H)
def C(c):return '#'+c if isinstance(c,str) else c
def r(x,y,a,b,c):d.rectangle((x,y,a,b),C(c))
def p(c,*v):d.polygon(v,C(c))
def l(c,*v,w=1):d.line(v,C(c),width=w)
def e(x,y,a,b,c):d.ellipse((x,y,a,b),C(c))
def outline(c,sz=1):
 global im,d
 mask=im.getchannel("A").filter(ImageFilter.MaxFilter(sz*2+1))
 u=Image.new("RGBA",im.size,C(c));u.putalpha(mask);u.alpha_composite(im)
 im=u;d=ImageDraw.Draw(im)
ink='070820';white='fffeee';ice='89faff';red='ff203c';wine='a30935';gold='ffbe38'
new(4,4);r(0,0,3,3,'ffffff');save('White')
# Each row forms one pixel of a hand drawn 5 by 7 alphabet
font={
'A':'0e11111f111111','B':'1e11111e11111e','C':'0f10101010100f','D':'1e11111111111e','E':'1f10101e10101f','F':'1f10101e101010','G':'0f10101711110f','H':'1111111f111111','I':'1f04040404041f','J':'0702020212120c','K':'11121418141211','L':'1010101010101f','M':'111b1515111111','N':'11191513111111','O':'0e11111111110e','P':'1e11111e101010','Q':'0e11111115120d','R':'1e11111e141211','S':'0f10100e01011e','T':'1f040404040404','U':'1111111111110e','V':'11111111110a04','W':'1111111515150a','X':'11110a040a1111','Y':'11110a04040404','Z':'1f01020408101f',
'0':'0e11131519110e','1':'040c040404040e','2':'1e01010e10101f','3':'1e01010e01011e','4':'02060a121f0202','5':'1f10101e01011e','6':'0e10101e11110e','7':'1f010204080808','8':'0e11110e11110e','9':'0e11110f01010e','!':'04040404040004','-':'0000001f000000','/':'01010204081010',':':'00040400040400','+':'0004041f040400','.':'00000000000c0c','?':'0e110102040004','>':'00100804081000','<':'00010204020100'}
new(96*7,9)
for char,data in font.items():
 for j,b in enumerate(bytes.fromhex(data)):
  for i in range(5):
   if b&(16>>i):d.point(((ord(char)-32)*7+i+1,j+1),'white')
save('Alphabet')
# Title: broad, chamfered hand lettered capitals.
def letters(word):
 for i,c in enumerate(word):
  x=3+i*24
  def poly(*coords,color=white):p(color,*[n+(x if j%2==0 else 0) for j,n in enumerate(coords)])
  def box(a,b,f,g,col=white):r(x+a,b,x+f,g,col)
  if c in 'GO':
   poly(0,5,5,0,17,0,21,4,21,24,17,28,4,28,0,24)
   box(8,6,13,22,0)
   if c=='G':box(10,9,21,11,0);box(11,12,16,16)
  if c=='N':
   box(0,0,6,28);box(15,0,21,28);poly(6,0,15,14,15,28,6,14)
  if c=='I':box(0,0,11,28)
  if c=='J':
   box(13,0,21,22);poly(0,14,8,14,8,21,21,21,21,24,17,28,4,28,0,24)
  if c=='A':
   poly(0,28,0,6,5,0,17,0,21,5,21,28,14,28,14,22,7,22,7,28)
   box(8,6,13,15,0)
  if c=='B':
   poly(0,0,17,0,21,4,21,11,18,14,21,17,21,24,17,28,0,28)
   box(8,6,13,11,0);box(8,17,13,22,0)
  if c=='L':box(0,0,8,28);box(0,21,20,28)
  if c=='S':poly(21,0,21,6,8,6,8,10,21,15,21,24,17,28,0,28,0,22,13,22,13,19,0,14,0,5,5,0)
  if c=='T':box(0,0,21,6);box(7,2,15,28)
  if c=='!':poly(0,0,11,0,9,19,2,19);box(2,22,9,28)
def logo(word,cols,scale):
 global im,d
 new(155,30);letters(word)
 if 'I' in word:im.paste(im.crop((49,0,155,30)),(39,0)); im=im.crop((0,0,112,30))
 else: im=im.crop((0,0,100 if word=='GOGO' else 136,30))
 mask=im.getchannel("A");w,h=mask.size
 new(w+33,h+21)
 for y in range(29):
  for x in range(w):
   if mask.getpixel((x,y)):
    dx=x+int((30-y)*.26)+14;dy=y+int((w-x)*.047)+3
    c=cols[0 if y==0 or not mask.getpixel((x,y-1)) else 3 if y>26 or not mask.getpixel((x,y+1)) else 2 if y>=15 else 1]
    d.point((dx,dy),C(c))
 for y in (5,8,19,24):
  x=17+(29-y)//4
  l(cols[1 if y<15 else 2],random.randint(0,14),y+int(w*.047)+3,x,y+int(w*.047)+3)
 face=im.copy()
 for i in range(1,5):
  shadow=Image.new("RGBA",im.size,C(cols[4]));shadow.putalpha(face.getchannel("A"));im.alpha_composite(shadow,(-i//2,i))
 im.alpha_composite(face)
 outline('07041d',2)
 im=im.resize((int(im.width*scale),int(im.height*scale)),0)
 save('Logo'+word.rstrip('!'))
logo('GOGO',['fffde6','ffef74','ffbd2e','ff881f','bc3723'],1.3)
logo('NINJA',['ffffff','fffefa','defbff','7ce1ff','3863ba'],2.3)
logo('BLAST!',['fff898','ff6339','ff2738','d80a3d','791036'],1.9)
for name,c,b,shade in [('Play','f6273c','ff8461','ac0736'),('Select','ff5035','ffbe63','be1234'),('Sub','101936','4b699c','11142b'),('Focus','1d3265',ice,'11142b')]:
 new(179,31)
 for i,col in enumerate((ink,shade,b,c)):
  a=[0,1,1,2][i];y=[0,1,1,2][i];z=[30,29,26,25][i]
  p(col,a+8,y,178-a,y,170-a,z,a,z)
 save(name)
new(21,21)
p('ffffff',10,0,13,7,20,10,13,13,10,20,7,13,0,10,7,7)
p('98aac9',10,0,10,10,7,7,0,10,10,10,7,13,10,20,10,10,13,13,20,10,10,10,13,7)
e(8,8,12,12,ink);save('Star')
new(13,13);p(white,2,0,12,6,2,12);save('Triangle')
new(19,13);p(white,0,11,2,2,5,1,14,1,17,2,18,11,15,12,12,9,6,9,3,12)
r(3,5,7,5,ink);r(5,3,5,7,ink);r(12,6,13,7,ink);r(14,3,15,4,ink);save('Pad')
new(15,13);p(white,0,4,3,4,7,1,7,11,3,8,0,8);l(white,10,4,11,5,11,7,10,8);l(white,12,2,14,4,14,8,12,10);save('Audio')
new(15,13)
for x in [0,14]:
 for y in [0,12]:
  l(white,x,abs(y-4),x,y,x+(4 if not x else -4),y,w=2)
save('Expand')
new(15,15);p(red,1,4,4,1,7,4,10,1,13,4,13,7,7,13,1,7);l('ffaba1',2,5,4,3,5,4);l(wine,6,11,8,11,13,6);outline(ink);save('Heart')
new(13,13);p('ff742e',6,1,11,6,6,11,1,6);p('fff481',6,2,9,6,6,9,3,6);r(5,4,6,7,white);outline(ink);save('Gem')
new(14,12);p(red,0,9,4,7,2,3,6,5,8,0,9,4,13,2,11,7,13,8,7,9,5,12,5,9);l('ff733b',1,10,8,6);save('Leaf')
new(64,64)
for j in range(32,0,-1):e(32-j,32-j,31+j,31+j,(255,255,255,int(180*(1-j/32)**2)))
save('Glow')
new(18,18);p(white,9,0,10,7,17,9,10,10,9,17,8,10,0,9,8,7);save('Glint')
def ninja(t,i):
 dark,mid,bright,rim,belt=[('111334','2e3163','545989',ice,red),('251130','571b4a','9a3559','ffc565','ff782e'),('26153d','4b3388','9654bf','ff88ed','e143d3')][t]
 idle=i in (0,1);air=i>7
 y=0 if i in (0,3,6,9) else 1
 x=24 if idle else 27
 new(50,48)
 # boots and layered cloth
 poses=[(10,45,33,45),(10,45,33,45),(5,43,33,35),(13,38,33,45),(20,38,21,45),(33,35,5,43),(33,45,13,38),(21,45,20,38),(11,45,32,37),(7,38,31,44)]
 for j,(u,v) in enumerate((poses[i][:2],poses[i][2:])):
  k=u+3 if u<19 else u+1
  if 12<u<29:k+=6
  b=v-8
  l(ink,23,28,k,b,u,v-2,w=10);l(dark,23,28,k,b,u,v-2,w=8)
  l(mid if j else dark,22,26,k,b-2,u-2,v-3,w=4)
  l(bright if j else mid,k-2,b+1,u-2,v-4,w=2)
  l(rim if j else bright,k+2,b-2,k+4,b)
  l(dark,u-3,v-3,u+5,v-1,w=4);l(ink,u-3,v,u+5,v)
  l(bright,u+1,v-3,u+4,v-2)
 # chest, rear arm, shoulder
 l(ink,x-1,18,22,29,w=16);l(mid,x-1,18,22,29,w=13)
 l(dark,x+1,19,21,28,w=9);l(bright,x+4,19,25,26,w=2)
 l(belt,15,26,28,28,w=3);r(26,26,28,28,gold)
 l(ink,x-6,19,12,24,9,21,w=8);l(dark,x-6,19,12,24,9,21,w=6)
 l(bright,10,21,13,21,18,18,w=2);l(rim,9,19,11,19)
 e(x-12,15,x-2,23,dark);l(bright,x-11,19,x-8,16,x-4,17,w=2)
 # hood and eyes
 e(x-9,y+2,x+8,y+18,dark);p(mid,x-9,y+11,x-9,y+7,x-5,y+3,x+3,y+3,x-3,y+6,x-5,y+12)
 l(rim,x-9,y+9,x-7,y+5,x-4,y+3,x+3,y+3,x+6,y+5)
 p(ink,x-3,y+8,x+9,y+7,x+8,y+15,x+5,y+17,x-2,y+14)
 l(white if not t else 'ffb537',x+2,y+10,x+6,y+11,x+7,y+10,w=2)
 p(mid,x,y+14,x+7,y+12,x+8,y+15,x+3,y+17);l(bright,x+6,y+12,x+8,y+12)
 p(belt,x-10,y+9,x+7,y+6,x+9,y+8,x,y+9,x-9,y+12)
 l('ff9676',x-6,y+8,x+6,y+6)
 p(wine,x-11,13+y,x,16+y,x+7,16+y,x+4,21+y,x-5,19+y)
 l(belt,x-10,14+y,x,17+y,x+6,16+y,w=3)
 if t==1:
  p('55253a',x-19,10,x-5,1,x+4,1,x+18,10)
  p('d77537',x-18,8,x-4,1,x+4,1,x+17,8)
  for n in range(-14,17,5):l('ffb24c',x+n,8,x+n//3,2)
  l('fff59c',x-18,8,x+17,8)
 if t==2:
  p('fdd6b6',x,9,x+11,8,x+8,15,x+4,16)
  l(ink,x+1,10,x+6,12,x+9,10,w=2);r(x+5,11,x+7,11,red)
  p('fffbce',x,11,x-4,2,x+5,8);p('fffbce',x+6,8,x+11,2,x+10,9)
 outline(ink)
 if t:im.paste(im.transpose(Image.Transpose.FLIP_LEFT_RIGHT),(0,0))
 return im
for t,name in enumerate(('Hero','Guard','Caster')):
 frames=[ninja(t,i) for i in range(10)]
 new(500,48)
 for i,f in enumerate(frames):im.paste(f,(50*i,0))
 save(name)
new(148,19)
for k in range(4):
 for j in range(33):
  y=8+int((2+j/10)*sin(j*.21+k*pi/2))-j//8;x=k*37+34-j
  r(x,y,x,y+max(1,6-j//6),wine);r(x,y,x,y+max(0,4-j//6),red)
  if j%12<6:r(x,y,x,y,'ff7044')
save('Scarf')
new(58,12);r(1,5,18,7,'553047')
for x in range(2,18,3):r(x,5,x,6,gold)
r(16,2,18,10,gold);r(19,5,49,7,'73cfff');p(white,19,4,50,4,56,2,52,6,19,6)
r(7,4,13,9,'282755');r(7,4,13,5,'787cb4');r(9,4,9,5,ice)
outline(ink);save('Sword')
new(148,148)
for rad,a,col in [(72,1.12,(42,197,255,90)),(72,1.06,'71faff'),(69,1.0,white),(65,.93,(82,195,255,115))]:
 for j in range(135):
  t=j/134*2*a-a;thick=int((1-(t/a)**2)*9)
  l(col,74+cos(t)*(rad-thick),74+sin(t)*(rad-thick),74+cos(t)*rad,74+sin(t)*rad,w=2)
save('Arc')
new(144,36)
for i in range(3):
 x=i*48+24
 for a in [-1,1]:
  y=[2,10,24][i]
  p('32153b',x,18,x+a*11,y+4,x+a*22,y,x+a*16,y+11,x+a*10,y+10,x+a*5,y+17)
  l('f260b7',x,18,x+a*11,y+4,x+a*22,y,w=2)
  l('933990',x+a*9,y+9,x+a*16,y+6,w=2)
 e(x-9,10,x+9,28,'e13351');e(x-7,11,x+6,24,'fff1bd');e(x-3,13,x+3,23,ink);r(x-1,16,x+1,19,red)
outline(ink);save('Wisp')
new(90,94)
for a in [-1,1]:
 def poly(c,*v):p(c,*[45+a*q if j%2==0 else q for j,q in enumerate(v)])
 poly('461047',0,34,32,21,26,52,41,83,10,72,0,85)
 poly('981447',0,30,29,25,23,56,37,77,0,56)
 l(ink,45,58,45+a*18,74,45+a*23,88,w=16)
 l('674486',45,57,45+a*18,72,45+a*23,87,w=9)
 l(ink,45+a*15,89,45+a*31,89,w=7)
 for j in range(4):
  y=35+6*j
  poly(ink,1,y,18,y-5,22,y+6,1,y+10)
  poly('583268',2,y,17,y-3,18,y+1,2,y+5)
  l('ca689d',47 if a==1 else 43,y+4,45+a*18,y,w=1)
 for j in range(4):
  y=32+j*5
  poly(ink,14,y,29,y-4,38,y+7,21,y+12)
  poly('752547',15,y,29,y-3,36,y+5,20,y+9)
  l(gold,45+a*20,y+8,45+a*36,y+4,w=2)
 poly('e6473b',10,21,26,16,35,2,33,17,13,30)
 poly('fff78a',10,21,26,16,35,2,28,19)
 poly('240d31',0,6,10,8,17,17,18,30,0,37)
 poly('843067',0,8,9,9,14,16,0,14)
 poly('ef3938',0,16,16,13,11,24,14,29,7,40,0,41)
 poly('ff8851',0,18,15,14,9,20)
 poly(ink,0,25,14,18,8,27,0,29)
 l('ffff81',45+a*4,25,45+a*11,21,w=2)
 poly(ink,0,31,11,29,6,38,0,38)
 poly(white,5,33,10,26,8,35)
 poly(gold,0,17,12,3,4,18)
 r(40,56,50,62,gold)
e(42,56,48,62,red);outline(ink,2);save('Oni')
# Architectural tiles
for t,name in enumerate(('Roof','Moss','Fort','Shrine')):
 new(96,160)
 a,b,c,g=[('10132c','283668','5064a2','9bbfff'),('0b202b','16504d','238574','a4f48e'),('1f1021','602335','af4842','ffbd68'),('190e29','48204d','734695','ef99fa')][t]
 r(0,0,95,159,ink)
 for j in range(0,96,16):
  r(j,32,j+13,159,a);r(j+1,39,j+1,110,b)
  for i in range(6):
   y=random.randint(35,150);x=j+random.randint(2,12);l(ink,x,y,x,y+random.randint(3,27))
 for x in [9,61]:
  r(x,46,x+25,91,ink);r(x+2,49,x+23,86,'9e3241')
  for i in range(x+3,x+22,5):r(i,51,i+3,83,'ff9044' if t!=1 else '77c384');r(i,50,i+3,60,'ffcd6a')
  for j in range(x+1,x+25,5):l(ink,j,47,j,88,w=2)
  for j in [58,72,80]:l(ink,x,j,x+25,j,w=2)
 r(0,31,95,34,b);r(0,27,95,30,a);r(0,26,95,26,c)
 for j in range(0,96,24):
  r(j,22,j+5,40,ink);r(j+1,24,j+3,38,b);r(j+1,32,j+3,34,c)
 for x in range(0,96,12):
  r(x,1,x+10,17,b);r(x,1,x+10,4,c)
  l(a,x,9,x+10,9);l(c,x,10,x+10,10)
  for j in (0,6):
   r(x+j,2,x+j+3,18,a);r(x+j+1,4,x+j+2,17,c);l(g,x+j+1,2,x+j+1,7)
  e(x,13,x+10,23,ink);e(x+1,14,x+9,21,c);e(x+2,15,x+8,21,a);e(x+4,16,x+6,19,b);r(x+4,16,x+5,16,g)
 r(0,0,95,1,g);r(0,2,95,2,c)
 for i in range(14):
  x=random.randint(0,95);l(white,x,0,x+3,0)
 if t==1:
  for i in range(85):
   x=random.randrange(96);y=random.randrange(9);r(x,y,x+2,y+2,random.choice([g,c,b]))
 save(name)
new(40,85)
r(6,10,10,84,'5f2730');r(6,11,7,84,'bf4e38');r(4,4,11,13,ink);r(2,10,34,13,ink);l(gold,3,10,34,10)
l(ink,25,13,25,23);r(21,19,29,24,ink);e(17,22,33,44,'ca103a');e(19,22,31,44,'ff522b');e(21,23,29,42,'ffac33');e(23,26,27,40,'fff380')
for i in range(25,43,4):l('ef5826',18,i,32,i)
r(20,44,30,46,ink);r(24,47,26,54,red);outline(ink);save('Lamp')
new(120,113)
for x in (20,91):
 r(x,12,x+9,112,'84213b');r(x,12,x+4,112,'ef4237');r(x,92,x+9,112,ink);r(x,90,x+9,92,gold)
r(10,30,110,34,'c83433');r(5,11,114,16,'c82630')
p(ink,1,1,27,6,91,6,118,1,115,10,87,13,28,13,4,10)
l(gold,3,6,28,10,91,10,116,6,w=2);r(52,15,68,35,gold);r(53,16,67,34,ink)
l(gold,60,18,65,25,60,32,55,25,60,18,w=2)
outline(ink);save('Gate')
new(64,21)
for x in range(0,64,16):
 p('631432',x,20,x+8,1,x+15,20);p('ff4232',x,19,x+8,1,x+9,12);l('ffdfbb',x+3,14,x+8,1)
outline(ink);save('Spikes')
atlas.save("Content/Arcade/Sprites.png")
print("}",file=out)
