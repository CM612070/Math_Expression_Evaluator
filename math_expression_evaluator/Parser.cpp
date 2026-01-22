#include <stdexcept>
#include <cmath>

#include "parser.hpp"
#include "lexer.hpp"


Parser::Parser(Lexer& lexer) : lexer(lexer) {
    // Initialize precedence
    precedence[TokenType::PLUS] = 1;
    precedence[TokenType::MINUS] = 1;
    precedence[TokenType::MULTIPLY] = 2;
    precedence[TokenType::DIVIDE] = 2;
    precedence[TokenType::POWER] = 3;
    
    // Initialize prefix parse functions
    prefixParseFns[TokenType::NUMBER] = &Parser::parseNumber;
    prefixParseFns[TokenType::MINUS] = &Parser::parsePrefix; // Unary minus
    prefixParseFns[TokenType::LPAREN] = &Parser::parseGroup;
    
    // Initialize infix parse functions
    infixParseFns[TokenType::PLUS] = &Parser::parseBinary;
    infixParseFns[TokenType::MINUS] = &Parser::parseBinary;
    infixParseFns[TokenType::MULTIPLY] = &Parser::parseBinary;
    infixParseFns[TokenType::DIVIDE] = &Parser::parseBinary;
    infixParseFns[TokenType::POWER] = &Parser::parseBinary;
    
    advance(); // Load first token
}

void Parser::advance() {
    currentToken = lexer.nextToken();
}

Token Parser::expect(TokenType type) {
    if (currentToken.type != type) {
        throw std::runtime_error("Unexpected token");
    }
    Token token = currentToken;
    advance();
    return token;
}

int Parser::getPrecedence() const {
    auto it = precedence.find(currentToken.type);
    return it != precedence.end() ? it->second : 0;
}

std::unique_ptr<Expression> Parser::parse() {
    return parseExpression();
}

std::unique_ptr<Expression> Parser::parseExpression(int prec) {
    auto prefixIt = prefixParseFns.find(currentToken.type);
    if (prefixIt == prefixParseFns.end()) {
        throw std::runtime_error("No prefix parse function for token");
    }
    
    auto left = (this->*(prefixIt->second))();
    
    while (prec < getPrecedence()) {
        auto infixIt = infixParseFns.find(currentToken.type);
        if (infixIt == infixParseFns.end()) break;
        
        left = (this->*(infixIt->second))(std::move(left));
    }
    
    return left;
}

std::unique_ptr<Expression> Parser::parseNumber() {
    Token token = expect(TokenType::NUMBER);
    return std::make_unique<NumberExpr>(token.numValue);
}

std::unique_ptr<Expression> Parser::parsePrefix() {
    Token token = expect(TokenType::MINUS);
    auto expr = parseExpression(4); // High precedence for unary operators
    return std::make_unique<UnaryExpr>(TokenType::UMINUS, std::move(expr));
}

std::unique_ptr<Expression> Parser::parseGroup() {
    expect(TokenType::LPAREN);
    auto expr = parseExpression();
    expect(TokenType::RPAREN);
    return expr;
}

std::unique_ptr<Expression> Parser::parseBinary(std::unique_ptr<Expression> left) {
    Token op = currentToken;
    advance();
    
    int currentPrec = precedence[op.type];
    
    // Right-associative pow operator so minus instead of plus
    if (op.type == TokenType::POWER) {
        currentPrec--;
    }
    
    auto right = parseExpression(currentPrec);
    return std::make_unique<BinaryExpr>(op.type, std::move(left), std::move(right));
}

// Evaluation stuff 

std::variant<int, double> BinaryExpr::evaluate() const {
    auto leftVal = left->evaluate();
    auto rightVal = right->evaluate();
    
    // Helper funct to convert to double if either operand is double
    auto getAsDouble = [](const auto& val1, const auto& val2) {
        double d1 = std::holds_alternative<double>(val1) ? std::get<double>(val1) : std::get<int>(val1);
        double d2 = std::holds_alternative<double>(val2) ? std::get<double>(val2) : std::get<int>(val2);
        return std::make_pair(d1, d2);
    };
    
    // takes the operator and directly translates it
    switch (op) {
        case TokenType::PLUS: {
            if (std::holds_alternative<int>(leftVal) && std::holds_alternative<int>(rightVal)) {
                return std::get<int>(leftVal) + std::get<int>(rightVal);
            } else {
                auto [d1, d2] = getAsDouble(leftVal, rightVal);
                return d1 + d2;
            }
        }
        case TokenType::MINUS: {
            if (std::holds_alternative<int>(leftVal) && std::holds_alternative<int>(rightVal)) {
                return std::get<int>(leftVal) - std::get<int>(rightVal);
            } else {
                auto [d1, d2] = getAsDouble(leftVal, rightVal);
                return d1 - d2;
            }
        }
        case TokenType::MULTIPLY: {
            if (std::holds_alternative<int>(leftVal) && std::holds_alternative<int>(rightVal)) {
                return std::get<int>(leftVal) * std::get<int>(rightVal);
            } else {
                auto [d1, d2] = getAsDouble(leftVal, rightVal);
                return d1 * d2;
            }
        }
        case TokenType::DIVIDE: {
            auto [d1, d2] = getAsDouble(leftVal, rightVal);
            if (d2 == 0) throw std::runtime_error("Division by zero");
            return d1 / d2;
        }
        case TokenType::POWER: {
            auto [d1, d2] = getAsDouble(leftVal, rightVal);
            return std::pow(d1, d2);
        }
        default:
            throw std::runtime_error("Unknown binary operator");
    }
}

std::variant<int, double> UnaryExpr::evaluate() const {
    auto val = expr->evaluate();
    
    if (op == TokenType::UMINUS) {
        if (std::holds_alternative<int>(val)) {
            return -std::get<int>(val);
        } else {
            return -std::get<double>(val);
        }
    }
    
    throw std::runtime_error("Unknown unary operator");
}