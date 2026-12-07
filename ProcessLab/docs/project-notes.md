# Project notes and viva preparation

## Abstract
ProcessLab simulates five CPU scheduling policies and visualizes their execution timelines and performance. The project enables comparative experiments using configurable arrival times, burst times, priorities and quantum sizes. A standalone C++17 engine provides the core implementation and a browser port makes experimentation accessible.

## Objectives
- Model a ready queue and process state transitions.
- Compare preemptive and non-preemptive scheduling.
- Compute waiting, response, turnaround and utilization metrics.
- Validate known examples and randomized workloads.

## Suggested experiment
Run the supplied workload for all policies. Record average waiting and response times. Vary Round Robin quantum from 1 to 10 and discuss the tradeoff between responsiveness and the number of execution segments. Since context-switch overhead is assumed zero, don't interpret the result as a measured operating-system performance benchmark.

## Viva questions
1. Why use a deque? It supports FIFO insertion/removal and requeueing in Round Robin.
2. Why does SRTF preempt? A newly ready process with a smaller remaining burst may reduce waiting time.
3. Can priority scheduling starve jobs? Yes in an ongoing workload; aging can mitigate this.
4. Why is response time different from waiting time? Response measures only delay until first execution, while waiting includes later ready-queue intervals.
5. What does the quantum control? The maximum uninterrupted allocation in Round Robin when competitors exist.
6. What limitations apply? Single CPU, integer time, known bursts, no I/O or context-switch cost.
7. Does the dashboard directly execute C++? No, it runs a separately tested JavaScript port. The native CLI demonstrates the C++ implementation.

## Future extensions
Add I/O bursts, aging, multicore scheduling, measured context-switch costs and a WebAssembly build of the native engine.
