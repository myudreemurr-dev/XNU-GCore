#!/usr/bin/env python3
"""Liste les instructions systeme (CP15) d'un noyau ARMv6 douteuses sur Cortex-A7.

Usage : python scan_cp15.py kernelcache.macho
Le rapport (cp15.txt) ne contient que des adresses et des noms d'operations,
aucun code d'Apple. Analyse heuristique des mots ARM alignes : des donnees
melees au code peuvent donner de faux positifs, et rien n'est execute.
"""
import struct, sys


def verdict(crn, crm, op2):
    if crn == 7:
        if crm in (6, 7, 10, 14) and op2 == 0:
            return "A PATCHER", "cache entier, supprime en ARMv7"
        if (crm, op2) in ((5, 0), (5, 1), (5, 4), (5, 6), (5, 7), (6, 1), (6, 2), (10, 1),
                          (10, 2), (10, 4), (10, 5), (11, 1), (14, 1), (14, 2), (8, 0)):
            return "ok", ""
        return "A VERIFIER", "operation de cache/attente ancienne"
    if crn == 15:
        return "A PATCHER", "registre propre a l'ARM1176"
    if crn in (9, 11, 12):
        return "A VERIFIER", "sens different selon le processeur"
    return "ok", ""


def code_sections(data):
    if struct.unpack_from("<I", data)[0] != 0xFEEDFACE:
        sys.exit("Ce n'est pas un Mach-O 32 bits.")
    off = 28
    for _ in range(struct.unpack_from("<I", data, 16)[0]):
        cmd, size = struct.unpack_from("<II", data, off)
        if cmd == 1:
            seg = data[off + 8:off + 24].rstrip(b"\0")
            for i in range(struct.unpack_from("<I", data, off + 48)[0]):
                s = off + 56 + i * 68
                name = data[s:s + 16].rstrip(b"\0")
                addr, length, start = struct.unpack_from("<III", data, s + 32)
                if name in (b"__text", b"initcode") and seg != b"__DATA":
                    yield seg.decode(), addr, data[start:start + length]
        off += size


def main(path):
    data = open(path, "rb").read()
    found = []
    for seg, addr, blob in code_sections(data):
        skip = -addr % 4
        for i in range(skip, len(blob) - 3, 4):
            w = struct.unpack_from("<I", blob, i)[0]
            # MCR/MRC vers cp15, condition "toujours"
            if w & 0xFF000F10 != 0xEE000F10:
                continue
            read, crn, crm = (w >> 20) & 1, (w >> 16) & 15, w & 15
            op1, op2 = (w >> 21) & 7, (w >> 5) & 7
            state, why = verdict(crn, crm, op2)
            found.append((state, addr + i, seg, f"{'MRC' if read else 'MCR'} "
                          f"p15,{op1},c{crn},c{crm},{op2}", why))
    lines = [f"{len(found)} instructions CP15 trouvees"]
    for state in ("A PATCHER", "A VERIFIER", "ok"):
        group = [f for f in found if f[0] == state]
        lines.append(f"\n== {state} : {len(group)}")
        if state != "ok":
            lines += [f"{a:#010x} {seg:15} {op:22} {why}" for _, a, seg, op, why in group]
    report = "\n".join(lines) + "\n"
    open("cp15.txt", "w").write(report)
    print(report)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
