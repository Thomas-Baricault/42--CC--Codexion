*This project has been created as part of the 42 curriculum by tbaricau*

# Codexion

## Description

The goal of this project is to create a simulation in which we have coders in a circular inclusive co-working hub. There are USB dongles on the table, one between each pair of coders, therefore there are as many USB keys as there are programmers.

The coders alternatively compile, debug and refactor. When they compile, they hold two USB dongles, the one on their left and the one on their right. If a coder doesn't compile regularly he burns out.

The simulation stops when one or more programmers burns out, or if all programmers have performed the required number of compilations.

The goal of this project is therefore to master concurrency and multithreading by creating a program that simulates this problem and does everything possible to prevent programmers from burn out or experiencing deadlocks.

## Instructions

To run all following commands go to ``coders`` folder with
```Shell
cd coders
```

Build the project
```Shell
make all
```

Clean build files
```Shell
make clean
```

Clean build files and the executable
```Shell
make fclean
```

Clean and rebuild the project
```Shell
make re
```

Execute the program
```Shell
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>

# Where
# <number_of_coders>            is the number of coders in the simulation
# <time_to_burnout>             is the time (in ms) within a coder burns out if he doesn't start compiling since the beginning of his last compile or the beggining of the simulation
# <time_to_compile>             is the time (in ms) it takes for a coder to compile
# <time_to_debug>               is the time (in ms) it takes for a coder to debug
# <time_to_refactor>            is the time (in ms) it takes for a coder to refactor
# <number_of_compiles_required> is the number of compilations all coders must have reached to stop the simulation
# <dongle_cooldown>             is the cooldown (in ms) until a dongle is unavailable after being released
# <scheduler>                   is the policy used by dongles to determine which coder gets them (it can be 'fifo' or 'edf')
```

## Resources

Coffman's conditions and deadlocks:
<https://en.wikipedia.org/wiki/Deadlock_(computer_science)>

``pthread.h`` documentation:
<https://pubs.opengroup.org/onlinepubs/009604599/basedefs/pthread.h.html>

``sys/time.h`` documentation:
<https://man7.org/linux/man-pages/man2/gettimeofday.2.html>

AI was used in its minimal form, just to get some code examples using pthread_mutex_t and pthread_cond_t.

## Blocking cases handled

To ensure the program functions correctly, the code must resolve all potential concurrency issues. If we don't pay attention, the simulation is sensible to deadlocks because it fit all the Coffman's conditions:
- Some resources can only be used by one thread at time (the dongles)
- A thread can hold a resource while waiting an another (a coder holds the first dongle while waiting for the second)
- Resources cannot be forcibly taken from a thread
- A loop can form (for example all coders take the left dongle and wait for the right one)

To avoid this, the solution is for coders with an even ID to first take the left dongle, then the right one, while coders with an odd ID take the right dongle first, then the left one.

To prevent logs from being mixed up, I use a mutex to lock the logging function if another thread is using it.

Burnout detection and simulation termination are handled in a separate thread. This method allows for the detection of coder burnout while waiting for a dongle, or while debugging or refactoring.

## Thread synchronization mechanisms

In this project, I had to use the threading primitives ``pthread_mutex_t`` and ``pthread_cond_t``.

A ``pthread_mutex_t`` is a variable that create a lock to prevent multiple thread to access and modify data at the same time.
For example if we have a variable that we know she can be modified by multiple threads, in those threads, before any reading or any modification of the value we will use a ``pthread_mutex_t`` named ``lock`` for example, and we do ``pthread_mutex_lock(&lock)`` before using the variable and then ``pthread_mutex_unlock(&lock)``.
So, whenever a thread tried to lock the mutex, if an another thread has already locked it he will have to wait until this thread unlock the mutex.
You can also use it for other tasks for example log messages to avoid multiple messages to mix up by locking a mutex before to print.

A ``pthread_cond_t`` is a variable used to setup a conditional wait on a thread. It is used with a mutex and allow you to stop the execution of a thread until a specific condition isn't verified. So we can use it for example to synchronise all threads at the beginning of the simulation, or to give required resources to a choised.
