## Simple online judge

This consists of three separate programs.

### submit [filename.cpp] [ip:port of manager]

Outputs the ip:port of this submitter on start.

Emits and terminates on receiving the verdict

### start_manager

Outputs the ip:port of this manager on start.

Emits every time

- it receives a submission.
- the submission is taken by a grader
- a verdict is sent back

(Extension) log to disk

### start_grader [ip:port of manager]

Outputs the ip:port of this grader on start.

Emits every time
- it receives a submission
- it finishes a submission

### Architecture

The manager has two queue rings, one for submit -> grader, and one for grader -> submit.

### Implementation ideas

The grader forks and execves

- once to execute a shell script for compiling the submission

- [number of tests] times to execute each test case.

We will need signals for

- timeouts/errors/done/etc...

Use dup2 to route stdin stdout to files.

### Remarks

We will ignore for now

- isolation

- code safety checking

- failure modes

- concurrency whenever possible (not avoidable in the manager ring)

- heartbeats, lost submission handling, acknowledgements, etc... (everything in system design)

and focus on implementing the core

### Uses

While not practical in the real world as-is, it is quite useful in AI workflows. The submit interface executable hides away the traceback for AI to exploit the testing system.