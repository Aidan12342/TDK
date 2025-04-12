#ifndef TREK_LEXER_H
#define TREK_LEXER_H

#include <string>
#include <vector>
#include <unordered_map>

namespace Trek {

    // Enum for Token Types
    enum class TokenType {
        KEYWORD,
        IDENTIFIER,
        LITERAL,
        SYMBOL,
        COMMENT,
        WHITESPACE,
        UNKNOWN,
        END_OF_FILE
    };

    // Token Structure
    struct Token {
        TokenType type;
        std::string value;
        int line;
        int column;

        Token(TokenType type, const std::string& value, int line, int column)
            : type(type), value(value), line(line), column(column) {}
    };

    class Lexer {
    public:
        Lexer(const std::string& sourceCode);
        std::vector<Token> tokenize();

    private:
        std::string sourceCode;
        size_t currentIndex;
        int currentLine;
        int currentColumn;

        char getCurrentChar() const;
        void advance();
        void skipWhitespace();
        Token readIdentifierOrKeyword();
        Token readNumberLiteral();
        Token readSymbol();
        Token readComment();
    };

} // namespace Trek

#endif // TREK_LEXER_H