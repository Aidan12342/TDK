#include <iostream>
#include <vector>
#include <string>

// Enumeration for IR instructions
enum class IRInstruction {
    PUSH,         // Push a value onto the stack
    ADD,          // Add top two stack values
    SUB,          // Subtract top two stack values
    MUL,          // Multiply top two stack values
    DIV,          // Divide top two stack values
    JMP,          // Unconditional jump
    JMP_IF_FALSE, // Conditional jump
    CALL,         // Call function
    RET,          // Return from function
    PRINT         // Print the top of the stack
};

// Structure for holding IR instructions
struct IRInstructionData {
    IRInstruction opcode;
    std::string operand;

    IRInstructionData(IRInstruction op, const std::string& opnd = "")
        : opcode(op), operand(opnd) {}
};

// Class representing a list of IR instructions
class IR {
private:
    std::vector<IRInstructionData> instructions;

public:
    // Add an instruction to the IR
    void addInstruction(IRInstruction opcode, const std::string& operand = "") {
        instructions.emplace_back(opcode, operand);
    }

    // Retrieve all instructions
    const std::vector<IRInstructionData>& getInstructions() const {
        return instructions;
    }

    // Print the IR for debugging
    void print() const {
        for (const auto& instr : instructions) {
            std::cout << "Opcode: " << static_cast<int>(instr.opcode)
                      << ", Operand: " << instr.operand << std::endl;
        }
    }
};