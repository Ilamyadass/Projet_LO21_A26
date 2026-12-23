PROJET LO21 — UTILISATION

Dans un terminal, se placer dans ce dossier puis lancer :
    ./lancer.sh
Le script demande la fonction, la taille de population, le taux de sélection
et le nombre de générations. Pour un paramètre aléatoire, appuyer sur Entrée.
Il faut un compilateur C, make et la bibliothèque mathématique standard.

Sans le script :
    make f1
    ./ga_f1 100 50 100
    make f2
    ./ga_f2 100 50 100
Les arguments sont la taille (20 à 200), le taux en % (10 à 90), et le nombre
de générations (20 à 200), dans cet ordre. Chaque valeur peut être remplacée
par alea. Sans argument, les trois valeurs sont tirées au hasard.
    ./ga_f2 100 alea 50
    ./ga_f1

f1 : 8 bits, A = -1, B = 1, qualité = -X².
f2 : 16 bits, A = 0,1, B = 5, qualité = -ln(X).
Chaque exécutable est compilé avec ses propres paramètres. La graine aléatoire
reste initialisée avec l'heure actuelle. Les résultats peuvent donc varier.
Le nombre d'individus sélectionnés est arrondi par division entière.

Pour supprimer les exécutables : make clean
