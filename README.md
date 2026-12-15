# overview
- several coders, one shared quantum compiler
- coders alternatively *compile*, *debug*, or *refactor*, one of these 3 behaviors
- they use USB dongles, same amount as coders
- activities:
    - compile: use 2 dongles. After it, return the dongles and turn to debug
    - debug
    - refactor
    - burns out if lack of compiling
- coder should regularly compile and never burn out
- no communication btw coders
- no state change btw coders
- avoid burnout

# Description
1. no global variables allowed, so need to define a structure to store the arguments. -> read, check, parse input arguments -> parse_arg.py
2. coder's action and state change -> three activities repeatively running, need a monitor to detect the state and check the time limit
3. shared resource assignment and schedule -> one activity requires limited shared resources, need to synchronize the usage and state, lock it then use it (record the time or action change) then release it. if it's in use, the thread should join in waiting list -> mutex and join and condition variables
4. pitals: race competition, mutex deadlock, schedulor strategy chose and implementation.

This project is an optimized version of philospher dining project, which add new features such as cooling down time of shared resources after release, shedulor strategies (FIFO, EDF)

a round table with resource contention system

the difference btw philospher dining problem and codexion:
1. scheduler and its related synchronization mechanism
2. monitor to check if the simulation should end

# Implementation
- under v2:
    use dongle itself to control and decide to be given to the request coder or not, but may have a HOLD AND WAIT situation
- under v1_with_manager
    isolate the strategy scheduler as a manager and give two dongles as a pair for requesting coder
Finally I chose the isolated schduling manager solution.

# Resources
1. for concept understanding: https://www.geeksforgeeks.org/operating-systems/difference-between-process-and-thread/
2. for programming implementation and design routine based on philospher dining project: https://www.youtube.com/watch?v=zOpzGHwJ3MU
3. for pthread library and functions: https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html also the tutorials and articles this video mentioned are recommended.
4. for program visualization of each coder: https://nafuka11.github.io/philosophers-visualizer/
5. for algorithm design: https://diningphilosophers.eu/
    and ofc the help from AI: chatgpt and claude

# Blocking cases handled
synchronization problem:
each coder need to take left and right dongles at the same time to compile.
if the neighbour is requesting as well, both of them will take the left one and wait for the right one, which is circular wait causing deadlock.
the coffman's conditions:
1. Mutual Exclusion
2. Hold and Wait
3. No Preemption
4. Circular Wait
the deadlock occurs if those four conditions are satisfied at the same time.

Solution for it:

- a central resource arbitration mechanism
    
    coder make request to scheduler for double-dongles, the resource manager check if left and right dongles are both available atomically, if yes, authourized double dongles to the coder.
    **The key is that a coder shouldn't hold one dongle and wait for another.**

# Thread synchronization mechanisms
The implementation uses a centralized synchronization strategy to ensure thread safety.
- pthread_mutex_t protects shared data and prevents race conditions.
- pthread_cond_t provides efficient communication between waiting coders and the Resource Manager.
- The custom Resource Manager coordinates FIFO/EDF scheduling and atomic acquisition of both dongles.
- Individual coder mutexes ensure safe communication between coder threads and the monitor.
- The logging mutex protects console output and the global simulation stop state.
An important distinction is that the current implementation uses mutex-protected shared state and condition-variable notifications, rather than a separate custom event abstraction.

Together, these mechanisms prevent double resource allocation, partial resource acquisition, concurrent heap modification, inconsistent monitor reads, and interleaved logging.