#include <iostream>
#include <vector>
#include <unordered_map>
#include "../memory/memory_manager.cpp"

class VirtualMachine {
private:
    std::vector<int> stack;                    // Stack for execution
    std::unordered_map<std::string, int> vars; // Variable storage
    MemoryManager memoryManager;               // Memory manager instance

public:
    VirtualMachine() : memoryManager() {}

    // Execute IR instructions
    void execute(const IR& ir) {
        for (const auto& instr : ir.getInstructions()) {
            switch (instr.opcode) {
            case IRInstruction::PUSH: {
                int value = std::stoi(instr.operand);
                stack.push_back(value);
                break;
            }
            case IRInstruction::STORE: {
                std::string varName = instr.operand;
                int value = stack.back();
                stack.pop_back();
                vars[varName] = value;
                break;
            }
            case IRInstruction::ALLOCATE: {
                size_t size = std::stoi(instr.operand);
                void* ptr = memoryManager.allocate(size);
                stack.push_back(reinterpret_cast<intptr_t>(ptr)); // Store memory address on the stack
                break;
            }
            case IRInstruction::DEALLOCATE: {
                void* ptr = reinterpret_cast<void*>(stack.back());
                stack.pop_back();
                memoryManager.deallocate(ptr);
                break;
            }
            case IRInstruction::PRINT: {
                std::cout << stack.back() << std::endl;
                stack.pop_back();
                break;
            }
            default:
                throw std::runtime_error("Unknown instruction!");
            }
        }
    }

    // Get memory usage
    void reportMemoryUsage() const {
        std::cout << "Total memory usage: " << memoryManager.memoryUsage() << " bytes\n";
    }
};