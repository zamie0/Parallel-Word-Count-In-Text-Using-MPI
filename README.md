# Parallel Word Count In Text Using MPI

A distributed and parallel computing project that compares sequential and parallel word counting implementations using MPI (Message Passing Interface).

## Project Overview

This project implements two versions of a word counting program:
- **Sequential Version** (`sequential.c`): Single-processor word counting implementation
- **Parallel Version** (`parallel_mpi.c`): Multi-processor word counting implementation using OpenMPI

The parallel implementation distributes text processing across multiple MPI processes, demonstrating the performance benefits of parallel computing.

## Authors

- Hazami - leader (215664)
- Aliss (214007)
- Mirsyalni (215569)

## Requirements

### Software Dependencies
- **C Compiler**: GCC or any standard C compiler
- **MPI Implementation**: OpenMPI (for parallel version)
  - Installation on Ubuntu/Debian: `sudo apt-get install libopenmpi-dev openmpi-bin`
  - Installation on macOS: `brew install open-mpi`
  - Installation on Windows: Use MS-MPI or install via WSL

### Input File
- A text file named `100MB-TXT-FILE.txt` in the same directory as the executables
- The program is designed to handle files up to 100 MB

## Compilation

### Sequential Version
```bash
gcc -o sequential sequential.c
```

### Parallel Version (MPI)
```bash
mpicc -o parallel_mpi parallel_mpi.c
```

## Execution

### Sequential Version
```bash
./sequential
```

### Parallel Version
```bash
mpirun -np <number_of_processes> ./parallel_mpi
```

**Example with 4 processes:**
```bash
mpirun -np 4 ./parallel_mpi
```

## How It Works

### Sequential Implementation
1. Reads the entire text file into memory
2. Processes the text sequentially to count words
3. Measures execution time using the `clock()` function
4. Displays word count and execution time

### Parallel Implementation
1. **Master Process (Rank 0)**:
   - Reads the entire text file
   - Divides the text into chunks (avoiding word boundaries)
   - Distributes chunks to worker processes using `MPI_Scatterv`

2. **Worker Processes**:
   - Receive their assigned text chunk
   - Count words in their local chunk
   - Send results back to master using `MPI_Reduce`

3. **Master Process**:
   - Aggregates word counts from all processes
   - Measures execution time using `MPI_Wtime`
   - Displays total word count and execution time

## Key Features

- **Word Boundary Preservation**: The parallel implementation ensures words are not split across process boundaries
- **Dynamic Chunk Distribution**: Text is evenly distributed among all available processes
- **Performance Metrics**: Both implementations measure and display execution time
- **Scalable Design**: Can utilize any number of MPI processes

## Output Format

Both programs display results in a formatted table:
- Executed by (authors)
- Number of processors used
- Processing type (Sequential/With OpenMPI)
- Word count
- Execution time in seconds

## Notes

- Ensure the input file `100MB-TXT-FILE.txt` exists in the working directory
- The program uses whitespace characters to identify word boundaries
- Memory allocation is limited to 100 MB to match the expected file size
- The parallel version requires at least 2 processes to demonstrate parallel processing benefits

