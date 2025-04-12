#include "lexer/lexer.cpp"
#include "parser/parser.cpp"
#include "compiler/compiler.cpp"
#include "vm/vm.cpp"

int main() {
    std::string code = "int x = 42;";

    // Lexing
    Lexer lexer(code);
    lexer.tokenize();

    // Parsing
    Parser parser(lexer.getTokens());
    auto ast = parser.parse();

    // Compilation
    Compiler compiler;
    IR ir = compiler.compile(*ast);

    // Execution
    VirtualMachine vm;
    vm.execute(ir);

    return 0;
}