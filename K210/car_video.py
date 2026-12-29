# K210, CanMV. Nur auf Anfrage ein JPEG aus dem aktuellen Displaybild.
import sys, machine, lcd, time, gc, ubinascii, ustruct
# GC2145: alle Seitenwechsel enden auf Seite 0. Keine Flash-Schreibzugriffe.
import sensor
lesen=sensor.__read_reg
setzen=sensor.__write_reg
def seite(n):
 setzen(0xfe,n)
def einstellen(ziel,satt,rot,werte=None):
 try:
  seite(0)
  if lesen(0xf0)!=0x21 or lesen(0xf1)!=0x45:return False
  seite(1)
  setzen(0x13,ziel)
  seite(2)
  setzen(0xd1,satt)
  setzen(0xd2,rot)
  seite(0)
  if werte is None:
   setzen(0x82,lesen(0x82)|2)
  else:
   setzen(0x82,lesen(0x82)&253)
   for i in range(3):setzen(0xb3+i,werte[i])
  return True
 finally:seite(0)

# GC2145, profile 0=Original, 1=Innenraum, 2=heller Raum.
profile=((104,50,50),(160,121,75),(128,76,62))
bereit=False
aktuell=1
manuell=None
blau=False
def licht(wahl,werte=None):
 global bereit,aktuell,manuell
 bereit=True
 aktuell=wahl;manuell=werte
 try:
  z,u,v=profile[wahl]
  if wahl==1 and not blau:u,v=62,82
  if einstellen(z,u,v,werte):print('K210 Profil',wahl,z,u,v)
 except Exception as e:print('Profilfehler',e)
def lichtbefehl(b):
 if b in (b'NL0\r\n',b'NL1\r\n',b'NL2\r\n'):
  licht(b[2]-48)
 elif len(b)==14 and b[:2]==b'NW' and b[2] in (48,49,50) and b[-2:]==b'\r\n':
  try:
   w=[int(b[i:i+3]) for i in (3,6,9)]
   if all(40<=v<=180 for v in w):licht(b[2]-48,w)
  except ValueError:pass

class Modul:
 def __init__(self,m):
  self.m=m
 def __getattr__(self,key):
  return getattr(self.m,key)
port=None
frage=None
startbilder=0
class Kanal(Modul):
 line=None
 def write(self,data):
  if isinstance(data,str):data=data.encode()
  if not data:return 0
  self.m.write(b'\x00NA'+ustruct.pack('<HI',len(data),ubinascii.crc32(data)))
  return self.m.write(data)
 def any(self):
  global frage,blau
  if not bereit:licht(1)
  if self.line:return len(self.line)
  if not self.m.any():return 0
  b=self.m.readline()
  if not b:return 0
  if b[:2] in (b'NL',b'NW'):
   lichtbefehl(b)
   return 0
  if b.startswith(b'NV'):
   if len(b)==9 and b.endswith(b'\r\n'):frage=b
   return 0
  if len(b)>=3 and b.endswith(b'\r\n') and b[0]<=9 and b[1]!=255:
   neu=b[0]==1 and b[1]==3
   if neu!=blau:
    blau=neu
    if aktuell==1:licht(aktuell,manuell)
  self.line=b
  return len(b)
 def readline(self):
  b=self.line
  self.line=None
  return b
class UART:
 UART1=machine.UART.UART1
 UART2=machine.UART.UART2
 UART3=machine.UART.UART3
 def __new__(cls,n,rate,*a,**kw):
  global port
  if n!=cls.UART2:return machine.UART(n,rate,*a,**kw)
  kw['timeout']=25
  port=machine.UART(n,460800,*a,**kw)
  print('K210 UART',port)
  return Kanal(port)
def display(img,*args,**kw):
 global frage,startbilder
 if startbilder and port is not None:
  startbilder-=1
  frage=b"NV00900\r\n"
 lcd.display(img,*args,**kw)
 if frage is None or port is None:return
 b=frage
 frage=None
 try:
  f=img.resize(160,120)
  f.draw_rectangle(0,102,160,18,color=(5,12,16),fill=True)
  f.draw_string(3,103,'IR',color=(255,255,255))
  for i in range(3):
   f.draw_rectangle(22+12*i,106,9,10,color=(50,240,190),fill=bool(b[2]&(4>>i)))
  f.draw_string(63,103,'%3d'%(int(b[3:6])),color=(255,255,255))
  if b[6]!=48:f.draw_string(98,103,('','Vor','Zurueck','Links','Rechts')[b[6]-48],color=(255,255,255))
  j=f.compressed(quality=45).to_bytes()
  if len(j)>8192:j=f.compressed(quality=25).to_bytes()
  if 100<len(j)<=8192:
   port.write(b'\x00NJ'+ustruct.pack('<HI',len(j),ubinascii.crc32(j)))
   n=port.write(j)
   if n!=len(j):print("Video unvollstaendig")
 except Exception as e:
  gc.collect()
  print('Video',e)
l=Modul(lcd)
l.display=display
m=Modul(machine)
m.UART=UART
sys.modules['lcd']=l
sys.modules['machine']=m
