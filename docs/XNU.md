# XNU

`third_party/xnu` est un sous-module vers les sources officielles d'Apple, au tag
`xnu-4570.1.46` (licence APSL, voir les fichiers de licence du sous-module).

```sh
git submodule update --init --depth 1
```

## Pourquoi ce tag

Parmi les tags examinés (1228, 1504, 2422, 3789, 4570, 4903, 6153, 7195),
4570.1.46 est le premier à contenir `osfmk/arm/start.s`.

## Ce que ça ne fait pas

- XNU n'est ni compilé ni lié par le Makefile de ce projet.
- Il n'y a pas de code de plateforme pour le SC8830 (SM-G355H).
- Cette version n'est pas celle d'iPhone OS 1.0 : rien ne garantit qu'elle puisse
  lancer son userland.
