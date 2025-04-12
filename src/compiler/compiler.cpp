#include "../parser/parser.cpp"
#include "ir.cpp"

// Compiler class
class Compiler {
private:
    IR ir;

public:
    IR compile(const ASTNode& node) {
        const auto* varNode = dynamic_cast<const VariableNode*>(&node);
        if (varNode) {
            ir.addInstruction(IRInstruction::PUSH, varNode->getValue());
            ir.addInstruction(IRInstruction::STORE, varNode->getName());
        }
        return ir;
    }
};