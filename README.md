# ISEC - Introduction to Artificial Intelligence (IIA) - Optimization for Coin Change Problem (2024/2025)

## Context

This repository contains the project materials developed for the practical assignment #2 of the **Introduction to Artificial Intelligence (IIA)** course unit, part of the Computer Engineering degree at the Coimbra Institute of Engineering (ISEC), during the 2024/2025 academic year.

## Project Goal

The primary objective was to design, implement, and test different **optimization methods** in **C** to find high-quality solutions for various instances of the **Coin Change Problem**. The goal is to reach a target value (V) using the minimum possible number of coins from a given set.

## Key Aspects Covered

* **Problem Representation:** Solutions are represented as integer vectors where each position indicates the quantity of a specific coin type.
* **Optimization Algorithms Implemented:**
    * **Hill Climbing:** A local search algorithm implemented in C, iteratively attempting to improve a solution by exploring its neighborhood. Explored variations with different neighborhood functions and acceptance criteria for equal-cost solutions.
    * **Evolutionary Algorithm:** A population-based approach implemented in C, using selection (tournament selection), recombination (1-point and 2-point crossover), and mutation (substitution and swap) operators. Explored strategies for handling invalid solutions (penalty vs. repair).
    * **Hybrid Algorithm:** Combination of the Evolutionary Algorithm and Hill Climbing implemented in C, exploring approaches where local search refines the initial population or the final best solution.
* **Evaluation Function:** Solution quality is measured by the number of coins used. Invalid solutions (sum not equal to V) are penalized or repaired.
* **Experimental Analysis:** Comprehensive testing across different problem instances (e.g., `file1.txt` to `file5.txt`), varying algorithm parameters (iterations, population size, probabilities, operators) and comparing the performance (Best Solution, Mean Best Fitness - MBF) of each method.

## Tools and Languages Used
* **Language:** C
* **IDE:** CLion

## Repository Contents

| File / Folder | Description |
| :------------ | :---------- |
| **`/Source/`** | **Contains all C source code** (including `.c` and `.h` files, `CMakeLists.txt` within the `Codigo Fonte` folder) and the **Excel file with detailed results** (`IIA_TP2_Resultados.xlsx`). |
| `Relatório.pdf` | The final project report detailing the implementation, tests, and analysis. |
| `TP2_IIA_2425.pdf` | The original assignment brief (Enunciado) for the course unit. |

## Authors

* Diogo Silva
* Paulo Soares
