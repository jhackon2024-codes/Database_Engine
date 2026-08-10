# Database Engine

An advanced multi-file database engine implemented with C and C++. This project demonstrates:

- Storage manager with fixed-size page layout
- B-tree index layer
- Transaction and write-ahead logging (WAL)
- Query planner for simple SQL operations
- C-compatible API wrapper for embedding in C programs

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
.
# or on Windows
build\\db_shell.exe
```

## Features

- `CREATE TABLE`
- `INSERT`
- `SELECT` and indexed lookups
- Transaction `COMMIT` / `ROLLBACK`
- Extensible storage and query planning architecture
