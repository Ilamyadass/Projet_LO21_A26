#!/bin/sh
# Compiler la fonction choisie, puis demander les paramètres.
cd "$(dirname "$0")" || exit 1
printf 'Fonction de qualité (1 ou 2) : '
IFS= read -r fonction || exit 1
case "$fonction" in
    1|2) ;;
    *) printf 'Choisir 1 ou 2.\n' >&2; exit 1 ;;
esac
printf 'Taille de population (20 à 200, Entrée = aléatoire) : '
IFS= read -r taille || exit 1
printf 'Taux de sélection en %% (10 à 90, Entrée = aléatoire) : '
IFS= read -r taux || exit 1
printf 'Nombre de générations (20 à 200, Entrée = aléatoire) : '
IFS= read -r generations || exit 1
: "${taille:=alea}" "${taux:=alea}" "${generations:=alea}"
make "f$fonction" || exit 1
exec "./ga_f$fonction" "$taille" "$taux" "$generations"
