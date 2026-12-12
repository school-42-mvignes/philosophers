*This project has been created as part of the 42 curriculum by mvignes.*

# Philosophers

Simulation du dîner des philosophes en C (projet de l'école 42) : des philosophes assis autour d'une table mangent, dorment et pensent, avec une seule fourchette entre deux voisins. Personne ne doit mourir de faim, et le programme ne doit ni se bloquer ni laisser deux threads toucher la même donnée en même temps.
La partie obligatoire utilise des threads et des mutex, le bonus des processus et des sémaphores.

![Partie obligatoire](assets/philo.gif)

*Cinq philosophes qui mangent trois fois chacun, puis un cas où un philosophe doit mourir à 310 ms, puis un philosophe seul.*

## Sommaire

- [Description](#description)
- [Fonctionnalités](#fonctionnalités)
- [Instructions](#instructions)
- [Utilisation](#utilisation)
- [Démonstration du bonus](#démonstration-du-bonus)
- [Fonctionnement de la partie obligatoire](#fonctionnement-de-la-partie-obligatoire)
- [Fonctionnement du bonus](#fonctionnement-du-bonus)
- [Tests et mesures](#tests-et-mesures)
- [Défauts connus et leur cause](#défauts-connus-et-leur-cause)
- [Structure du projet](#structure-du-projet)
- [Ressources](#ressources)
- [Auteur](#auteur)

## Description

Plusieurs philosophes sont assis à une table ronde avec un grand bol de spaghetti au centre. Ils passent leur temps à manger, dormir et penser. Il n'y a qu'une fourchette entre chaque paire de philosophes, et il en faut deux pour manger. Un philosophe qui ne commence pas à manger dans le temps imparti meurt, et la simulation s'arrête.

Objectifs de la partie obligatoire :

- un thread par philosophe ;
- un mutex par fourchette, pour éviter les accès concurrents (data races) ;
- personne ne meurt de faim si les temps le permettent, et aucun interblocage (deadlock).

Objectifs du bonus :

- toutes les fourchettes sont au milieu de la table, et leur nombre est représenté par un sémaphore ;
- chaque philosophe est un processus, et le processus principal n'est pas un philosophe.

## Fonctionnalités

- Affichage horodaté de chaque action : `has taken a fork`, `is eating`, `is sleeping`, `is thinking`, `died`.
- La mort est annoncée dans la milliseconde où elle arrive (retard mesuré : 0 ms jusqu'à 131 philosophes), et plus rien n'est affiché après.
- Arrêt automatique quand chaque philosophe a mangé le nombre de fois demandé (cinquième argument, facultatif).
- Fonctionne avec un nombre pair ou impair de philosophes, et avec un seul.
- Testé jusqu'à 200 philosophes.
- Partie obligatoire : aucune alerte avec ThreadSanitizer ni avec Helgrind, aucune fuite mémoire avec valgrind.
- Arguments vérifiés : nombres uniquement, pas de valeur négative, pas de dépassement d'un `int`.

## Instructions

Le projet n'a besoin que de `make` et de gcc. Il n'utilise aucune bibliothèque externe, pas même ma libft (le sujet l'interdit).

```sh
git clone https://github.com/school-42-mvignes/philosophers.git
cd philosophers

cd philo && make              # partie obligatoire -> ./philo
cd ../philo_bonus && make     # bonus -> ./philo_bonus
```

| Commande | Effet |
|---|---|
| `make` | compile en parallèle sur tous les cœurs, avec une barre de progression |
| `make clean` | supprime le dossier `.objects` |
| `make fclean` | supprime aussi l'exécutable |
| `make re` | recompile tout |

## Utilisation

```sh
./philo nombre_de_philosophes temps_pour_mourir temps_pour_manger temps_pour_dormir [nombre_de_repas]
```

| Argument | Rôle |
|---|---|
| `nombre_de_philosophes` | nombre de philosophes, et donc de fourchettes |
| `temps_pour_mourir` | en ms : un philosophe meurt s'il n'a pas commencé à manger depuis ce temps |
| `temps_pour_manger` | en ms : durée d'un repas, pendant laquelle il garde ses deux fourchettes |
| `temps_pour_dormir` | en ms : durée du sommeil après chaque repas |
| `nombre_de_repas` | facultatif : la simulation s'arrête quand tout le monde a mangé ce nombre de fois |

Exemples :

```sh
./philo 5 800 200 200        # personne ne meurt, à arrêter avec Ctrl-C
./philo 5 800 200 200 7      # s'arrête seul quand chacun a mangé 7 fois
./philo 4 310 200 100        # un philosophe meurt à 310 ms
./philo 1 800 200 200        # une seule fourchette : il meurt à 800 ms
```

```
$ ./philo 1 800 200 200
0 1 has taken a fork
800 1 died
```

Le bonus prend les mêmes arguments : `./philo_bonus 5 800 200 200 7`.

## Démonstration du bonus

![Bonus](assets/philo_bonus.gif)

*La même chose avec des processus et des sémaphores : cinq philosophes qui mangent trois fois, puis une mort à 310 ms.*

## Fonctionnement de la partie obligatoire

**Les fourchettes.** Un tableau de mutex, un par fourchette. Le philosophe `i` a pour fourchette gauche la numéro `i` et pour droite la numéro `i + 1`, la dernière rebouclant sur la première.

**Pas d'interblocage.** Si tout le monde prenait d'abord sa fourchette gauche, chacun pourrait en tenir une et attendre l'autre indéfiniment. Les philosophes pairs prennent donc la gauche en premier, les impairs la droite (`take_forks`) : deux voisins se disputent toujours la même fourchette en premier, et le perdant attend sans rien tenir.

**Un départ groupé.** Le `main` verrouille un mutex de départ, crée tous les threads, note l'heure de début, puis le déverrouille. Chaque thread commence par prendre et relâcher ce mutex : tout le monde démarre en même temps, avec la même heure de référence. Dans ma première version, les philosophes partaient un par un dès leur création, donc avec un peu de décalage entre eux. Maintenant ils sont toujours créés un par un, mais ils attendent sur la ligne de départ et partent tous ensemble.

**Un décalage au départ.** Les philosophes pairs attendent la moitié d'un temps de repas avant de commencer, ce qui laisse les impairs se servir d'abord. Avec un nombre impair de philosophes, le dernier attend deux temps de repas, et tout le monde pense pendant `2 × temps_pour_manger − temps_pour_dormir` après avoir dormi : sans ça, un philosophe peut se faire doubler à chaque tour par ses deux voisins.

**La surveillance.** La mort n'est pas détectée par les philosophes mais par des threads moniteurs qui comparent en boucle l'heure du dernier repas de chacun au temps pour mourir. Les philosophes sont répartis par tranches de 66 entre un, deux ou trois moniteurs. J'ai fait ce découpage parce qu'avec un seul moniteur, la simulation n'arrivait pas à s'arrêter pile au moment où un philosophe mourait. Le problème ne venait peut-être pas de là, mais c'est ce qui m'a aidé à le régler. Un moniteur de plus vérifie le nombre de repas quand le cinquième argument est donné.

**Les données partagées.** L'heure du dernier repas et le nombre de repas de chaque philosophe sont protégés par son propre mutex (`meal_mutex`). Le drapeau d'arrêt et l'affichage passent par `status_mutex` : c'est sous ce verrou que `died` est affiché et que le drapeau passe à vrai, donc aucun message ne peut sortir après.

**Un sommeil précis** (`ft_usleep`). `usleep` garantit de dormir au moins le temps demandé, mais souvent plus. Je dors par pas de 1 ms tant qu'il reste plus de 20 ms, par pas de 0,1 ms ensuite, et je termine la dernière milliseconde en boucle active. La fonction vérifie aussi le drapeau d'arrêt, pour qu'un philosophe endormi se réveille dès que la simulation est finie.

## Fonctionnement du bonus

- **Un processus par philosophe**, créé avec `fork`. Le processus principal ne fait qu'attendre la fin.
- **Les fourchettes** sont un sémaphore nommé qui vaut le nombre de philosophes : manger, c'est faire deux `sem_wait`, puis deux `sem_post`.
- **La surveillance** : chaque processus lance un thread moniteur qui surveille son propre philosophe. S'il meurt, il affiche `died`, garde le sémaphore d'affichage pour que plus personne n'écrive, et libère le sémaphore `dead_sem`.
- **La fin** : le processus principal attend sur `dead_sem`, puis tue tous les processus avec `SIGKILL` et les récupère avec `waitpid`. Pour le nombre de repas, chaque philosophe libère `meal_done_sem` quand il a fini, et un thread du processus principal compte ces signaux avant de déclencher la même fin.
- **Le nettoyage** : tous les sémaphores sont fermés et supprimés (`sem_unlink`) en sortie. Après une exécution, il ne reste ni processus ni sémaphore.

## Tests et mesures

Chaque exécution a été vérifiée automatiquement : lignes bien formées, horodatages croissants, aucune ligne après `died`, retard de l'annonce de la mort, nombre de repas de chacun, et pour la partie obligatoire jamais deux voisins qui mangent en même temps. Mesures faites sous Linux dans un conteneur à 10 cœurs.

Partie obligatoire :

| Commande | Résultat attendu | Résultat |
|---|---|---|
| `./philo 1 800 200 200` | mort à 800 ms | mort à 800 ms |
| `./philo 4 310 200 100` | une mort | mort à 311 ms, retard 0 ms |
| `./philo 5 800 200 200 7` | arrêt, 7 repas chacun | arrêt, 7 repas chacun |
| `./philo 5 610 200 200 7` | arrêt, 7 repas chacun | arrêt, 7 repas chacun |
| `./philo 5 800 200 200` | personne ne meurt | aucune mort en 12 s, 16 repas chacun |
| `./philo 5 610 200 200` | personne ne meurt | aucune mort en 12 s |
| `./philo 4 410 200 200` | personne ne meurt | aucune mort en 12 s, 30 repas chacun |
| `./philo 3 599 200 200` | une mort (il faudrait 600 ms) | mort à 599 ms, retard 0 ms |
| `./philo 31 599 200 200` | une mort | mort à 599 ms, retard 0 ms |
| `./philo 131 596 200 200` | une mort | mort à 596 ms, retard 0 ms |
| `./philo 199 800 200 200` | personne ne meurt | aucune mort en 12 s |
| `./philo 200 600 200 200` | personne ne meurt | aucune mort en 12 s |
| `./philo 200 410 200 200` | personne ne meurt | une mort à 11 s (voir plus bas) |

Bonus, dans un terminal :

| Commande | Résultat |
|---|---|
| `./philo_bonus 1 800 200 200` | mort à 800 ms |
| `./philo_bonus 4 310 200 100` | mort à 310 ms, retard 0 ms |
| `./philo_bonus 5 800 200 200 7` | arrêt, 7 repas chacun |
| `./philo_bonus 5 800 200 200` | aucune mort en 10 s |
| `./philo_bonus 4 410 200 200` | aucune mort en 10 s |
| `./philo_bonus 3 599 200 200` | mort à 599 ms, retard 0 ms |
| `./philo_bonus 200 800 200 200` | aucune mort en 10 s |
| `./philo_bonus 199 800 200 200 3` | arrêt, 3 repas chacun |

Outils passés sur la partie obligatoire : ThreadSanitizer (`-fsanitize=thread`) sur 5, 4 et 150 philosophes, 0 alerte ; Helgrind, 0 erreur ; valgrind, 0 octet perdu.

Les commandes de test que j'utilisais pendant le projet :

```sh
./philo 5 800 200 200 10
./philo 5 610 200 200 10
./philo 199 800 200 200 10
./philo 200 600 200 200 10 > out && cat out | grep "is eating" | wc -l
./philo 5 610 200 200 7 > out && cat out | grep "is eating" | wc -l
./philo 1 800 200 100 10
./philo 4 310 200 100 10
./philo 31 599 200 200 10
./philo 131 596 200 200 10
./philo 3 599 200 200 10
```

## Défauts connus et leur cause

### 200 philosophes avec 10 ms de marge

`./philo 200 410 200 200` tient 11 secondes puis un philosophe meurt, alors qu'en théorie personne ne devrait mourir. Avec 200 threads qui se réveillent tous en même temps, quelques millisecondes de retard s'accumulent à chaque tour (le plus long intervalle mesuré entre deux repas était de 416 ms pour 410 autorisés). Avec 600 ms au lieu de 410, il n'y a aucun problème.

### Les moniteurs tournent sans pause

Les threads moniteurs de la partie obligatoire bouclent sans jamais dormir : ils occupent le processeur en permanence (mesuré : 3,2 s de temps processeur pour une simulation de 1,6 s avec 5 philosophes). C'est ce qui donne une détection de la mort à la milliseconde, mais c'est aussi du temps de processeur pris aux philosophes quand il y en a beaucoup. Une pause de quelques centaines de microsecondes par tour suffirait largement pour rester sous les 10 ms demandés par le sujet.

### Bonus : sortie redirigée dans un fichier

Dans un terminal, tout s'affiche dans l'ordre. Mais avec `./philo_bonus 5 800 200 200 3 > out`, les lignes arrivent dans le désordre, et quand un philosophe meurt une partie des lignes manque (6 lignes au lieu de 17 pour `4 310 200 100`).

Cause : chaque processus a son propre tampon `printf`. Vers un terminal il est vidé à chaque ligne ; vers un fichier il n'est vidé que quand il est plein ou quand le processus se termine normalement. Or les philosophes sont arrêtés par `SIGKILL`, qui ne leur laisse pas le temps de vider leur tampon.

Ce que je changerais : écrire chaque ligne avec `write`, ou vider le tampon après chaque `printf`.

### Bonus : le sémaphore du dernier repas

Dans le moniteur du bonus (`monitor_routine`), il y a un `sem_post(philo->meal_sem)` en trop à chaque tour de boucle, et l'heure du dernier repas est lue juste avant sans prendre le sémaphore. Le compteur du sémaphore augmente donc sans arrêt, et il ne protège plus vraiment la donnée. Je n'ai observé aucun mauvais résultat à cause de ça dans mes tests, mais c'est un accès concurrent non protégé.

### Arguments limites

| Commande | Ce que fait le programme | Ce qu'il faudrait |
|---|---|---|
| `./philo 0 800 200 200` | reste bloqué sans rien afficher | message d'erreur |
| `./philo_bonus 5 800 200 200 0` | reste bloqué sans rien afficher | s'arrêter tout de suite, comme `./philo` |
| `./philo 5 "" 200 200` | accepté, la chaîne vide vaut 0 | message d'erreur |
| `./philo 5 8-0 200 200` | accepté, lu comme 8 | message d'erreur |

Le contrôle des arguments vérifie que chaque caractère est autorisé (chiffre, signe, espace), mais pas que l'ensemble forme un nombre, ni que le nombre de philosophes est au moins 1.

### Autres points

- **Code de retour.** `close_all` se termine par `exit(EXIT_SUCCESS)` : la partie obligatoire renvoie 0 même si la création d'un thread a échoué.
- **Restes dans le code.** Deux mutex (`status_dead_mutex`, `set_time_mutex`) sont créés et détruits sans jamais être utilisés, tout comme les champs `status` et `start_time` de chaque philosophe.
- **Messages d'erreur.** Une valeur trop grande affiche deux lignes, dont une à moitié en français (`overflow ou format invalide`).

## Structure du projet

```
philosophers/
├── philo/                   partie obligatoire (threads et mutex)
│   ├── Makefile
│   ├── includes/philo.h
│   └── srcs/
│       ├── main.c             lancement des threads et des moniteurs
│       ├── init.c             arguments, fourchettes, mutex, philosophes
│       ├── action.c           affichage, prise des fourchettes, routine
│       ├── monitor_and_time.c moniteurs de mort et de repas, horloge
│       ├── finish.c           attente des threads et libération
│       └── utils.c            conversion des arguments, ft_usleep
├── philo_bonus/             bonus (processus et sémaphores)
│   ├── Makefile
│   ├── includes/philo_bonus.h
│   └── srcs/
│       ├── main_and_monitor.c main, moniteur de chaque processus, horloge
│       ├── processus.c        création des processus, attente de la fin
│       ├── action.c           affichage et routine
│       ├── init.c             arguments et sémaphores
│       ├── finish.c           fermeture des sémaphores
│       └── utils.c            conversion des arguments, ft_usleep
└── assets/                  GIF de ce README
```

Les fichiers `.objects/` et `.last_colors` créés par les Makefile sont ignorés par git.

## Ressources

- [Dîner des philosophes (Wikipédia)](https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes)
- [Dîner des philosophes (PDF)](https://www.assomasi.org/SE/Cours/D%C3%AEner-des-philosophes_Wikip%C3%A9dia.pdf)
- [Threads et mutex, documentation POSIX](https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html)
- [Sémaphore (Wikipédia)](https://fr.wikipedia.org/wiki/S%C3%A9maphore_(informatique))
- Sémaphores en C : [coordination des threads](https://sites.uclouvain.be/SyllabusC/notes/Theorie/Threads/coordination.html) et [sem_overview](https://sites.uclouvain.be/SystInfo/manpages/man7/sem_overview.7.html)
- [Interblocage (Wikipédia)](https://fr.wikipedia.org/wiki/Interblocage)
- [Moniteur (Wikipédia)](https://fr.wikipedia.org/wiki/Moniteur_(programmation))

Usage de l'IA : pour la version de ce README rendue à 42, l'intelligence artificielle (Gemini) a été utilisée pour la compréhension du sujet, la vérification de la conformité du README aux exigences de 42, la structure du plan et la traduction en anglais.

## Auteur

Matthieu Vignes (`mvignes`), étudiant à l'École 42 Paris.
