procedure:
1. parsing and checking the arguments
2. analyze the character and duty

character  |  duty
coder         a cycle of actions: ask 2 dongles, compile, release, debug, rafactor 
              has a strict time limit: burnout if not compile on time -- starvation
dongles       the shared source for coders, same amount as coders
monitor       check the state of all coders
scheduler     control how dongles are assigned
cooldown      the repair time of dongle after using
burnout       the limit time of coder getting into burnout state

3. study the core concepts
- threads
  what's it? difference with process? what is posix threads?
  - def: 
    
    Process is the Independent program with its own memory.

    Thread is small unit of a process sharing same memory.

threads are not running at the same time inside CPU. They switch very fast, i.e. concurrency, and share the same memory space. Because of that, there's a requirement about synchronization to avoid conflicts.

- concurrency
  what's it? difference or relations with synchronization, parallelism? how to make it? any possible problems to implement it?
  - concurrency: single person doing many tasks piece by piece and switch task rapidly -> multithread -> race condition
    - synchronization: keep concurrency don't corrupt data, protect the shared resources -> mutex
  - parallelism: several persons doing many tasks at the same time -> distributed system

- thread operations
create a thread in c:
the prototype is 
```c
int pthread_create(pthread_t *restrict thread,
                    const pthread_attr_t *restrict attr,
                    void *(*start_routine)(void *),
                    void *restrict arg);
/*
    thread: a pointer towards a pthread_t type variable, to store the ID of the thread we will be creating.
    attr: an argument that allows us to change the default attributes of the new thread. This is beyond the scope of this article, and in general, passing NULL here suffices.
    start_routine: the function where the thread will start its execution. This function will have as its prototype: void *function_name(void *arg);. When the thread reaches the end of this function, it will be done with its tasks.
    arg: a pointer towards an argument to pass to the thread’s start_routine function. If we’d like to pass several parameters to this function, we will need to give it a pointer to a data structure.

When the pthread_create function ends, the thread variable we gave it should contain the newly created thread’s ID. The function itself returns 0 if the creation was successful, or en error code if not.
*/
```

- Thread Synchronization:

The threads library provides three synchronization mechanisms:

    mutexes - Mutual exclusion lock: Block access to variables by other threads. This enforces exclusive access by a thread to a variable or set of variables.
    joins - Make a thread wait till others are complete (terminated).
    condition variables - data type pthread_cond_t


- mutex (mutual exclusion)
used in multi-thread programming to protect shared resources, in case that 2 threads read/write the same shared resource.
only two states: locked / unlocked
for a thread to visit protected share resource, it must try to lock it, if the resource is already locked by other thread, then it needs to wait till the lock is released. A thread needs to unlock the resource after using. In linux, thread mutex is implemented by **POSIX threads** (pthread).

操作函数详解

在 Linux 中，与 mutex 互斥锁相关的操作函数主要定义在 <pthread.h> 头文件中，下面我们来详细介绍一些常用的函数。

    初始化函数 pthread_mutex_init 的函数原型为 int pthread_mutex_init(pthread_mutex_t *restrict mutex, const pthread_mutexattr_t *restrict attr);，功能是初始化一个互斥锁，参数 mutex 是指向要初始化的互斥锁的指针，attr 是指向互斥锁属性的指针，如果为 NULL，则使用默认属性，成功返回 0，失败返回错误码。
    锁定函数 pthread_mutex_lock 的函数原型为 int pthread_mutex_lock(pthread_mutex_t *mutex);，功能是获取互斥锁，如果互斥锁已被其他线程锁定，则调用线程将被阻塞，直到互斥锁被解锁，参数 mutex 是指向已初始化的互斥锁的指针，成功返回 0，失败返回错误码。
    解锁函数 pthread_mutex_unlock 的函数原型为 int pthread_mutex_unlock(pthread_mutex_t *mutex);，功能是释放互斥锁，唤醒等待队列中的一个线程，参数 mutex 是指向已初始化且当前被调用线程锁定的互斥锁的指针，成功返回 0，失败返回错误码。
    尝试锁定函数 pthread_mutex_trylock 的函数原型为 int pthread_mutex_trylock(pthread_mutex_t *mutex);，功能是非阻塞地尝试获取互斥锁，如果互斥锁已经被锁定，则立即返回错误码 EBUSY，而不是等待互斥锁变为可用，参数 mutex 是指向已初始化的互斥锁的指针，成功返回 0，失败返回 EBUSY。
    定时锁定函数 pthread_mutex_timedlock 的函数原型为 int pthread_mutex_timedlock(pthread_mutex_t *restrict mutex, const struct timespec *restrict abstime);，功能是尝试在指定的时间内获取互斥锁，如果超时时间到达，互斥锁仍未解锁，则返回 ETIMEDOUT，参数 mutex 是指向已初始化的互斥锁的指针，abstime 是指向 timespec 结构的指针，包含超时时间，成功返回 0，超时返回 ETIMEDOUT，失败返回其他错误码。

