#include <iostream>
#include <vector>
#include <memory>
#include "../lexer/lexer.cpp"

// Base class for AST nodes
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
};

// Variable declaration node
class VariableNode : public ASTNode {
private:
    std::string name;
    std::string value;

public:
    VariableNode(const std::string& n, const std::string& v) : name(n), value(v) {}

    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Variable: " << name << " = " << value << "\n";
    }

    const std::string& getName() const { return name; }
    const std::string& getValue() const { return value; }
};

// Parser class
class Parser {
private:
    std::vector<Token> tokens;
    size_t currentTokenIndex = 0;

    Token currentToken() const {
        return tokens[currentTokenIndex];
    }

    Token nextToken() {
        return tokens[++currentTokenIndex];
    }

    bool matchToken(TokenType type, const std::string& value = "") {
        if (currentToken().type == type && (value.empty() || currentToken().value == value)) {
            nextToken();
            return true;
        }
        return false;
    }

    std::unique_ptr<VariableNode> parseVariable() {
        if (!matchToken(TokenType::Keyword, "int")) {
            throw std::runtime_error("Expected 'int' keyword");
        }

        Token varName = currentToken();
        if (varName.type != TokenType::Identifier) {
            throw std::runtime_error("Expected variable name");
        }
        nextToken();

        if (!matchToken(TokenType::Operator, "=")) {
            throw std::runtime_error("Expected '='");
        }

        Token value = currentToken();
        if (value.type != TokenType::Literal) {
            throw std::runtime_error("Expected literal value");
        }
        nextToken();

        if (!matchToken(TokenType::Delimiter, ";")) {
            throw std::runtime_error("Expected ';'");
        }

        return std::make_unique<VariableNode>(varName.value, value.value);
    }

public:
    Parser(const std::vector<Token>& tokenStream) : tokens(tokenStream) {}

    std::unique_ptr<ASTNode> parse() {
        return parseVariable(); // For now, just parse a single variable
    }
};