#include "memory_allocator.h"
#include <cstring>
#include <stdexcept>

// ─────────────────────────────────────────────────────────────────
//  Constructor
//  → Allocates one large contiguous block (the POOL)
//  → Splits it into fixed-size blocks
//  → Links all blocks into a FREE LIST
// ─────────────────────────────────────────────────────────────────
MemoryAllocator::MemoryAllocator(size_t blockSize, size_t blockCount)
    : m_blockSize(blockSize < sizeof(FreeBlock) ? sizeof(FreeBlock) : blockSize),
      m_blockCount(blockCount),
      m_freeList(nullptr),
      m_allocated(0),
      m_totalAllocs(0),
      m_totalDeallocs(0)
{
    // Allocate the entire pool at once
    m_poolStart = ::operator new(m_blockSize * m_blockCount);
    if (!m_poolStart)
        throw std::bad_alloc();

    // ── Build Free List ──────────────────────────────────────────
    // Walk through pool and chain every block to the next
    //
    //  Pool memory layout:
    //  [Block0][Block1][Block2]...[BlockN-1]
    //     ↓        ↓       ↓
    //  next →  next →  next → nullptr
    //
    char* ptr = static_cast<char*>(m_poolStart);
    m_freeList = reinterpret_cast<FreeBlock*>(ptr);

    FreeBlock* current = m_freeList;
    for (size_t i = 1; i < m_blockCount; ++i) {
        ptr += m_blockSize;
        current->next = reinterpret_cast<FreeBlock*>(ptr);
        current       = current->next;
    }
    current->next = nullptr;  // last block points to nothing

    std::cout << "[Allocator] Pool created: "
              << m_blockCount << " blocks × "
              << m_blockSize  << " bytes = "
              << m_blockSize * m_blockCount << " bytes total\n";
}

// ─────────────────────────────────────────────────────────────────
//  Destructor — release the whole pool at once
// ─────────────────────────────────────────────────────────────────
MemoryAllocator::~MemoryAllocator()
{
    ::operator delete(m_poolStart);
    std::cout << "[Allocator] Pool destroyed.\n";
}

// ─────────────────────────────────────────────────────────────────
//  allocate() — O(1)
//
//  Before:  freeList → [B0] → [B1] → [B2] → ...
//  After:   freeList →        [B1] → [B2] → ...
//  Returns: pointer to B0
// ─────────────────────────────────────────────────────────────────
void* MemoryAllocator::allocate()
{
    if (m_freeList == nullptr) {
        std::cerr << "[Allocator] ERROR: Out of memory!\n";
        return nullptr;
    }

    // Pop head of free list → O(1)
    FreeBlock* block = m_freeList;
    m_freeList       = m_freeList->next;

    ++m_allocated;
    ++m_totalAllocs;

    // Zero-initialise the block before handing it out
    std::memset(block, 0, m_blockSize);

    std::cout << "[Allocator] Allocated block @ "
              << static_cast<void*>(block)
              << "  (used=" << m_allocated
              << ", free=" << getFreeBlocks() << ")\n";

    return static_cast<void*>(block);
}

// ─────────────────────────────────────────────────────────────────
//  deallocate() — O(1)
//
//  Before:  freeList → [B1] → [B2] → ...
//  After:   freeList → [B0] → [B1] → [B2] → ...
//  (pushes block back to head of free list)
// ─────────────────────────────────────────────────────────────────
void MemoryAllocator::deallocate(void* ptr)
{
    if (ptr == nullptr) return;

    if (!isValidPointer(ptr)) {
        std::cerr << "[Allocator] ERROR: pointer does not belong to this pool!\n";
        return;
    }

    // Push to head of free list → O(1)
    FreeBlock* block = static_cast<FreeBlock*>(ptr);
    block->next      = m_freeList;
    m_freeList       = block;

    --m_allocated;
    ++m_totalDeallocs;

    std::cout << "[Allocator] Deallocated block @ " << ptr
              << "  (used=" << m_allocated
              << ", free=" << getFreeBlocks() << ")\n";
}

// ─────────────────────────────────────────────────────────────────
//  isValidPointer — checks ptr is inside our pool AND aligned
// ─────────────────────────────────────────────────────────────────
bool MemoryAllocator::isValidPointer(void* ptr) const
{
    char* p    = static_cast<char*>(ptr);
    char* start = static_cast<char*>(m_poolStart);
    char* end   = start + m_blockSize * m_blockCount;

    if (p < start || p >= end) return false;

    // Must be aligned to a block boundary
    return ((p - start) % m_blockSize) == 0;
}

// ─────────────────────────────────────────────────────────────────
//  printStats
// ─────────────────────────────────────────────────────────────────
void MemoryAllocator::printStats() const
{
    std::cout << "\n========== Memory Allocator Stats ==========\n";
    std::cout << "Block size       : " << m_blockSize  << " bytes\n";
    std::cout << "Total blocks     : " << m_blockCount << "\n";
    std::cout << "Used blocks      : " << m_allocated  << "\n";
    std::cout << "Free blocks      : " << getFreeBlocks() << "\n";
    std::cout << "Total allocs     : " << m_totalAllocs   << "\n";
    std::cout << "Total deallocs   : " << m_totalDeallocs << "\n";
    std::cout << "Memory utilisation: "
              << (m_blockCount ? (m_allocated * 100 / m_blockCount) : 0)
              << "%\n";
    std::cout << "=============================================\n\n";
}

// ─────────────────────────────────────────────────────────────────
//  printFreeList — visualise the free list
// ─────────────────────────────────────────────────────────────────
void MemoryAllocator::printFreeList() const
{
    std::cout << "\nFree List: HEAD";
    FreeBlock* cur = m_freeList;
    int count = 0;
    while (cur) {
        std::cout << " → [" << static_cast<void*>(cur) << "]";
        cur = cur->next;
        if (++count > 20) { std::cout << " → ..."; break; }
    }
    std::cout << " → NULL\n\n";
}
