#include <iostream>
#include <vector>
#include <string>
#include <cctype>

// Token types
enum class TokenType {
    Keyword,
    Identifier,
    Operator,
    Literal,
    Delimiter,
    EndOfFile
};

// Token structure
struct Token {
    TokenType type;
    std::string value;
    int line, column;

    Token(TokenType t, const std::string& v, int l, int c) 
        : type(t), value(v), line(l), column(c) {}
};

// Lexer class
class Lexer {
private:
    std::string source;
    std::vector<Token> tokens;
    int pos = 0, line = 1, col = 1;

    char currentChar() const {
        return pos < source.size() ? source[pos] : '\0';
    }

    void advance() {
        if (currentChar() == '\n') {
            ++line;
            col = 1;
        } else {
            ++col;
        }
        ++pos;
    }

    void addToken(TokenType type, const std::string& value) {
        tokens.emplace_back(type, value, line, col);
    }

    void skipWhitespace() {
        while (std::isspace(currentChar())) advance();
    }

    void parseIdentifierOrKeyword() {
        std::string value;
        while (std::isalnum(currentChar()) || currentChar() == '_') {
            value += currentChar();
            advance();
        }
        if (value == "if" || value == "else" || value == "while" || value == "for" || value == "int" || value == "print") {
            addToken(TokenType::Keyword, value);
        } else {
            addToken(TokenType::Identifier, value);
        }
    }

    void parseNumber() {
        std::string value;
        while (std::isdigit(currentChar())) {
            value += currentChar();
            advance();
        }
        addToken(TokenType::Literal, value);
    }

public:
    Lexer(const std::string& src) : source(src) {}

    void tokenize() {
        while (currentChar() != '\0') {
            skipWhitespace();
            if (std::isalpha(currentChar())) {
                parseIdentifierOrKeyword();
            } else if (std::isdigit(currentChar())) {
                parseNumber();
            } else if (currentChar() == '+') {
                addToken(TokenType::Operator, "+");
                advance();
            } else if (currentChar() == '-') {
                addToken(TokenType::Operator, "-");
                advance();
            } else if (currentChar() == '*') {
                addToken(TokenType::Operator, "*");
                advance();
            } else if (currentChar() == '/') {
                addToken(TokenType::Operator, "/");
                advance();
            } else if (currentChar() == '(' || currentChar() == ')' || currentChar() == '{' || currentChar() == '}' || currentChar() == ';') {
                addToken(TokenType::Delimiter, std::string(1, currentChar()));
                advance();
            } else {
                throw std::runtime_error("Unexpected character: " + std::string(1, currentChar()));
            }
        }
        addToken(TokenType::EndOfFile, "");
    }

    const std::vector<Token>& getTokens() const {
        return tokens;
    }
};