#include <iostream>
#include <unordered_map>
#include "../vm/vm.cpp"

class Debugger {
private:
    std::unordered_map<int, std::string> breakpoints;

public:
    void addBreakpoint(int line, const std::string& file) {
        breakpoints[line] = file;
        std::cout << "Breakpoint set at " << file << ":" << line << "\n";
    }

    void inspectVariables(const std::unordered_map<std::string, int>& vars) const {
        std::cout << "Variables:\n";
        for (const auto& var : vars) {
            std::cout << var.first << " = " << var.second << "\n";
        }
    }

    bool hasBreakpoint(int line) const {
        return breakpoints.find(line) != breakpoints.end();
    }

    void debug(VirtualMachine& vm, const IR& ir) {
        std::cout << "Starting debugger...\n";
        for (size_t i = 0; i < ir.getInstructions().size(); ++i) {
            if (hasBreakpoint(i)) {
                std::cout << "Breakpoint hit at instruction " << i << "\n";
                inspectVariables(vm.vars); // Example of inspecting variables
                std::string command;
                do {
                    std::cout << "(debugger) ";
                    std::getline(std::cin, command);
                } while (command != "continue");
            }
            vm.execute(ir); // Execute the instruction
        }
    }
};