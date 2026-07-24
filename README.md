# Telecom Network Log Analyzer

> **Originally developed in Fall 2025 as a university programming project and later published to GitHub as part of my software engineering portfolio.**

A modular command-line application written in C that processes and analyzes telecom network log data. The program loads network logs from a CSV file, generates reports, analyzes network congestion, searches user activity, and performs billing calculations through a menu-driven interface.

## Features

- Load and validate telecom network log data from CSV files
- Generate reports for successful and dropped network calls
- Analyze network congestion by identifying overloaded cell towers
- Search network logs by User ID
- Calculate the highest billed user based on call duration and data usage
- Modular architecture with separate source files for each component
- Menu-driven command-line interface

## Technologies

- C
- Makefile
- File I/O
- CSV Processing
- Modular Programming
- Git

## Project Structure

```text
telecom-network-log-analyzer/
├── main.c
├── telecom.h
├── log_io.c
├── analytics.c
├── billing.c
├── search.c
├── Makefile
├── network_logs.csv
├── .gitignore
└── README.md
```

## Building the Project

Compile the project using the provided Makefile:

```bash
make
```

Run the executable:

```bash
./telecom_analyzer
```

*(On Windows, run the generated executable instead.)*

## Skills Demonstrated

- Modular software development
- File I/O and CSV parsing
- Data validation
- Structured programming in C
- Algorithm design
- Command-line application development
- Version control with Git

## What I Learned

Through this project, I strengthened my understanding of modular software design by separating functionality into reusable source files and header files. I gained experience working with file I/O, parsing CSV datasets, validating input data, implementing data analysis algorithms, and organizing larger C programs using Makefiles and Git.