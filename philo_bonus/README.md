
This project has been created as part of the 42 curriculum by mvignes.
# Philosopher
## objective

Philosopher is a process optimization project of a program visualized through the Dining Philosophers problem.

## Description

The Philosopher project is an introduction to the basics of concurrent programming and thread management. It involves solving the classic "Dining Philosophers" problem:

Several philosophers are sitting at a round table with a large bowl of spaghetti in the center. They spend their time eating, sleeping, and thinking. However, there is only one fork between each pair of philosophers. To eat, a philosopher must possess two forks (the left and the right one).

Technical objectives:

    Use threads to simulate each philosopher.

    Use mutexes to protect the state of the forks and avoid access conflicts (data races).

    Prevent philosophers from dying of hunger while avoiding mutual blockages (deadlocks).

## Project Structure
```bash
philo/
├── Makefile             # Master Makefile
├── README.md            # README.md
├── includes/
│   └── philo.h          # Main header
├── srcs/                # .c files
│   ├── action.c
│   ├── finish.c
│   ├── init.c
│   ├── main.c
│   ├── monitor_and_time.c
│   └── utils.c
├── .objects/            # .o files
│   ├── action.o
│   ├── finish.o
│   ├── init.o
│   ├── main.o
│   ├── monitor_and_time.o
│   └── utils.o
├── .last_colors          # Stores the last color used for compilation
└── .gitignore            # Used to avoid pushing these files to git
```

---

## Tests

### Manual Testing
```bash
./philo 5 800 200 200 10
```
```bash
./philo 5 610 200 200 10
```
```bash
./philo 199 610 200 200 10
```
```bash
./philo 200 410 200 200 10 > out && cat out | grep "is eating" | wc -l
```
```bash
./philo 5 610 200 200 7 > out && cat out | grep "is eating" | wc -l
```
```bash
./philo 1 800 200 100 10
```
```bash
./philo 4 310 200 100 10
```
```bash
./philo 31 599 200 200 10
```
```bash
./philo 131 596 200 200 10
```
```bash
./philo 3 599 200 200 10
```


---

## Instructions

### Compilation
```bash
make
```

### Execution
```bash
./philo 6 800 200 200
```

### Cleaning
```bash
make clean   # Supprime le .objects
make fclean  # Supprime le .objects et l'exécutable
make re      # Recompile tout
```

---

## Resources

##### Dîner des philosophes(Wikipédia) : https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes
##### Dîner des philosophes : https://www.assomasi.org/SE/Cours/D%C3%AEner-des-philosophes_Wikip%C3%A9dia.pdf
##### Threads et Mutex (Documentation POSIX) : https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html
##### Semaphore : https://fr.wikipedia.org/wiki/S%C3%A9maphore_(informatique)
##### Semaphore en C : https://sites.uclouvain.be/SyllabusC/notes/Theorie/Threads/coordination.html et https://sites.uclouvain.be/SystInfo/manpages/man7/sem_overview.7.html
##### Interblocage : https://fr.wikipedia.org/wiki/Interblocage
##### Moniteur : https://fr.wikipedia.org/wiki/Moniteur_(programmation)
### Artificial intelligence (Gemini) was used for the following tasks : Understanding of the subject and help with the translation into English of the README.

    Checking the README compliance with 42 project requirements.

    Assistance in structuring the documentation plan.

    Technical translation of the content.



---
- -
---
- -
---
- -

###### version française :
*Ce projet a été créé dans le cadre du programme 42 par mvignes.*
# Philosopher

## Objectif

**Philosopher** est un projet d'optimisation de precessus d'un programme visualiser par le Dîner des philosophes.

### Description
Le projet Philosopher est une introduction aux bases de la programmation concurrente et à la gestion des threads. Il s'agit de résoudre le problème classique du "Dîner des philosophes" :

Plusieurs philosophes sont assis à une table ronde avec un grand bol de spaghetti au centre. Ils passent leur temps à manger, dormir et penser. Cependant, il n'y a qu'une fourchette entre chaque philosophe. Pour manger, un philosophe doit posséder deux fourchettes (la gauche et la droite).


L'objectif technique :

    Utiliser les threads pour simuler chaque philosophe.

    Utiliser des mutex pour protéger l'état des fourchettes et éviter les conflits d'accès (data races).

    Empêcher les philosophes de mourir de faim tout en évitant les blocages mutuels (deadlocks).
---

## Structure du projet
```bash
philo/
├── Makefile             # Makefile maître
├── README.md            # README.md
├── includes/
│   └── philo.h          # Header principal
├── srcs/                # Fichier .c
│   ├── action.c
│   ├── finish.c
│   ├── init.c
│   ├── main.c
│   ├── monitor_and_time.c
│   └── utils.c
├── .objects/            # Fichier .o
│   ├── action.c
│   ├── finish.c
│   ├── init.c
│   ├── main.c
│   ├── monitor_and_time.c
│   └── utils.c
├── .last_colors          # Stock la derniere couleur utiliser pour la compilation
└── .gitignore            # Sert a eviter de push ces fichier sur le git
```

---

## Tests

### Test manuel
```bash
./philo 5 800 200 200 10
```
```bash
./philo 5 610 200 200 10
```
```bash
./philo 199 610 200 200 10
```
```bash
./philo 200 410 200 200 10 > out && cat out | grep "is eating" | wc -l
```
```bash
./philo 5 610 200 200 7 > out && cat out | grep "is eating" | wc -l
```
```bash
./philo 1 800 200 100 10
```
```bash
./philo 4 310 200 100 10
```
```bash
./philo 31 599 200 200 10
```
```bash
./philo 131 596 200 200 10
```
```bash
./philo 3 599 200 200 10
```

---

## Instructions

### Compilation
```bash
make
```

### Exécution
```bash
./philo 6 800 200 200
```

### Nettoyage
```bash
make clean   # Supprime le .objects
make fclean  # Supprime le .objects et l'exécutable
make re      # Recompile tout
```

---

## Resources

##### Dîner des philosophes(Wikipédia) : https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes
##### Dîner des philosophes : https://www.assomasi.org/SE/Cours/D%C3%AEner-des-philosophes_Wikip%C3%A9dia.pdf
##### Threads et Mutex (Documentation POSIX) : https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html
##### Semaphore : https://fr.wikipedia.org/wiki/S%C3%A9maphore_(informatique)
##### Semaphore en C : https://sites.uclouvain.be/SyllabusC/notes/Theorie/Threads/coordination.html et https://sites.uclouvain.be/SystInfo/manpages/man7/sem_overview.7.html
##### Interblocage : https://fr.wikipedia.org/wiki/Interblocage
##### Moniteur : https://fr.wikipedia.org/wiki/Moniteur_(programmation)
##### Helgrind (faux positif) : https://valgrind.org/docs/manual/hg-manual.html
### L'intelligence artificielle (Gemini) a été utilisée pour les tâches suivantes : Compréhension du sujet et aide à la traduction en anglais du README.

    Vérification de la conformité du README vis-à-vis des exigences du sujet 42.

    Assistance à la structuration du plan de documentation.

    Traduction technique du contenu (à venir pour la version finale).

valgrind --tool=drd --show-stack-usage=yes ./philo_bonus 5 800 200 200 10
valgrind --tool=helgrind ./philo_bonus 5 800 200 200 10