- Joins:
A join is performed when one wants to wait for a thread to finish. A thread calling routine may launch multiple threads then wait for them to finish to get the results. One wait for the completion of the threads with a join. 

加入等待队列中，之后由scheduler进行调度

- Condition Variables:

A condition variable is a variable of type pthread_cond_t and is used with the appropriate functions for waiting and later, process continuation. The condition variable mechanism allows threads to suspend execution and relinquish the processor until some condition is true. **A condition variable must always be associated with a mutex to avoid a race condition** created by one thread preparing to wait and another thread which may signal the condition before the first thread actually waits on it resulting in a deadlock. The thread will be perpetually waiting for a signal that is never sent. Any mutex can be used, there is no explicit link between the mutex and the condition variable. 

- scheduler
the typical scheduling strategies: FIFO and EDF
FIFO: first-in first-out, a queue
EDF: 

- Pitfalls of thread
Race conditions: While the code may appear on the screen in the order you wish the code to execute, threads are scheduled by the operating system and are executed at random. It cannot be assumed that threads are executed in the order they are created. They may also execute at different speeds. When threads are executing (racing to complete) they may give unexpected results (race condition). Mutexes and joins must be utilized to achieve a predictable execution order and outcome.

Thread safe code: The threaded routines must call functions which are "thread safe". This means that there are no static or global variables which other threads may clobber or read assuming single threaded operation. If static or global variables are used then mutexes must be applied or the functions must be re-written to avoid the use of these variables. In C, local variables are dynamically allocated on the stack. Therefore, any function that does not use static data or other shared resources is thread-safe. Thread-unsafe functions may be used by only one thread at a time in a program and the uniqueness of the thread must be ensured. Many non-reentrant functions return a pointer to static data. This can be avoided by returning dynamically allocated data or using caller-provided storage. An example of a non-thread safe function is strtok which is also not re-entrant. The "thread safe" version is the re-entrant version strtok_r.

Mutex Deadlock: This condition occurs when a mutex is applied but then not "unlocked". This causes program execution to halt indefinitely. It can also be caused by poor application of mutexes or joins. Be careful when applying two or more mutexes to a section of code. If the first pthread_mutex_lock is applied and the second pthread_mutex_lock fails due to another thread applying a mutex, the first mutex may eventually lock all other threads from accessing data including the thread which holds the second mutex. The threads may wait indefinitely for the resource to become free causing a deadlock. It is best to test and if failure occurs, free the resources and stall before retrying. 
- solution 1: Resource Hierarchy (Ordering of Resource Acquisition): this strategy avoids deadlock by setting a specific order for grabbing resources (like dongles). If everyone follows this order, it stops situations where two or more coders are waiting on each other, which can cause a deadlock.
- solution 2: Limit Holding Time: in this strategy, you will prevent the deadlock by setting a Time Limit. If a coder can’t get both sides dongles within a certain time, they must release any dongles they have and try again later. This prevents them from waiting forever.
- solution 3: Centralized Control (Waiter Strategy):  this strategy prevents deadlock by controlling access to resources (forks) and ensuring that they are allocated in a way that does not create circular dependencies among the philosophers. So, instead of each philosopher trying to grab forks directly, they ask a central person (the waiter) for permission. The waiter ensures that forks are distributed in a way that prevents deadlocks. For example, if Philosopher 1 requests forks 1 and 2 and gets permission, he can eat. Then, if Philosopher 2 requests forks 2 and 3, the waiter checks and sees that fork 2 is already in use. The waiter will only allow P2 to eat once P1 is done with fork 2. Please note that multiple philosophers can eat simultaneously with the waiter managing forks requests. The waiter’s (Fifth thread) role is to manage forks access requests to avoid deadlock, not to limit eating to just one philosopher at a time. In this project, the monitor is like the waiter, and philosphers are coders, waiting to compile.
- solution 4: time management. Time management is critical in the Dining Philosophers' problem to ensure that each philosopher eats before starving. Use timestamps to record the last time a philosopher ate. Use functions to simulate how long philosophers spend thinking, eating, and sleeping. Regularly check if a philosopher has waited too long to eat to avoid starving. if you manage time effectively, all philosophers have the chance to eat and avoid starvation. in this project, we can also use the monitor thread to detect the coder's state, if they're starving (long time waiting for compile) then give the resource for it in case the coder becomes burnout.

Coffman's four necessary conditions：
1. Mutual Exclusion：资源不能同时被多个线程独占。
2. Hold and Wait：线程持有一个资源，同时等待另一个。
3. No Preemption：资源不能被强制剥夺。
4. Circular Wait：形成循环等待。
如果四个条件同时成立，deadlock 就可能出现。