#include <cctype>
#include <variant>
#include <stdexcept>

#include "lexer.hpp"


Lexer::Lexer(const std::string&  expression): expression(expression){}

Token Lexer::nextToken(){
    skipWhitespace();
    start=curr;

if(isEnd()){return Token(TokenType::EOI,"");}

char i=advance();

if(std::isdigit(i)){return number();}
//var is closer to num

switch(i){
    case '+': 
        return Token(TokenType::PLUS,"+");
    case '-': 
        return Token(TokenType::MINUS,"-");
    case '*':
        return Token(TokenType::MULTIPLY,"*");
    case '/':
        return Token(TokenType::DIVIDE,"/");
    case '^':
        return Token(TokenType::POWER,"^");
    case '(':
        return Token(TokenType::LPAREN,"(");
    case ')':
        return Token(TokenType::RPAREN,")");
    default:
        return Token(TokenType::INVALID,"");
}

}

char Lexer::advance(){ return expression[curr++];}

char Lexer::peek(){return isEnd()? '\0':expression[curr];}

bool Lexer::isEnd(){return curr>=expression.length();}

bool Lexer::match(char t){
    if(isEnd()||expression[curr]!=t){return false;}
    curr++;
    return true;
}

Token Lexer::number(){
    bool deci=false;
    while(std::isdigit(peek())||peek()=='.'){
        if(peek()=='.'){deci=true;}
        advance();
        }
    std::string sNum=expression.substr(start,curr-start);
    std::variant<int,double> value;

    try{
        if(deci){
            value=std::stod(sNum);
        }else{
            value=std::stoi(sNum);
        }
    }
    catch(const std::out_of_range& e){
        value=std::stod(sNum);
    }

    return Token(TokenType::NUMBER,sNum,value);


}

void Lexer::skipWhitespace() {
    while (std::isspace(peek())) {
        advance();
    }
}

Lexer::~Lexer(){}