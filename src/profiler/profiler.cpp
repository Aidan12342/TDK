#include <iostream>
#include <chrono>
#include "../vm/vm.cpp"

class Profiler {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::chrono::time_point<std::chrono::high_resolution_clock> endTime;

public:
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
    }

    void stop() {
        endTime = std::chrono::high_resolution_clock::now();
    }

    void report() const {
        double duration = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        std::cout << "Execution time: " << duration << " ms\n";
    }

    void profile(VirtualMachine& vm, const IR& ir) {
        start();
        vm.execute(ir);
        stop();
        report();
    }
};