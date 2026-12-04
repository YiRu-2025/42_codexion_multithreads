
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

文件	负责什么
parsing.c	参数合法性、时间单位转换
init.c	分配和初始化对象
simulation.c	创建线程、启动屏障、join
coder_routine.c	coder 工作状态机
scheduler.c	请求、仲裁、授予资源
heap.c	heap 的基本操作
fifo.c	FIFO 比较规则
edf.c	EDF 比较规则
dongle.c	dongle 的占用和释放
cooldown.c	冷却时间管理
monitoring.c	burnout 检查
write.c	日志序列化
clean.c	资源释放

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
# Instructions
main
 ├── parsing
 ├── init_program
 ├── start_simulation
 │    ├── 设置 simulation start time
 │    ├── 初始化每个 coder 的 last_compile_start
 │    ├── 创建 monitor thread
 │    └── 创建所有 coder threads
 ├── join_threads
 └── cleanup_program
# structure design
6 subsystems:
1. config and arg parsing
2. coder management
each coder has its own life cycle and state, but all coders shared:
- dongles
- scheduler
- simulation status
- logging system
- timing info
3. resource management
manage n dongles, control the access, release and cooldown
4. scheduling
implement fifo and edf, use self-defined priority queue
5. monitoring & synchronization
independent monitor thread to check burnout and simulation termination
6. logging & cleanup
ensure no-cross output, correctly stop the thread, destroy the mutex/condition variable, release the memory

structure:
t_program: the whole simulation's configuration and shared states
- simulation configuration: 8 args
- runtime info

t_coder: each coder's state: requesting -> compiling -> debugging -> refactoring / burnt out or finished
- id
- thread to store pthread ID
- left_dongle
- right_dongle
- last_compile_start
- request_time for fifo request order
- compile_cnt
- state
- finished
- reference to program to shared simulation context

t_dongle: each dongle's state
- id
- mutex
- is_taken for ownership
- able_time after cooldown for availability

t_scheduler: requesting queue and schedule strategy
- strategy
- heap: store the waiting requests
- size: current amount of requests
- cap: max capacity
- nxt_seq: to ensure the request order
- mutex: protect the heap and scheduling state
- cond: notify the waiting threads

t_monitor: monitoring burnout, check if should terminate the simulation, notify all threads to stop
But not need to create independent t_monitor, since its duty is to monitor the whole simulation, not an independent data. it can use *program, coder array in program, shared simulation state in program, or pthread_t monitor_thread


# Resources
1. https://www.geeksforgeeks.org/operating-systems/difference-between-process-and-thread/
2. https://zhuanlan.zhihu.com/p/2030773264079905387
3. https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html
4. https://medium.com/@denaelgammal/dining-philosophers-problem-42-project-guide-mandatory-part-a20fb8dc530e

# Blocking cases handled
describing all the concurrency issues addressed in
your solution (e.g., deadlock prevention and Coffman’s conditions, starvation prevention,
cooldown handling, precise burnout detection, and log serialization).

synchronization problem:
each coder need to take left and right dongles at the same time to compile.
if the neighbour is requesting as well, both of them will take the left one and wait for the right one, which is circular wait causing deadlock.
the coffman's conditions:
1. Mutual Exclusion：资源不能同时被多个线程独占。
2. Hold and Wait：线程持有一个资源，同时等待另一个。
3. No Preemption：资源不能被强制剥夺。
4. Circular Wait：形成循环等待。
如果四个条件同时成立，deadlock 就可能出现。

solution for it:
a central resource arbitration mechanism
coder make request to scheduler for double-dongles, the resource manager check if left and right dongles are both available atomically, if yes, authourized double dongles to the coder.
the key is that a coder shouldn't hold one dongle and wait for another.

如何分配结构体数组	malloc array of structs in C
如何通过指针访问结构体字段	C struct pointer arrow operator
如何初始化 mutex	pthread_mutex_init man page
如何初始化 condition variable	pthread_cond_init man page
如何检查 malloc 失败	malloc NULL check C
如何实现环形数组	circular array modulo operator C
如何处理初始化失败	C partial initialization cleanup pattern
# Thread synchronization mechanisms
explaining the specific threading prim-
itives used in your implementation (pthread_mutex_t, pthread_cond_t, custom event
implementation) and how they coordinate access to shared resources (dongles, logging,
monitor state). Include examples of how race conditions are prevented and how thread-safe
communication is achieved between coders and the monitor.