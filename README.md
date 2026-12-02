# Mini Linux Task Manager

## Project Description
Mini Linux Task Manager is a C++ application that monitors and manages running processes in a Linux operating system.

## Technologies Used
- C++17
- Linux / Ubuntu
- GitHub
- Linux `/proc` filesystem

## Features
1. Display running processes.
2. Show Process ID (PID).
3. Display process names.
4. Monitor CPU usage.
5. Monitor memory usage.
6. Display process state and priority.
7. Terminate selected processes.
8. Refresh process list.

## Project Structure

```text
Mini-Linux-Task-Manager/
│
├── include/
│   ├── process.h
│   ├── cpu.h
│   ├── memory.h
│   └── manager.h
│
├── src/
│   ├── main.cpp
│   ├── process.cpp
│   ├── cpu.cpp
│   ├── memory.cpp
│   └── manager.cpp
│
├── Makefile
├── README.md
└── .gitignore
```

## How to Compile

```bash
make
```

## How to Run

```bash
./taskmanager
```

## How to Clean

```bash
make clean
```

## Team Members

1. Aishwarya P
2. Spoorthi B M
3. Rakshitha Rajkumar Ni Khot
4. Pratiksha Angolkar
5. Yashaswini K S

## Operating System
Linux / Ubuntu

## Project Type
Mini Project – C++
## Team Members and Work Division

### Member 1 – Aishwarya P
**Module:** Process Discovery and Identity
- Find process IDs from `/proc`.
- Read process names, states and priorities.
- Handle inaccessible or terminated processes.

### Member 2 – Spoorthi B M
**Module:** CPU Monitoring
- Read CPU counters.
- Calculate process CPU usage percentage.
- Monitor CPU usage using two samples.

### Member 3 – Rakshitha Rajkumar Ni Khot
**Module:** Memory Monitoring
- Read memory information using VmRSS.
- Convert memory from KB to MB.
- Handle missing memory information.

### Member 4 – Pratiksha Angolkar
**Module:** Process Details and Safe Termination
- Verify process state and priority.
- Test SIGTERM functionality.
- Check error handling and edge cases.

### Member 5 – Yashaswini K S
**Module:** User Interface and Integration
- Develop the menu and process table.
- Implement refresh and process selection.
- Integrate all modules.
- Maintain Makefile and README.
