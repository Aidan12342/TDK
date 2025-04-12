#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <sstream>

class NaturalLanguageParser {
private:
    // Mapping of templates to IR instructions
    std::unordered_map<std::string, std::string> commandTemplates;

public:
    NaturalLanguageParser() {
        // Initialize templates
        commandTemplates["print {value}"] = "PRINT {value}";
        commandTemplates["add {value1} and {value2}"] = "PUSH {value1}\nPUSH {value2}\nADD";
        commandTemplates["loop {times} times {commands}"] = "PUSH {times}\nLOOP_START\n{commands}\nLOOP_END";
    }

    // Parse user input and generate IR
    std::string parse(const std::string& input) {
        for (const auto& [templateStr, irTemplate] : commandTemplates) {
            size_t pos1 = templateStr.find("{");
            size_t pos2 = templateStr.find("}");
            if (pos1 != std::string::npos && pos2 != std::string::npos) {
                std::string placeholder = templateStr.substr(pos1 + 1, pos2 - pos1 - 1);
                std::string prefix = templateStr.substr(0, pos1);
                std::string suffix = templateStr.substr(pos2 + 1);

                if (input.find(prefix) == 0 && input.find(suffix) != std::string::npos) {
                    std::string value = input.substr(pos1 + prefix.size(), input.size() - prefix.size() - suffix.size());
                    std::stringstream ir;
                    ir << irTemplate;
                    size_t varPos = ir.str().find("{" + placeholder + "}");
                    ir.str().replace(varPos, placeholder.size(), value);
                    return ir.str();
                }
            }
        }
        return "ERROR: Unable to parse input.";
    }
};

// Example usage
int main() {
    NaturalLanguageParser nlp;

    // Examples
    std::string ir1 = nlp.parse("print Hello World");
    std::cout << "Generated IR: \n" << ir1 << "\n";

    std::string ir2 = nlp.parse("add 5 and 10");
    std::cout << "Generated IR: \n" << ir2 << "\n";

    std::string ir3 = nlp.parse("loop 3 times print Hello");
    std::cout << "Generated IR: \n" << ir3 << "\n";

    return 0;
}