#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include <iostream>
#include <cstddef>
#include <cassert>

// ─────────────────────────────────────────────
//  Custom Fixed-Size Memory Allocator
//  Technique : Memory Pool + Free-List
//  Allocation : O(1)   Deallocation : O(1)
// ─────────────────────────────────────────────

class MemoryAllocator {
private:

    // Each free block stores a pointer to the next free block
    // This forms our FREE LIST (singly linked list of free blocks)
    struct FreeBlock {
        FreeBlock* next;   // pointer to next free block
    };

    // ── Pool metadata ──────────────────────────
    void*      m_poolStart;   // start of raw memory pool
    size_t     m_blockSize;   // size of each fixed block (bytes)
    size_t     m_blockCount;  // total number of blocks in pool
    FreeBlock* m_freeList;    // head of free list

    // ── Statistics ────────────────────────────
    size_t m_allocated;       // blocks currently in use
    size_t m_totalAllocs;     // lifetime allocation count
    size_t m_totalDeallocs;   // lifetime deallocation count

public:
    // Constructor: creates pool of blockCount blocks, each blockSize bytes
    MemoryAllocator(size_t blockSize, size_t blockCount);

    // Destructor: releases entire pool
    ~MemoryAllocator();

    // Allocate one block → O(1)
    void* allocate();

    // Deallocate one block → O(1)
    void  deallocate(void* ptr);

    // Print current state of allocator
    void  printStats() const;
    void  printFreeList() const;

    // Getters
    size_t getFreeBlocks()  const { return m_blockCount - m_allocated; }
    size_t getUsedBlocks()  const { return m_allocated; }
    size_t getTotalBlocks() const { return m_blockCount; }

private:
    // Check if pointer belongs to this pool
    bool isValidPointer(void* ptr) const;
};

#endif // MEMORY_ALLOCATOR_H
