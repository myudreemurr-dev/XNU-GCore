# Build sous Windows

Cette procédure compile le smoke-test freestanding ARMv7 du projet depuis Windows.

## Outils requis

1. **GNU Arm Embedded Toolchain** pour Windows, avec `arm-none-eabi-gcc`, `arm-none-eabi-readelf` et `arm-none-eabi-objdump` dans le `PATH`.
2. **GNU Make** dans le `PATH` (par exemple via MSYS2).
3. **PowerShell** (inclus dans Windows).

Ouvre un nouveau terminal après avoir modifié le `PATH`.

## Compiler

Depuis la racine du dépôt, dans PowerShell :

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\scripts\build-windows.ps1
```

Le résultat attendu est :

```text
build\xnu-gcore-smoke.elf
```

Le script nettoie d'abord le répertoire de build, compile les sources ARMv7-A Cortex-A7, puis inspecte l'en-tête et les sections ELF.

## Limites importantes

- Cette cible valide uniquement l'assemblage et l'édition de liens d'un petit programme freestanding.
- L'ELF est lié à l'adresse générique définie dans `kernel/linker.ld`. Cette adresse n'est pas une adresse de chargement Samsung validée.
- Ce fichier n'est ni un boot.img Android, ni un fichier Odin, ni un noyau XNU.
- Ne pas renommer l'ELF en `.tar.md5`, ne pas le placer dans Odin et ne pas le flasher.
- La partition Recovery et TWRP sont hors périmètre et doivent rester intactes.

La prochaine étape technique est l'étude du format exact du boot image Samsung et du noyau Linux fournisseur, sans écriture sur l'appareil.
