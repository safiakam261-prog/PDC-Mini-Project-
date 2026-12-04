# PDC Mini Project: Parallel and Distributed File Searching System

## 1. Project Overview

This project is developed as part of the Parallel and Distributed Computing (PDC) course. It implements a C++ File Searching System using three different computing approaches:

1. Sequential Computing
2. Parallel Computing using OpenMP
3. Distributed Computing using TCP Sockets

The system searches for a specific whole word in multiple `.txt` files and reports the search results, including occurrences, matching lines, bytes scanned, and execution time.

## 2. Project Objectives

- Implement a file-searching system using C++.
- Understand sequential and parallel execution.
- Implement parallel processing using OpenMP.
- Explore distributed computing using TCP socket communication.
- Compare execution time and performance across different implementations.
- Understand task distribution and workload balancing.

## 3. System Implementations

### 3.1 Sequential Implementation

The sequential implementation processes text files one by one using a single execution flow.

**Main Features:**
- Searches for a specified whole word.
- Processes files sequentially.
- Counts word occurrences and matching lines.
- Measures execution time using C++ Chrono.

### 3.2 Parallel Implementation (OpenMP)

The parallel implementation uses OpenMP to distribute file-searching tasks among multiple threads.

**Main Features:**
- Uses OpenMP parallel for.
- Supports dynamic and static scheduling.
- Allows users to specify the number of threads.
- Processes multiple files concurrently.
- Measures execution time.

**Scheduling Methods:**
- Static Scheduling
- Dynamic Scheduling

### 3.3 Distributed Implementation (TCP Sockets)

The distributed implementation uses a client-worker architecture to distribute searching tasks among multiple worker processes.

**Search Server:**
- Creates a TCP server socket.
- Accepts worker connections.
- Assigns files to workers.
- Collects results from workers.
- Calculates total execution time.

**Search Worker:**
- Connects to the server.
- Receives search terms and file assignments.
- Searches assigned files.
- Sends results back to the server.

**Load Balancing:**

The server uses a workload distribution strategy that assigns larger files first to the worker with the lowest currently assigned byte count.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| OpenMP | Parallel processing |
| TCP Sockets | Distributed communication |
| C++ Chrono | Execution time measurement |
| Git & GitHub | Version control and project hosting |

## 5. Search Functionality

The system provides:
- Case-insensitive whole-word searching.
- File discovery for `.txt` files.
- Total occurrence counting.
- Matching line counting.
- Bytes scanned.
- Execution time measurement.

## 6. Performance Evaluation

All three implementations measure execution time in milliseconds.

The output provides:
- Number of files processed.
- Files containing matches.
- Total occurrences.
- Matching lines.
- Bytes scanned.
- Number of workers or threads.
- Total execution time.

Actual performance results will be added after running experiments under the same conditions.

## 7. Repository Structure

```text
PDC-Mini-Project/
│
├── Sequential/
│   ├── Sequential.cpp
│   └── search_core.hpp
│
├── Parallel/
│   ├── Parallel.cpp
│   └── search_core.hpp
│
├── Distributed/
│   ├── SearchServer.cpp
│   ├── SearchWorker.cpp
│   ├── search_core.hpp
│   └── socket_protocol.hpp
│
└── README.md
```

## 8. Conclusion

This project demonstrates how the same file-searching problem can be solved using sequential, parallel, and distributed computing approaches.

It provides practical experience with OpenMP, multithreading, TCP socket communication, workload distribution, and performance evaluation.

## 9. Project Repository

GitHub: https://github.com/safiakam261-prog/PDC-Mini-Project-
