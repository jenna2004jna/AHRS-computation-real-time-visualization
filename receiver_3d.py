import serial, struct
import matplotlib.pyplot as plt
import numpy as np

PORT = "/dev/pts/5"   # UPDATE from socat
FMT  = "<B I f f f H"
SIZE = struct.calcsize(FMT)

def crc16(data):
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = (crc<<1)^0x1021 if crc & 0x8000 else crc<<1
            crc &= 0xFFFF
    return crc

ser = serial.Serial(PORT,115200)

cube = np.array([
    [-1,-1,-1],[1,-1,-1],[1,1,-1],[-1,1,-1],
    [-1,-1,1],[1,-1,1],[1,1,1],[-1,1,1]
])

edges = [(0,1),(1,2),(2,3),(3,0),
         (4,5),(5,6),(6,7),(7,4),
         (0,4),(1,5),(2,6),(3,7)]

plt.ion()
fig = plt.figure()
ax = fig.add_subplot(111, projection="3d")

def rot(r,p,y):
    r,p,y = np.deg2rad([r,p,y])
    Rx = [[1,0,0],[0,np.cos(r),-np.sin(r)],[0,np.sin(r),np.cos(r)]]
    Ry = [[np.cos(p),0,np.sin(p)],[0,1,0],[-np.sin(p),0,np.cos(p)]]
    Rz = [[np.cos(y),-np.sin(y),0],[np.sin(y),np.cos(y),0],[0,0,1]]
    return np.array(Rz)@np.array(Ry)@np.array(Rx)

while True:
    raw = ser.read(SIZE)
    if len(raw)!=SIZE:
        continue

    h,ts,r,p,y,c = struct.unpack(FMT,raw)
    if h!=0xAA or crc16(raw[:-2])!=c:
        continue

    ax.cla()
    R = rot(r,p,y)
    pts = cube @ R.T

    for e in edges:
        p = pts[list(e)]
        ax.plot(p[:,0],p[:,1],p[:,2],'b')

    ax.set_xlim(-2,2)
    ax.set_ylim(-2,2)
    ax.set_zlim(-2,2)
    plt.pause(0.05)
