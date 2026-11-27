# Projet 2 HAI716I 2026 - Journal de bord - DOMBROWSKI Tahina

## Vendredi 27/11/2026 :
Implantation de la classe AgentPlayer avec les fonctions ajoutant les points correspondant au points gagnés face à une couleur, et le changement de t-shirt.
Problèmes de vérifications d'arguments (test argv[1] et argv[2] entiers valides) fixés.

Jeu du t-shirt, 10 joueurs, graine 1, 5 majorité simple et 5 plus grande récompense cummulée :
Pour la plupart de graine que j'ai testées, le jeu ne s'interrompt pas avec une unification des couleurs. Cela est dû au fait que les joueurs avec une stratégie plus grande récompense cummulée restent sur leur couleur si ils gagnent au premier tour avec la couleur opposée à la majorité, car il ne pertent pas de point s'il rencontrent la couleur opposée, et la couleur ayant eu le plus de point est donc la mauvaise et cemme qu'ils choisissent. Il faudra donc implanter une variante avec des points négatifs pour équilibrer.

![screenshot](Screenshots2/Sans_mallus.png)
