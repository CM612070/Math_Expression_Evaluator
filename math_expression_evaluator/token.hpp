#pragma once

#include <string>
#include <variant>

/*
token.hpp

defines the units/elements found in an expression.

each element becomes a token that contain the information about:
 what type it is 
 its representation (eg "+","-","5" )
 the value it holds 

we use variant as numbers only need to be represented as an int or double so that what it does.


*/





// all the logical operator and the come after this assignment too keep it to a nonsybolic expression evaluator
enum class TokenType{
    NUMBER,// int or double
    PLUS, // +
    MINUS,// -
    UMINUS,// - too but its special* 
    MULTIPLY,// *
    DIVIDE,// /
    POWER, // ^
    //MOD // %
    LPAREN, // (
    RPAREN, // )
    INVALID, // #?
    EOI //  \0

};

struct Token{
    TokenType type;
    std::string element;

    // i use variant because we only really need these two
    // need to expand this to bool and maybe complex later 
    std::variant<int,double> numValue;


    //default constructor 
    Token() : type(TokenType::EOI), element(""), numValue(0) {}

    // primary constructor
    Token(TokenType t,const std::string& l,std::variant<int,double> num={} )
        :type(t),element(l),numValue(num){}

    
};
