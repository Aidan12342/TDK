#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <random>

using Complex = std::complex<double>;

class QuantumSimulator {
private:
    std::vector<Complex> state; // Quantum state amplitudes
    int numQubits;

    // Helper function for indexing
    int index(int qubit, int bit) const {
        return (bit << qubit);
    }

public:
    QuantumSimulator(int n) : numQubits(n) {
        int size = 1 << n; // 2^n possible states
        state.resize(size, Complex(0.0, 0.0));
        state[0] = Complex(1.0, 0.0); // Start in |0...0> state
    }

    // Apply a Hadamard gate to a single qubit
    void applyHadamard(int qubit) {
        int size = 1 << numQubits;
        for (int i = 0; i < size; i += (1 << (qubit + 1))) {
            for (int j = 0; j < (1 << qubit); ++j) {
                int idx1 = i + j;
                int idx2 = i + j + (1 << qubit);

                Complex temp = state[idx1];
                state[idx1] = (state[idx1] + state[idx2]) / sqrt(2);
                state[idx2] = (temp - state[idx2]) / sqrt(2);
            }
        }
    }

    // Apply a Pauli-X gate (quantum NOT) to a single qubit
    void applyPauliX(int qubit) {
        int size = 1 << numQubits;
        for (int i = 0; i < size; i += (1 << (qubit + 1))) {
            for (int j = 0; j < (1 << qubit); ++j) {
                int idx1 = i + j;
                int idx2 = i + j + (1 << qubit);

                std::swap(state[idx1], state[idx2]);
            }
        }
    }

    // Measure a single qubit and collapse the state
    int measure(int qubit) {
        int size = 1 << numQubits;
        double probability0 = 0.0;

        for (int i = 0; i < size; ++i) {
            if ((i & (1 << qubit)) == 0) { // If qubit is 0 in this state
                probability0 += std::norm(state[i]);
            }
        }

        // Generate a random number to determine the result
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.0, 1.0);

        int result = dis(gen) < probability0 ? 0 : 1;

        // Collapse the state
        for (int i = 0; i < size; ++i) {
            if (((i & (1 << qubit)) == 0) != (result == 0)) {
                state[i] = Complex(0.0, 0.0);
            }
        }

        // Normalize the state
        double norm = 0.0;
        for (const auto& amp : state) {
            norm += std::norm(amp);
        }
        norm = sqrt(norm);
        for (auto& amp : state) {
            amp /= norm;
        }

        return result;
    }

    // Print the quantum state
    void printState() const {
        for (size_t i = 0; i < state.size(); ++i) {
            if (std::norm(state[i]) > 1e-6) { // Ignore near-zero amplitudes
                std::cout << "|";
                for (int j = numQubits - 1; j >= 0; --j) {
                    std::cout << ((i >> j) & 1);
                }
                std::cout << "> : " << state[i] << "\n";
            }
        }
    }
};

// Example usage
int main() {
    QuantumSimulator qsim(2); // 2 qubits

    qsim.applyHadamard(0);   // Apply Hadamard to qubit 0
    qsim.applyPauliX(1);     // Apply Pauli-X to qubit 1

    qsim.printState();       // Print the quantum state

    int result = qsim.measure(0); // Measure qubit 0
    std::cout << "Measurement result: " << result << "\n";

    qsim.printState();       // Print the collapsed state

    return 0;
}