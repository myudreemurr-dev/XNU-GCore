#!/usr/bin/env python3
"""Execute le binaire exact du telephone dans QEMU et relit le framebuffer."""
import os, struct, subprocess, sys, time, zlib

FB, W, H = 0x9D700000, 480, 800
raw, png = "build/fb.raw", "build/fb.png"
if os.path.exists(raw):
    os.remove(raw)
# -m 1536 : la RAM de "virt" commence a 0x40000000 et doit couvrir 0x9d700000.
q = subprocess.Popen(
    ["qemu-system-arm", "-M", "virt", "-cpu", "cortex-a7", "-m", "1536",
     "-display", "none", "-serial", "none", "-monitor", "stdio",
     "-device", f"loader,file={sys.argv[1]},addr=0x80008000,cpu-num=0"],
    stdin=subprocess.PIPE, stdout=subprocess.DEVNULL, text=True)
time.sleep(3)
q.communicate(f"stop\npmemsave {FB:#x} {W*H*2} {raw}\nquit\n", timeout=30)
data = open(raw, "rb").read()
px = struct.unpack(f"<{W*H}H", data)
checks = {(0, 0): 0x0000, (30, 260): 0xFFFF, (10, 610): 0xF800,
          (170, 610): 0x07E0, (330, 610): 0x001F}
for (x, y), want in checks.items():
    assert px[y * W + x] == want, f"pixel {x},{y}: {px[y*W+x]:#06x} != {want:#06x}"
rows = b"".join(
    b"\0" + b"".join(bytes(((p >> 11) * 255 // 31, ((p >> 5) & 63) * 255 // 63,
                            (p & 31) * 255 // 31)) for p in px[y*W:(y+1)*W])
    for y in range(H))
def chunk(t, d):
    return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
open(png, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0))
                      + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))
print("OK : framebuffer conforme, image dans", png)
