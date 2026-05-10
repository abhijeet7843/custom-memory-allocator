# Custom Fixed-Size Memory Allocator in C++

## Overview
A high-performance custom memory allocator using **Memory Pool** and **Free-List** techniques, achieving **O(1)** allocation and deallocation.

## Key Concepts

### Memory Pool
- One large contiguous block of memory allocated upfront
- Split into fixed-size blocks
- Eliminates fragmentation
- Much faster than repeated `malloc`/`new` calls

### Free List
- A singly linked list of available (free) blocks
- Each free block stores a pointer to the next free block
- Head of list always points to next available block

```
Pool Memory:
[Block0][Block1][Block2][Block3]...[BlockN]

Free List:
HEAD → [Block0] → [Block1] → [Block3] → NULL
                  (Block2 is allocated/in use)
```

## How It Works

### Allocation — O(1)
```
1. Check if freeList is NULL (pool empty)
2. Pop head of free list
3. Return pointer to that block
```

### Deallocation — O(1)
```
1. Push block back to head of free list
2. Decrement allocated count
```

## Files
| File | Description |
|------|-------------|
| `memory_allocator.h` | Class declaration |
| `memory_allocator.cpp` | Implementation |
| `main.cpp` | Demo and tests |

## How to Compile and Run

```bash
g++ -std=c++17 main.cpp memory_allocator.cpp -o allocator
./allocator
```

## Features
- ✅ O(1) allocation and deallocation
- ✅ Fixed-size block management
- ✅ Free-list based memory reuse
- ✅ Fragmentation reduction
- ✅ Pointer validation
- ✅ Memory statistics tracking

## Interview Talking Points
1. **Why memory pool?** → Avoids repeated OS calls, reduces fragmentation
2. **Why free list?** → O(1) allocation — just pop the head
3. **Why O(1)?** → No searching needed, head of list is always next free block
4. **Fragmentation?** → Fixed-size blocks eliminate external fragmentation
5. **Real world use?** → Game engines, embedded systems, Qualcomm DSP firmware
