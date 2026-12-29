"""K210 desktop smoke test. Stub only the device boundaries, never open a port."""
import binascii
from pathlib import Path
import runpy
import struct
import sys
from types import SimpleNamespace
from unittest.mock import patch

class Port:
    UART1, UART2, UART3 = 1, 2, 3
    def __init__(self, number, baud, **kw):
        self.baud = baud
        self.rx = b''
        self.tx = []
    def any(self):
        return len(self.rx)
    def readline(self):
        value, self.rx = self.rx, b''
        return value
    def write(self, data):
        self.tx.append(data)
        return len(data)

class Frame:
    def __init__(self):
        self.labels = []
    def resize(self, w, h):
        assert (w,h) == (160,120)
        return self
    def draw_rectangle(self, *args, **kw):
        pass
    def draw_string(self, x, y, text, **kw):
        self.labels.append(text)
    def compressed(self, quality):
        self.size = 8300 if quality == 45 else 1250
        return self
    def to_bytes(self):
        return b'\xff\xd8' + bytes(self.size) + b'\xff\xd9'

def check(pair, kind):
    header, data = pair
    assert header[:3] == b'\0N' + kind
    assert struct.unpack('<HI', header[3:]) == (len(data), binascii.crc32(data))

regs = {0xf0:0x21, 0xf1:0x45}
sensor = SimpleNamespace(__read_reg=lambda k:regs.get(k,0), __write_reg=regs.__setitem__)
device = dict(machine=SimpleNamespace(UART=Port), sensor=sensor, ubinascii=binascii,
              ustruct=struct, lcd=SimpleNamespace(display=lambda *a:None), main_app=SimpleNamespace())
folder = Path(__file__).resolve().parents[1] / 'K210'
with patch.dict(sys.modules, device), patch.object(sys,'path',[str(folder)]+sys.path):
    runpy.run_path(str(folder/'main.py'))
    uart = sys.modules['machine'].UART
    assert uart(1,115200).baud == 115200
    port = uart(2,115200)
    assert port.baud == 460800
    assert not port.any() and regs[0xfe] == 0 and regs[0x13] == 160
    for cmd, u, v in [(3,121,75),(1,62,82)]:
        raw = bytes([1,cmd,0,65,0,85,13,10])
        port.m.rx = raw
        assert port.any() == len(raw) and port.readline() == raw
        assert (regs[0xd1],regs[0xd2]) == (u,v)
    port.write(b'\x01\x07')
    check(port.tx,b'A')
    image = Frame()
    sys.modules['lcd'].display(image)
    assert len(port.tx)==2
    port.m.rx = b'NV20901\r\n'
    assert not port.any()
    sys.modules['lcd'].display(image)
    check(port.tx[2:],b'J')
    assert image.labels == ['IR',' 90','Vor']
    sys.modules['lcd'].display(image)
    assert len(port.tx)==4
print('K210 start, UART, GC2145, overlay and JPEG fallback OK')
