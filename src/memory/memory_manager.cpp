#include <iostream>
#include <unordered_map>
#include <memory>

class MemoryManager {
private:
    std::unordered_map<void*, size_t> allocations;

public:
    // Allocate memory
    void* allocate(size_t size) {
        void* ptr = malloc(size);
        if (ptr) {
            allocations[ptr] = size;
            std::cout << "Allocated " << size << " bytes at " << ptr << "\n";
        }
        return ptr;
    }

    // Free memory
    void deallocate(void* ptr) {
        if (allocations.find(ptr) != allocations.end()) {
            size_t size = allocations[ptr];
            allocations.erase(ptr);
            free(ptr);
            std::cout << "Deallocated " << size << " bytes from " << ptr << "\n";
        }
    }

    // Garbage collection (stub for now)
    void garbageCollect() {
        std::cout << "Garbage collection triggered.\n";
        // Implement mark-and-sweep or reference counting here
    }

    // Get memory usage
    size_t memoryUsage() const {
        size_t total = 0;
        for (const auto& alloc : allocations) {
            total += alloc.second;
        }
        return total;
    }
};

// Example usage
int main() {
    MemoryManager memManager;

    void* ptr1 = memManager.allocate(128);
    void* ptr2 = memManager.allocate(256);
    
    std::cout << "Total memory usage: " << memManager.memoryUsage() << " bytes\n";

    memManager.deallocate(ptr1);
    memManager.deallocate(ptr2);

    std::cout << "Total memory usage after deallocation: " << memManager.memoryUsage() << " bytes\n";

    return 0;
}