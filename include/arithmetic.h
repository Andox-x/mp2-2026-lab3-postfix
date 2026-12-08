// объявление функций и классов для вычисления арифметических выражений
#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include "stack.h"

class TPostfixError : public std::invalid_argument {
public:
    size_t pos;
    TPostfixError(const std::string& msg, size_t p)
        : std::invalid_argument(msg), pos(p) {}
};


struct TLexeme {
    std::string lexeme;
    size_t pos;
};

class TPostfix {
private:
    std::string infix;
    std::map<char, double> vars;

    std::vector<TLexeme> infLex;
    std::vector<TLexeme> postLex;

    void SplitToLexemes();
    void ConvertToPostfix();

    bool isOperator(const std::string& s) const;
    int  getPriority(const std::string& op) const;
    bool isVariable(const std::string& s) const;
    bool isNumber(const std::string& s) const;

public:
    TPostfix(const std::string& expr, const std::map<char, double>& vars);
    TPostfix() : infix("") {}

    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const;

    double Calculate();
};

#endif