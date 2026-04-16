# 📚 Library Management System

[![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Make](https://img.shields.io/badge/Make-003366?style=for-the-badge&logo=make&logoColor=white)](https://www.gnu.org/software/make/)
[![GitHub](https://img.shields.io/badge/GitHub-100000?style=for-the-badge&logo=github&logoColor=white)](https://github.com)

> A production-ready Library Management System implemented in C, showcasing advanced data structures and algorithms.

## 🎯 Features

| Feature | Implementation | Complexity |
|---------|---------------|------------|
| 📚 Book Management | Doubly Linked List | O(1) insert, O(n) search |
| 👥 User Management | Binary Search Tree | O(log n) search |
| 🔄 Loan Processing | Queue (FIFO) | O(1) enqueue/dequeue |
| 📊 Statistics | QuickSort Algorithm | O(n log n) |
| 💾 Data Persistence | Binary File I/O | O(n) save/load |

## 🚀 Quick Start

```bash
# Clone the repository
git clone https://github.com/Hospoe/library_management_system.git

# Navigate to project
cd library_management_system

# Compile
make

# Run
make run



📁 Project Structure

library_management_system/
├── src/
│   ├── main.c
│   ├── algorithms/
│   │   └── statistics.c
│   ├── data_structures/
│   │   ├── doubly_linked_list.c
│   │   ├── binary_tree.c
│   │   └── queue.c
│   └── io/
│       ├── console_ui.c
│       └── file_io.c
├── include/
│   └── library.h
├── data/
├── Makefile
└── README.md


📊 Performance
Operation	Books (n=1000)	Users (n=1000)
Insert	~0.001 ms	~0.05 ms
Search	~0.5 ms	~0.05 ms
👨‍💻 Author
Hospoe

GitHub: @Hospoe

⭐ Show Your Support
Give a ⭐ if this project helped you!
