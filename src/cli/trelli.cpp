#include "../compiler/quantum_compiler.cpp"

void quantumCommand(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "Usage: trelli quantum <numQubits> <instructions...>\n";
        return;
    }

    int numQubits = std::stoi(args[0]);
    std::vector<std::string> instructions(args.begin() + 1, args.end());

    QuantumCompiler compiler;
    QuantumSimulator* qsim = compiler.compileAndRun(instructions, numQubits);

    std::cout << "Final quantum state:\n";
    qsim->printState();

    delete qsim;
}

// Register the new command
registerCommand("quantum", quantumCommand);