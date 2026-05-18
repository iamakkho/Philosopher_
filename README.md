*This project has been created as part of the 42 curriculum by mtodzzi.*

# Philosophers

## Description

This project is a simulation of the classic **Dining Philosophers** problem, originally formulated by E.W. Dijkstra. It is an exercise in concurrent programming designed to teach synchronization, deadlock prevention, and thread/process management in C.

N philosophers sit around a round table with a bowl of spaghetti. Each philosopher alternates between **eating**, **thinking**, and **sleeping**. To eat, a philosopher needs two forks (one on each side). The simulation ends when a philosopher dies of starvation, or when all philosophers have eaten a specified number of times.

**Goal:** Keep all philosophers alive while correctly handling shared resources.

- **Mandatory part (`philo/`):** Uses POSIX threads (`pthread`) and mutexes.
- **Bonus part (`philo_bonus/`):** Uses processes (`fork`) and POSIX semaphores.

## Instructions

### Compilation

```bash
# Mandatory part
cd philo
make

# Bonus part
cd philo_bonus
make
```

### Execution

```bash
./philo <nb_philos> <time_to_die> <time_to_eat> <time_to_sleep> [nb_meals]
./philo_bonus <nb_philos> <time_to_die> <time_to_eat> <time_to_sleep> [nb_meals]
```

| Argument | Description |
|----------|-------------|
| `nb_philos` | Number of philosophers (= number of forks) |
| `time_to_die` | Time in ms before a philosopher dies without eating |
| `time_to_eat` | Time in ms a philosopher spends eating |
| `time_to_sleep` | Time in ms a philosopher spends sleeping |
| `nb_meals` | (Optional) Simulation stops when all have eaten this many times |

### Examples

```bash
# 5 philosophers, 800ms to die, 200ms to eat, 200ms to sleep
./philo 5 800 200 200

# 4 philosophers, must each eat 7 times
./philo 4 410 200 200 7

# Single philosopher (will die — only one fork)
./philo 1 800 200 200
```

### Output format

```
timestamp_in_ms philosopher_id action
```

Actions: `has taken a fork`, `is eating`, `is sleeping`, `is thinking`, `died`

## Resources

### Documentation & References

- [POSIX Threads Programming — Lawrence Livermore National Lab](https://hpc-tutorials.llnl.gov/posix/)
- [Dining Philosophers Problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [pthread_mutex documentation — man7.org](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
- [sem_overview — man7.org](https://man7.org/linux/man-pages/man7/sem_overview.7.html)
- [gettimeofday — man page](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)

### AI Usage

AI (Claude) was used in this project for the following tasks:
- Suggesting deadlock-avoidance strategies (even/odd philosopher fork-picking order)
- Reviewing mutex/semaphore usage patterns for correctness