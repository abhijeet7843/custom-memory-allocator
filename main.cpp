#include "memory_allocator.h"
#include <iostream>
#include <vector>
#include <string>

// ─────────────────────────────────────────────────────────────────
//  Demo struct stored inside our custom allocator
// ─────────────────────────────────────────────────────────────────
struct Task {
    int  id;
    char name[20];
    int  priority;
};

// ─────────────────────────────────────────────────────────────────
//  Helper: print separator
// ─────────────────────────────────────────────────────────────────
void separator(const std::string& title) {
    std::cout << "\n─────────────────────────────────────\n";
    std::cout << "  " << title << "\n";
    std::cout << "─────────────────────────────────────\n";
}

int main()
{
    std::cout << "====================================\n";
    std::cout << "  Custom Fixed-Size Memory Allocator\n";
    std::cout << "  Block size : " << sizeof(Task) << " bytes\n";
    std::cout << "  Pool size  : 8 blocks\n";
    std::cout << "====================================\n\n";

    // Create pool: 8 blocks, each sizeof(Task) bytes
    MemoryAllocator allocator(sizeof(Task), 8);

    // ── Test 1: Allocate 4 blocks ──────────────────────────────
    separator("TEST 1: Allocate 4 blocks");
    std::vector<Task*> tasks;

    for (int i = 0; i < 4; ++i) {
        void* mem = allocator.allocate();          // O(1) ✅
        if (!mem) break;

        Task* t  = static_cast<Task*>(mem);
        t->id    = i + 1;
        t->priority = (i % 3) + 1;
        snprintf(t->name, sizeof(t->name), "Task_%d", i + 1);

        tasks.push_back(t);
    }

    allocator.printFreeList();
    allocator.printStats();

    // ── Test 2: Deallocate 2 blocks ───────────────────────────
    separator("TEST 2: Deallocate blocks 1 and 3");

    allocator.deallocate(tasks[0]);   // O(1) ✅
    allocator.deallocate(tasks[2]);   // O(1) ✅
    tasks[0] = nullptr;               // prevent dangling pointer
    tasks[2] = nullptr;

    allocator.printFreeList();
    allocator.printStats();

    // ── Test 3: Reuse freed blocks ────────────────────────────
    separator("TEST 3: Allocate 2 more (reuse freed blocks)");

    void* reused1 = allocator.allocate();  // gets back a freed block
    void* reused2 = allocator.allocate();

    if (reused1) {
        Task* t = static_cast<Task*>(reused1);
        t->id = 10; t->priority = 3;
        snprintf(t->name, sizeof(t->name), "Task_Reused_A");
        std::cout << "  Reused block → Task id=" << t->id
                  << " name=" << t->name << "\n";
    }
    if (reused2) {
        Task* t = static_cast<Task*>(reused2);
        t->id = 11; t->priority = 2;
        snprintf(t->name, sizeof(t->name), "Task_Reused_B");
        std::cout << "  Reused block → Task id=" << t->id
                  << " name=" << t->name << "\n";
    }

    allocator.printStats();

    // ── Test 4: Fill pool completely ──────────────────────────
    separator("TEST 4: Fill remaining free blocks");

    std::vector<void*> extra;
    void* blk = nullptr;
    while ((blk = allocator.allocate()) != nullptr)
        extra.push_back(blk);

    allocator.printStats();

    // ── Test 5: Attempt to allocate when full ─────────────────
    separator("TEST 5: Allocate from full pool (should fail)");
    void* fail = allocator.allocate();
    std::cout << "  Result: " << (fail ? "allocated (unexpected)" : "NULL — pool full ✅") << "\n";

    // ── Test 6: Deallocate all ────────────────────────────────
    separator("TEST 6: Deallocate everything");

    for (void* p : extra)     allocator.deallocate(p);
    if (reused1) allocator.deallocate(reused1);
    if (reused2) allocator.deallocate(reused2);
    for (Task* t : tasks)
        if (t) allocator.deallocate(t);

    allocator.printFreeList();
    allocator.printStats();

    std::cout << "====================================\n";
    std::cout << "  All tests completed successfully!\n";
    std::cout << "====================================\n";

    return 0;
}
