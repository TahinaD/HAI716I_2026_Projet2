# Projet 2 HAI716I 2026 - Journal de bord - DOMBROWSKI Tahina

## Vendredi 27/11/2026 :
Implantation de la classe AgentPlayer avec les fonctions ajoutant les points correspondant au points gagnés face à une couleur, et le changement de t-shirt.
Problèmes de vérifications d'arguments (test argv[1] et argv[2] entiers valides) fixés.

Jeu du t-shirt, 10 joueurs, 30 tours max, graine 0, 0-4 majorité simple et 5-9 plus grande récompense cummulée :
Pour la plupart deq graineq que j'ai testées, le jeu ne s'interrompt pas avec une unification des couleurs. Cela est dû au fait que les joueurs suivant la règle plus grande récompense cummulée restent sur leur couleur s'ils gagnent au premier tour avec la couleur opposée à la majorité, car il ne perdent pas de point lorsqu'ils rencontrent la couleur opposée, et la couleur qu'ils choisissent, celle ayant le plus rapporté, est donc la mauvaise. Il faudra donc implanter une variante avec des points négatifs pour équilibrer.

Graine 0, 10 joueurs : majorité tend vers bleu, joueurs 5, 6 et 8 restent sur le rouge. 
![screenshot](Screenshots2/Sans_mallus_0_10.png)

Graine 2, 10 joueurs : majorité tend vers bleu, joueurs 5 et 7 restent sur le rouge.
![screenshot](Screenshots2/Sans_mallus_2_10.png)

Graine 42, 10 joueurs : majorité tend vers le rouge, joueurs 6 et 7 restent sur le bleu.
![screenshot](Screenshots2/Sans_mallus_42_10.png)

Une fois la majorité connue, les joueurs avec la règle majorité simple changent de couleur, et ceux avec la règle plus grosse récompense cummulée qui ont la couleur opposée à la majorité ne peuvent que gagner sur leur propre couleur ou perdre sur la majorité, ce qui ne les encouragent pas à changer.

## Samedi 28/11/2026 :

Chaque joueur possède un historique des dernières couleurs rencontrées, un compteur de gain pour chaque couleur, et un indicateur de majorité du tour précédent. On considère que les joueurs ont chacun une unique règle de mise à jour, qui peut être différente d'un autre.

10 joueurs, ajout de mallus : si un joueur rencontre la couleur opposée, il perd un point sur la couleur qu'il porte et peut passer en négatif. Cela permet de convaincre les joueurs plus grande récompense d'équilibrer leurs gains en mémoire.

Graine 0, 10 joueurs : fin bleu, 3 tours.
![screenshot](Screenshots2/Mallus_0_10.png)

Graine 2, 10 joueurs : fin bleu, 5 tours.
![screenshot](Screenshots2/Mallus_2_10.png)

Graine 42, 10 joueurs : fin rouge, 3 tours.
![screenshot](Screenshots2/Mallus_42_10.png)

