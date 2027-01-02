# Premier test sur SM-G355H

**Experimental.** Premier test (MEC a l'ecran) reussi sur un SM-G355H le 02/01/2027. Ce test remplace la
partition `boot` : Android ne demarrera plus tant qu'elle n'est pas restauree.
C'est une exception assumee aux regles du README ; le recovery (TWRP) n'est pas touche.

## 1. Sauvegarder (obligatoire)

TWRP (Volume haut + Home + Power) > Backup > cocher **Boot** seulement.
Copier `boot.emmc.win` (dossier `TWRP/BACKUPS/...`) sur le PC **et** le garder
sur la carte SD. Le renommer `boot-origine.img` sur le PC.

## 2. Fabriquer l'image

    python make_test_boot.py boot-origine.img hello-g355h.bin

Si le script refuse, ne rien flasher et copier son message.

## 3. Flasher (au choix)

- TWRP : Install > Install Image > `boot-test.img` > partition **Boot**.
- Odin : `boot-test.tar` dans la case AP (ou PDA). **Re-Partition decoche**,
  aucun PIT. Mode download : Volume bas + Home + Power.

## 4. Observer (filmer l'ecran)

| Resultat | Interpretation probable |
|---|---|
| "MEC. XNU-GCORE 0.2" et les infos | le code tourne et l'ecran relit 0x9d700000 |
| Logo Samsung fige | image non lancee, ou ecran ne relisant pas cette zone |
| Redemarrage en boucle | plantage, refus du bootloader ou watchdog |
| Image decalee ou couleurs fausses | mauvais format ou mauvaise adresse d'ecran |

## 5. Restaurer

Retirer la batterie, relancer TWRP, Restore > Boot.
