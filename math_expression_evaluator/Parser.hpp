#pragma once

#include <memory>
#include <vector>
#include <unordered_map>

#include "token.hpp"

class Lexer;

class Expression {
public:
    virtual ~Expression() = default;
    virtual std::variant<int, double> evaluate() const = 0;
};

class NumberExpr : public Expression {
    std::variant<int, double> value;
public:
    NumberExpr(std::variant<int, double> val) : value(val) {}
    std::variant<int, double> evaluate() const override { return value; }
};

class BinaryExpr : public Expression {
    TokenType op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
public:
    BinaryExpr(TokenType op, std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : op(op), left(std::move(left)), right(std::move(right)) {}
    
    std::variant<int, double> evaluate() const override;
};

class UnaryExpr : public Expression {
    TokenType op;
    std::unique_ptr<Expression> expr;
public:
    UnaryExpr(TokenType op, std::unique_ptr<Expression> expr)
        : op(op), expr(std::move(expr)) {}
    
    std::variant<int, double> evaluate() const override;
};

class Parser {
public:
    explicit Parser(Lexer& lexer);
    std::unique_ptr<Expression> parse();
    
private:
    Lexer& lexer;
    Token currentToken;
    
    using PrefixParseFn = std::unique_ptr<Expression> (Parser::*)();
    using InfixParseFn = std::unique_ptr<Expression> (Parser::*)(std::unique_ptr<Expression>);
    
    std::unordered_map<TokenType, PrefixParseFn> prefixParseFns;
    std::unordered_map<TokenType, InfixParseFn> infixParseFns;
    std::unordered_map<TokenType, int> precedence;
    
    void advance();
    Token expect(TokenType type);
    int getPrecedence() const;
    
    std::unique_ptr<Expression> parseExpression(int precedence = 0);
    
    // Prefix parse functions
    std::unique_ptr<Expression> parseNumber();
    std::unique_ptr<Expression> parsePrefix();
    std::unique_ptr<Expression> parseGroup();
    
    // Infix parse functions
    std::unique_ptr<Expression> parseBinary(std::unique_ptr<Expression> left);
};