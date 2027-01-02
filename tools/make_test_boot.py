#!/usr/bin/env python3
"""Remplace UNIQUEMENT le noyau dans une copie de TON boot.img d'origine.

Usage : python3 make_test_boot.py boot-origine.img hello-g355h.bin
Produit : boot-test.img (pour TWRP) et boot-test.tar (pour Odin, case AP).
"""
import hashlib, struct, sys, tarfile

def main(stock_path, kernel_path):
    stock = open(stock_path, "rb").read()
    kernel = open(kernel_path, "rb").read()
    if stock[:8] != b"ANDROID!":
        sys.exit("Ce fichier n'est pas un boot.img Android. Rien n'a ete cree.")
    ksize, kaddr, rsize, _, ssize, _, _, page, dtsize = struct.unpack_from("<9I", stock, 8)
    # 0x8000 : valeur relative a une base 0, vue sur le SM-G355H. La RAM commence
    # a 0x80000000, le bootloader doit donc choisir lui-meme l'adresse (deduction,
    # pas verifiee). L'en-tete d'origine est conserve tel quel.
    if kaddr not in (0x8000, 0x80008000):
        sys.exit(f"Adresse noyau inattendue : {kaddr:#x}. Rien n'a ete cree.")
    print(f"En-tete : noyau {kaddr:#x}, ramdisk {struct.unpack_from('<I', stock, 20)[0]:#x}, DT {dtsize} octets")
    if page not in (2048, 4096, 8192, 16384):
        sys.exit(f"Taille de page inattendue : {page}. Rien n'a ete cree.")

    def pad(b):
        return b + b"\0" * (-len(b) % page)

    off, parts = page, []
    for size in (ksize, rsize, ssize, dtsize):
        if off + size > len(stock):
            sys.exit("boot.img tronque. Rien n'a ete cree.")
        parts.append(stock[off:off + size])
        off += len(pad(parts[-1]))
    parts[0] = kernel

    digest = hashlib.sha1()
    for i, part in enumerate(parts):
        if i == 3 and not part:
            continue
        digest.update(part)
        digest.update(struct.pack("<I", len(part)))
    header = bytearray(stock[:page])
    struct.pack_into("<I", header, 8, len(kernel))
    header[576:608] = digest.digest().ljust(32, b"\0")

    out = bytes(header) + b"".join(pad(p) for p in parts)
    if stock[off:off + 16] == b"SEANDROIDENFORCE":
        out += b"SEANDROIDENFORCE"
    open("boot-test.img", "wb").write(out)
    with tarfile.open("boot-test.tar", "w", format=tarfile.USTAR_FORMAT) as tar:
        tar.add("boot-test.img", arcname="boot.img")
    print("OK : boot-test.img et boot-test.tar crees.")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
