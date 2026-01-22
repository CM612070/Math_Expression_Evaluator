#pragma once

#include <string>

#include "token.hpp"


class Lexer{
    public:
        explicit Lexer(const std::string&  expression);
        Token nextToken();
        ~Lexer();
        
    private:
        std::string expression;
        int start=0;
        int curr=0;

        char advance();
        char peek();
        bool isEnd();
        bool match(char t);

        Token number();
        void skipWhitespace();
    

};

