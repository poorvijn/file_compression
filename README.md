# Evaluation and Comparison of File Compression Techniques

A Windows-based application for implementing and comparing three classical lossless file compression algorithms:

- Huffman Coding
- Shannon–Fano Coding
- Lempel–Ziv–Welch (LZW)

This project was developed as part of the **Advanced Data Structures and Algorithms Laboratory (CSE5141)** at Manipal Academy of Higher Education. :contentReference[oaicite:1]{index=1}

---

## Overview

The application provides a graphical interface that allows users to compress text files using one of three lossless compression algorithms and compare their performance.

The project evaluates the algorithms based on:

- Compression ratio
- Execution time
- Memory efficiency
- Performance across different file sizes

---

## Features

- Windows GUI built using Win32 API
- Support for three compression algorithms
  - Huffman Coding
  - Shannon–Fano Coding
  - LZW
- Compress text files using any selected algorithm
- Compare compression efficiency
- Simple interface for educational and experimental purposes

---

## Algorithms Implemented

### Huffman Coding
- Frequency-based prefix coding
- Generates optimal variable-length codes
- Fast execution with good compression performance

### Shannon–Fano Coding
- Top-down entropy encoding technique
- Assigns shorter codes to frequent symbols
- Useful for comparison with Huffman Coding

### Lempel–Ziv–Welch (LZW)
- Dictionary-based lossless compression
- Dynamically builds a dictionary of repeated patterns
- Performs especially well on repetitive datasets

---

## Technologies Used

- C Programming Language
- Win32 API
- Windows File Handling APIs

---

## Project Structure

```
backend/
dataset/
README.md
source files
```

---

## Experimental Evaluation

The algorithms were evaluated on text files ranging from **1 KB to 1 MB**.

Performance metrics include:

- Compression ratio
- Execution time
- Compressed file size

### Summary

| Algorithm | Strength |
|-----------|----------|
| Huffman | Best overall performance |
| Shannon–Fano | Educational comparison |
| LZW | Excellent for repetitive data |

---

## Future Improvements

- Support decompression
- Support binary and multimedia files
- Add graphical comparison charts
- Improve GUI
- Extend to hybrid compression techniques

---

## Team Members

- **Sharanya Rao** — LZW Algorithm Implementation
- **Poorvi J. Nayak** — Shannon–Fano Algorithm Implementation
- **Deeptansh Verma** — Huffman Coding Implementation

---

## Academic Information

**Course:** CSE5141 – Advanced Data Structures and Algorithms Laboratory

**Institution:** Manipal Institute of Technology, MAHE

Academic Year: 2025–2026

---

## License

Developed for academic purposes.