Dans les trois cas, on atteint bien un consensus de couleur. Le jeu requiert en général trois tours minimum : un pour que les joueurs déduisent la couleur de leur t-shirt (joueurs plus grande récompense changent de t-shirt lorsqu'ils perdent au premier tour), un après l'annonce de la majorité (qui peut changer entre le tour un et deux, d'où la longeur de la partie pour la graine 2) qui fait que les joueurs simple majorité en couleur minoritaire changent de t-shirt, et un pour les joueurs plus grande récompense qui sont toujours en couleur minoritaire, et ont donc plus de chance de perdre.

Nouvelles règles :
- Majorité trois dernières couleurs : le joueur mémorise les couleurs rencontrées, en ajoutant la plus récente en haut de la pile. À partir de trois rencontres, il choisit celle qu'il a vu le plus parmi les trois dernières.
- Changement sur cinq : le joueur ne change pas de couleur tant que ses cinq dernières rencontres n'ont pas toutes la même couleur. Dès que c'est le cas, il change de t-shirt pour celle observée dernièrement.

Changement de l'attribution des règles :
- argument base_game : les joueurs d'ID pair suivent la simple majorité, et les joueurs d'ID impair suivent la récompense cumulée.
- argument new_rules : les joueurs 0 mod 4 suivent simple majorité, les joueurs 1 mod 4 suivent la plus grande récompense, les joueurs 2 mod 4 suivent la majorité des trois récents, et les joueurs 3 mod 4 suivent le changement 5 récents.
Le jeu est fixé à 16 joueurs.

Jeu de base : 

Graine 0, 16 joueurs : fin bleu, 5 tours.
![screenshot](Screenshots2/T-shirt_base_0_16.png)

Graine 2, 16 joueurs : fin bleu, 7 tours.
![screenshot](Screenshots2/T-shirt_base_2_16.png)

Graine 42, 16 joueurs : fin rouge, 5 tours.
![screenshot](Screenshots2/T-shirt_base_42_16.png)

Pas de changement particulier par rapport à la version précédente, hormis l'élargement du jeu attendu du à l'élargement de la population.


Jeu avec les deux nouvelles règles : 

Graine 0, 16 joueurs : fin bleu, 4 tours.
![screenshot](Screenshots2/New_rules_0_16_3mod4blue.png)

Graine 2, 16 joueurs : fin rouge, 6 tours.
![screenshot](Screenshots2/New_Rules_2_16_3mod4red.png)

Graine 42, 16 joueurs : fin rouge, 27 tours.
![screenshot](Screenshots2/New_Rules_42_16_27turns_5change.png)

Ce n'est pas visible ici, mais la graine 0 et 2 ont toutes deux leurs joueurs suivant la règle du changement sur cinq qui ont initiallement le même t-shirt. Cependant, pour la graine 42, le premier d'entre eux (3) avait un t-shirt initiallement rouge alors que les trois autres avaient un t-shirt bleu. Cependant, la majorité au premier tour étant rouge, bien que le jeu s'élargit par les circomstances spécifiques pour le changement de t-shirt des joueurs changement sur cinq, ce jeu se termine bien avant la limite, sur la couleur majoritaire.

Modifications choisies : Têtus et Mémoire. Les joueurs têtus pourraient potentiellement influencer les autres s'ils font partie de la majorité, ou totalement bloquer le déroulement vers une impasse s'il y en a au moins deux de couleurs différentes. La modification mémoire impacte directement les décisions des joueurs se basant sur la mémoire moyenne à longue, ce qui constitue la majorité des règles suivies.

Prédiction têtus 2 joueurs : tout dépend des t-shirts affectés aux joueurs suivant cette règle, comme dit précédemment. Si les deux portent des couleurs différentes, il n'y a pas de consensus de couleur, ou s'ils font partie de la minorité après le premier tour. Sinon, ils poussent la majorité.

Prédiction mémoire réinitialisée tous les 7 tours : Les joueurs suivant la règle du changement sur cinq risquent encore plus de ne pas pouvoir changer de t-shirt, sauf vers la fin, et les joueurs majorite trois dernieres couleurs devront attendre trois tour après la réinitialisation avant de refaire le compte.

## Dimanche 29/11/2026 :

Résultats deux joueurs têtus :

Graine 0, 16 joueurs : fin bleu, 4 tours.
![screenshot](Screenshots2/Tetus_0_16.png)

Graine 2, 16 joueurs : majorité tend vers rouge.
![screenshot](Screenshots2/Tetus_2_16.png)

Graine 42, 16 joueurs : majorité tend vers rouge.
![screenshot](Screenshots2/Tetus_42_16.png)

Les joueurs têtus 14 et 15 ont la même couleur pour la graine 0, et font partie de la majorité, donc le jeu peut se terminer. Pour la graine 2 et 42, ils ont des couleurs opposées, le jeu ne peut pas se terminer. Ils agissent donc plus comme des totems, permettant aux autres joueurs de mettre à jour leur mémoire mais sans plus.

Résultats mémoire réinitialisée : pas de changement pour la graine 0 et 2 puisque le jeu se finit en moins de 7 tours pour ces graines.

Graine 42, 16 joueurs : fin rouge, 26 tours.
![screenshot](Screenshots2/Memoire_42_16.png)

Pour la graine 42, on obtient la même fin et un tour de moins. Bien que les gains et l'historique soient réinitialisés, au bout de 7 tours, la majorité est déjà plus ou moins établie dans la population : les joueurs simple majorité ne changent plus de t-shirt après le deuxième tour, les joueurs plus grande récompense cummulée ont une chance sur deux de changer de t-shirt après la réinitialisation, les joueurs majorité trois dernières couleurs ont juste quelques tours de moins, et les joueurs changement sur cinq changent de t-shirt moins souvent. Cette modification affecte plus la deuxième règle, car le tour suivant la réinitialisation leur donne un plus grande probabilité de changer de t-shirt.