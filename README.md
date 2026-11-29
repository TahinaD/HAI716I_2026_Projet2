# Projet 2 HAI716I 2026 - DOMBROWSKI Tahina
Dépot Github du projet 2 de l'UE HAI716I 2026

Langage : C++

## Compiler

Projet 2, partie 1 :

```
g++ main.cpp StratPlayer.cpp -o projet2
```
Projet 2, partie 2 :

```
g++ main2.cpp AgentPlayer.cpp -o projet3
```

## Lancer la simulation

### Partie 2.1

Sans l'affichage des tours :

```
./projet2 <choix du format>
```

Avec l'affichage des tours :

```
./projet2 <choix du format> print_turns
```

choix du format : ft - axelrod_base - axelrod - axelrod_bruit - axelrod_horizon_inconnu

#### Exemples :

FOUR-T contre tous sans affichage des résultats de tours :

```
./projet2 ft
```

FOUR-T contre tous avec affichage des résultats de tours :

```
./projet2 ft print_turns
```

Tournoi Axelrod sans FOUR-T et ALTERNATOR-C, sans affichage des résultats de tours :

```
./projet2 axelrod_base
```

Tournoi Axelrod sans FOUR-T et ALTERNATOR-C avec affichage des résultats de tours :

```
./projet2 axelrod_base print_turns
```

Tournoi Axelrod sans affichage des résultats de tours :

```
./projet2 axelrod
```

Tournoi Axelrod avec affichage des résultats de tours :

```
./projet2 axelrod print_turns
```

Tournoi Axelrod avec probabilité d'inversion de coup de 5%, sans affichage des résultats de tours :

```
./projet2 axelrod_bruit
```

Tournoi Axelrod avec probabilité d'inversion de coup de 5%, avec affichage des résultats de tours :

```
./projet2 axelrod_bruit print_turns
```

Tournoi Axelrod avec probabilité de continuer une partie de 95%, sans affichage des résultats de tours :

```
./projet2 axelrod_horizon_inconnu
```

Tournoi Axelrod avec probabilité de continuer une partie de 95%, avec affichage des résultats de tours :

```
./projet2 axelrod_horizon_inconnu print_turns
```

### Partie 2.2

```
./projet3 <choix du format> <graine>
```

choix du format : base_game - new_rules - tetus - memoire

#### Exemples :

Jeu du t-shirt sans les règles majorite trois dernieres couleurs et changement sur cinq, graine 42 :

```
./projet3 base_game 42
```

Jeu du t-shirt avec les règles majorite trois dernieres couleurs et changement sur cinq, graine 0 :

```
./projet3 new_rules 0
```

Jeu du t-shirt avec les règles majorite trois dernieres couleurs et changement sur cinq, deux derniers joueurs têtus, graine 2 :

```
./projet3 tetus 2
```

Jeu du t-shirt avec les règles majorite trois dernieres couleurs et changement sur cinq, réinitialisation mémoire tous les 7 tours, graine 42 :

```
./projet3 memoire 42
```