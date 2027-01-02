#!/usr/bin/env python3
"""Execute le binaire exact du telephone dans QEMU, avec des ATAGS factices."""
import os, struct, subprocess, sys, time, zlib

FB, W, H = 0x9D700000, 480, 800
raw, png = "build/fb.raw", "build/fb.png"
if os.path.exists(raw):
    os.remove(raw)

def tag(ident, body=b""):
    body += b"\0" * (-len(body) % 4)
    return struct.pack("<II", 2 + len(body) // 4, ident) + body

atags = (tag(0x54410001, bytes(12))
         + tag(0x54410002, struct.pack("<II", 0x30000000, 0x80000000))
         + tag(0x54410009, b"TEST QEMU (valeurs factices) mem=768M androidboot.serialno=SECRET123 fin\0")
         + bytes(8))
# Petit relais : r0=0, r1=0x1234 (factice), r2=ATAGS, puis saut au programme.
# 4 instructions, puis les 3 constantes lues par les "ldr".
stub = struct.pack("<7I", 0xE3A00000, 0xE59F1004, 0xE59F2004, 0xE59FF004,
                   0x1234, 0x80000100, 0x80008000)
key = int(sys.argv[2], 0) if len(sys.argv) > 2 else None
fake = []
if key is not None:
    png = f"build/fb-touche-{key:#x}.png"
    open("build/k1.bin", "wb").write(struct.pack("<I", 1))
    open("build/k2.bin", "wb").write(struct.pack("<I", key))
    fake = ["-device", "loader,file=build/k1.bin,addr=0x40250008,force-raw=on",
            "-device", "loader,file=build/k2.bin,addr=0x4025002c,force-raw=on"]
open("build/atags.bin", "wb").write(atags)
open("build/stub.bin", "wb").write(stub)
# -m 1536 : la RAM de "virt" commence a 0x40000000 et doit couvrir 0x9d700000.
q = subprocess.Popen(
    ["qemu-system-arm", "-M", "virt", "-cpu", "cortex-a7", "-m", "1536",
     "-display", "none", "-serial", "none", "-monitor", "stdio",
     "-device", f"loader,file={sys.argv[1]},addr=0x80008000,force-raw=on",
     "-device", "loader,file=build/atags.bin,addr=0x80000100,force-raw=on",
     "-device", "loader,file=build/stub.bin,addr=0x80001000,force-raw=on",
     "-device", "loader,addr=0x80001000,cpu-num=0", *fake],
    stdin=subprocess.PIPE, stdout=subprocess.DEVNULL, text=True)
time.sleep(4)
q.communicate(f"stop\npmemsave {FB:#x} {W*H*2} {raw}\nquit\n", timeout=30)
px = struct.unpack(f"<{W*H}H", open(raw, "rb").read())
assert {0x0000, 0xFFFF, 0xFFE0} <= set(px), "ecran inattendu"
rows = b"".join(
    b"\0" + b"".join(bytes(((p >> 11) * 255 // 31, ((p >> 5) & 63) * 255 // 63,
                            (p & 31) * 255 // 31)) for p in px[y*W:(y+1)*W])
    for y in range(H))
def chunk(t, d):
    return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
open(png, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
                      + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))
print("OK : image dans", png)
