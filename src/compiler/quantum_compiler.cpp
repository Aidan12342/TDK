#include "../quantum/quantum_simulator.cpp"

class QuantumCompiler {
public:
    QuantumSimulator* compileAndRun(const std::vector<std::string>& instructions, int numQubits) {
        QuantumSimulator* qsim = new QuantumSimulator(numQubits);

        for (const auto& instr : instructions) {
            if (instr == "HADAMARD 0") {
                qsim->applyHadamard(0);
            } else if (instr == "PAULI_X 1") {
                qsim->applyPauliX(1);
            } else if (instr == "MEASURE 0") {
                int result = qsim->measure(0);
                std::cout << "Measurement result: " << result << "\n";
            }
        }

        return qsim;
    }
};