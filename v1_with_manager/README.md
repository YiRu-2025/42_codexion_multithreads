# Codexion

## Resource arbitration

The implementation uses one centralized Resource Manager. A coder submits one
request containing both adjacent dongles; it never acquires the dongles separately.
The manager owns one mutex, one condition variable, and one binary heap. The
manager mutex protects the heap and every dongle's `in_use` and `able_time`
fields, so checking and granting both dongles is one atomic operation.

### Strict FIFO

Requests receive a monotonically increasing sequence number when they enter
the manager. The smallest sequence is always at the heap root.

### Strict EDF

The heap key is `last_compile_start + time_to_burnout`. Equal deadlines are
ordered by request arrival sequence (the same monotonically increasing sequence
used by FIFO). This is deterministic and avoids a permanent coder-ID bias when
several coders have the same millisecond deadline.

### Strict conflict-priority rule

A request may be granted only if no higher-priority pending request shares
either of its dongles. A higher-priority request therefore cannot be overtaken
on a dongle it needs. A later request using two completely unrelated dongles
may proceed, preserving safe parallelism. The manager may grant several
non-conflicting requests in one dispatch pass.

### Cooldown and release

Both dongles are marked occupied while holding the manager mutex. At release,
both are marked free and their next available timestamps are updated under the
same mutex. The manager then broadcasts its condition variable.

## Build

```sh
make
make re
```

Compiler flags: `-Wall -Wextra -Werror -pthread`.

## Usage

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown fifo|edf
```

## Important scheduling note

The manager enforces strict priority for every pair of requests that share a
dongle, while allowing non-conflicting requests to run in parallel. Atomic
acquisition prevents partial resource ownership. For EDF, the absolute deadline is captured when the request enters the manager.
A waiting request therefore becomes increasingly urgent as its deadline
approaches; newly arriving requests cannot repeatedly jump ahead merely because
they have a lower coder ID. Equal-deadline requests are served in arrival order.
A request blocked by a currently compiling coder is released when that coder
finishes; the manager then dispatches the highest-priority eligible request.

EDF cannot make an overloaded configuration feasible. For example, with five
coders, a 200 ms compile, a 500 ms full coder cycle, and 100 ms dongle cooldown,
two neighboring coders would each require the same dongle for 200 ms every
500 ms, plus cooldown after each release: 2 * (200 + 100) = 600 ms of
serialized dongle time per 500 ms. That configuration is infeasible, so burnout
is not evidence of starvation. Liveness claims must be evaluated only after
checking resource demand and cooldown against the available dongles.
