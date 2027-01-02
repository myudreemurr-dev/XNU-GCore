#!/usr/bin/env python3
"""Emballe un binaire plat ARMv7 dans un Mach-O 32 bits (un segment, LC_UNIXTHREAD)."""
import struct, sys

VMADDR = 0xD0000000

code = open(sys.argv[1], "rb").read()
seg_size, thread_size = 56, 16 + 17 * 4
cmds = seg_size + thread_size
fileoff = 28 + cmds
vmsize = (len(code) + 0xFFF) & ~0xFFF
header = struct.pack("<7I", 0xFEEDFACE, 12, 9, 2, 2, cmds, 1)   # ARM, ARMv7, executable
segment = struct.pack("<2I16s8I", 1, seg_size, b"__TEXT",
                      VMADDR, vmsize, fileoff, len(code), 5, 5, 0, 0)
regs = [0] * 17
regs[15] = VMADDR                                               # pc
thread = struct.pack("<4I17I", 5, thread_size, 1, 17, *regs)
open(sys.argv[2], "wb").write(header + segment + thread + code)
