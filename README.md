*This project has been created as part of the 42 curriculum by mvignes.*

# Philosopher

## objective
Philosopher is a process optimization project of a program visualized through the Dining Philosophers problem.

## Description
The Philosopher project is an introduction to the basics of concurrent programming and thread management. It involves solving the classic "Dining Philosophers" problem:

Several philosophers are sitting at a round table with a large bowl of spaghetti in the center. They spend their time eating, sleeping, and thinking. However, there is only one fork between each pair of philosophers. To eat, a philosopher must possess two forks (the left and the right one).

## Mandatory Part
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
---
---

## Bonus Part

Technical objectives:

    All the forks are put in the middle of the table.

    They have no states in memory but the number of available forks is represented by a semaphore.

    Each philosopher should be a process and the main process should not be a philosopher.

## Project Structure (Bonus)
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
│   ├── processus.c
│   ├── main_and_monitor.c
│   └── utils.c
├── .objects/            # .o files
│   ├── action.o
│   ├── finish.o
│   ├── init.o
│   ├── processus.o
│   ├── main_and_monitor.o
│   └── utils.o
├── .last_colors          # Stores the last color used for compilation
└── .gitignore            # Used to avoid pushing these files to git
```

---

## Instructions

### Compilation
```bash
# For Mandatory
cd philo && make
# For Bonus
cd philo_bonus && make
```

### Execution
```bash
./philo 6 800 200 200
```

### Manual Testing
```bash
./philo 5 800 200 200 10
```
```bash
./philo 5 610 200 200 10
```
```bash
./philo 199 800 200 200 10
```
```bash
./philo 200 600 200 200 10 > out && cat out | grep "is eating" | wc -l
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

## Resources

##### Dîner des philosophes(Wikipédia) : https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes
##### Dîner des philosophes : https://www.assomasi.org/SE/Cours/D%C3%AEner-des-philosophes_Wikip%C3%A9dia.pdf
##### Threads et Mutex (Documentation POSIX) : https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html
##### Semaphore : https://fr.wikipedia.org/wiki/S%C3%A9maphore_(informatique)
##### Semaphore en C : https://sites.uclouvain.be/SyllabusC/notes/Theorie/Threads/coordination.html et https://sites.uclouvain.be/SystInfo/manpages/man7/sem_overview.7.html
##### Interblocage : https://fr.wikipedia.org/wiki/Interblocage
##### Moniteur : https://fr.wikipedia.org/wiki/Moniteur_(programmation)
#### Artificial intelligence (Gemini) was used for the following tasks : Understanding of the subject and help with the translation into English of the README.

    Checking the README compliance with 42 project requirements.

    Assistance in structuring the documentation plan.

    Technical translation of the content.