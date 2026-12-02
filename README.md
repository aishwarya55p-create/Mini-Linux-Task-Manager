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
