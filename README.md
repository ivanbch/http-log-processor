# HTTP Access Log Processor 🚀

A high-performance C++ tool for parsing, analyzing, and reporting on web server access logs using the Apache Combined Log Format.

This project was built from scratch without relying on the C++ Standard Template Library (STL) for its core data structures, demonstrating deep understanding of memory management, algorithmic efficiency, and low-level data organization.

## 🛠️ Features

- **Custom Data Structures**: Implements generic Linked Lists, Hash Tables, and Min-Heaps from scratch using C++ templates.
- **Log Parsing**: Fast offline processing of standard Apache access logs.
- **Statistical Analysis**: Aggregates total requests, success/failure rates, and categorizes HTTP response codes.
- **IP Tracking**: Groups and counts requests by client IP address.
- **Top Resources**: Identifies the Top-10 most requested resources using a custom Min-Heap implementation.
- **Advanced Filtering**: Filters logs by specific IP, specific resource, or error types (4xx, 5xx).
- **Report Generation**: Exports formatted statistical reports to terminal or text files.

## 💻 Tech Stack & Architecture

- **Language**: C++17
- **Core Structures**: 
  - `Lista<T>`: Generic Linked List used for base storage and Hash Table chaining.
  - `HashTable<K,V>`: Used for O(1) average-time grouping by IP and counting resources.
  - `MinHeap<T>`: Used for efficient O(N log K) calculation of the most requested resources.
- **Design Pattern**: Object-Oriented Design (OOD) separating Domain logic, Data Structures, and Console Menu interfaces.

## 🚀 Getting Started

### Compilation

```bash
g++ -std=c++17 -Wall src/main.cpp src/dominio/EntradaLog.cpp src/dominio/ProcesadorLogs.cpp src/dominio/GeneradorReportes.cpp src/dominio/MenuConsola.cpp -o log_processor
```

### Usage

```bash
./log_processor <path_to_log_file.log>
```

**Example:**
```bash
./log_processor datos/access.log
```

## 📊 Documentation

The `docs/` directory contains detailed documentation of the internal architecture:
- `especificacion.pdf`: System inputs, functionalities, and non-functional requirements.
- `diseno.pdf`: Internal data structure design, time complexity analysis, and component relationships.

## 🤝 Authors

* **Ivan Bachmann** 
* **Laura Velazquez**
