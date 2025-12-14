# OpenMP Histogram Optimization Project

### 🎯 The Goal
The goal of this project was to take a slow, sequential C++ program and make it run much faster using parallel computing (OpenMP). We worked on two different types of computational problems:
1. **Random Numbers:** Creating a histogram from millions of random integers (High memory contention).
2. **Prime Factors:** Calculating prime factors for numbers up to 50,000 (High computational load).

### 🐢 Part 1: Naive Approach (The "Safe" Way)
First, I parallelized the code using a simple strategy to ensure correctness:
* **Technique:** Used `atomic` locks to protect memory.
* **Result:** It was correct, but slow. Threads spent too much time waiting in line to update the memory (data races).
* **Speed:** Actually slower than the sequential version for random numbers due to lock overhead.

### 🚀 Part 2: Best Effort Approach (The "Fast" Way)
Next, I optimized the code to remove the bottlenecks:
* **Technique 1 (Privatization):** gave each thread its own local memory histogram so they never have to fight for access.
* **Technique 2 (Dynamic Scheduling):** Used for the prime numbers to balance the workload, ensuring no thread sat idle while others worked on "hard" numbers.
* **Result:** Massive speed improvement.

### 📊 Performance Results (On 32 Threads)

| Problem Type | Naive Speedup | Optimized Speedup |
| :--- | :--- | :--- |
| **Random Histogram** | ~0.7x (Slower) | **~21.2x (Super Fast)** |
| **Prime Factors** | ~10x (Decent) | **~13.3x (Goal Met)** |

---
*Environment: University of Vienna ALMA Cluster (AMD EPYC 7502).*
