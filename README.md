# Student Grade Calculator

A C++ program that calculates student final grades, sorts students, separates passed and failed students, and compares the performance of different STL containers and categorization strategies.

## Features

- Reads student records from text files.
- Calculates final grades using homework averages and exam results.
- Calculates final grades using homework medians and exam results.
- Sorts students according to their final average.
- Separates passed and failed students.
- Compares `std::vector`, `std::list`, and `std::deque`.
- Supports two student categorization strategies.
- Measures reading, sorting, splitting, and writing execution times.

## Grade Calculation

The final grade is calculated using:

- Homework: 40%
- Exam: 60%
- Passing mark: 5.0

## Containers

1. `std::vector`
2. `std::list`
3. `std::deque`

## Categorization Strategies

### Strategy 1 - Copy Students

Uses `std::copy_if` to copy passed and failed students into separate containers. The original container remains unchanged.

### Strategy 2 - Move Failed Students

Uses `std::stable_partition` to separate passed and failed students. Failed students are moved into a separate container, while passed students remain in the original container.

## Available Datasets

- 10,000 students
- 100,000 students
- 1,000,000 students
- Custom filename

## Compilation and Execution

### Option 1: Using Make

Compile the program:

```bash
make
```

Run the program:

```bash
./student_calc
```

Remove the compiled program and object files:

```bash
make clean
```

### Option 2: Using CMake

Configure the project:

```bash
cmake -S . -B build
```

Build the program:

```bash
cmake --build build
```

Run the program:

```bash
./build/student_calc
```

## How to Use the Application

1. Compile the program using Make or CMake.
2. Run the executable.
3. Select an STL container: vector, list, or deque.
4. Select a categorization strategy:
   - Strategy 1: Copy passed and failed students.
   - Strategy 2: Move failed students.
5. Select a dataset: 10,000, 100,000, 1,000,000 students, or enter a custom filename.
6. Wait for the performance analysis to finish.
7. Review the execution times displayed by the program.

The program generates `passed_students.txt` and `failed_students.txt` containing the categorized student records.

## Performance Analysis

The program measures:

- Data reading time
- Data sorting time
- Data splitting time
- Data writing time
- Total execution time

### Benchmark Results: 1,000,000 Students

The following results were obtained using the same dataset for all six combinations.

| Container | Strategy | Read (s) | Sort (s) | Split (s) | Write (s) | Total (s) |
|---|---:|---:|---:|---:|---:|---:|
| Vector | 1 | 0.8058 | 0.3269 | 0.2805 | 0.4953 | 1.9085 |
| Vector | 2 | 0.8462 | 0.2760 | 0.1591 | 0.4802 | 1.7614 |
| List | 1 | 0.8898 | 0.5650 | 0.4400 | 0.5294 | 2.4241 |
| List | 2 | 1.0063 | 0.5916 | 0.4591 | 0.6101 | 2.6671 |
| Deque | 1 | 0.7312 | 0.6230 | 0.0980 | 0.5556 | 2.0079 |
| Deque | 2 | 0.7050 | 0.6591 | 0.1936 | 0.5177 | 2.0753 |

### Benchmark Discussion

For the one-million-student dataset, `std::vector` with Strategy 2 achieved the fastest total execution time of approximately 1.7614 seconds.

Strategy 2 was faster than Strategy 1 for both vector and deque in this test. However, Strategy 1 performed better than Strategy 2 with the list container.

The list container had the slowest total execution time in both strategies. Overall, vector with Strategy 2 was the best-performing combination in this benchmark.

These results represent individual test runs. Execution times may vary depending on the computer and system conditions.

## Project Structure

- `main.cpp` - Main program logic and performance analysis.
- `Person.h` - Person class declaration.
- `Person.cpp` - Person class implementation and grade calculations.
- `FileGenerator.h` - Student dataset generation.
- `Makefile` - Build instructions for Unix-like systems.
- `CMakeLists.txt` - Cross-platform CMake configuration.
- `Students.txt` - Sample student data.
- `students10000.txt` - Dataset containing 10,000 students.
- `students100000.txt` - Dataset containing 100,000 students.
- `students1000000.txt` - Dataset containing 1,000,000 students.

## Releases

### V0.25
Initial implementation of the student grade calculator.

### V1.0
Introduces three STL containers, two categorization strategies, performance comparisons, and support for Make and CMake.