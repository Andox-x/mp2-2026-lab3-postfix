// объявление функций и классов для вычисления арифметических выражений
#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include "stack.h"

class TArithmeticError : public std::invalid_argument {
public:
    size_t pos;
    TArithmeticError(const std::string& msg, size_t p)
        : std::invalid_argument(msg), pos(p) {}
};


struct TLexeme {
    std::string lexeme;
    size_t pos;
};

class TArithmetic {
private:
    std::string infix;
    std::map<std::string, int> priority;

    std::vector<TLexeme> infLex;
    std::vector<TLexeme> postLex;

    void Parse();
    void ToPostfix();

    bool isFunction(const std::string& s) const;
    bool isOperator(const std::string& s) const;
    bool isVariable(const std::string& s) const;
    bool isNumber(const std::string& s) const;
    bool Automaton(const std::string& s, size_t& i, std::string& o) const;

public:
    TArithmetic(const std::string& infx);
    TArithmetic() : infix("") {}

    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const;

    double Calculate(const std::map<char, double>& vars);
};

#endif