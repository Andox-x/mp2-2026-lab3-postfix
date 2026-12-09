// тесты для вычисления арифметических выражений
#include <map>
#include <stdexcept>
#include "arithmetic.h"
#include <gtest.h>

//Разрешены только переменные x, y, z 

void ExpectArithmeticError(const std::string& expr, size_t expPos) {
    try {
        std::map<char, double> vars;
        TArithmetic p(expr);
        p.Calculate(vars);
        FAIL() << "Expected TArithmeticError";
    }
    catch (const TArithmeticError& e) {
        EXPECT_EQ(e.pos, expPos) << "Wrong position of error";
    }
    catch (...) {
        FAIL() << "Thrown exception another type";
    }
}

TEST(TArithmetic, SimpleArithmetic) {
    std::map<char, double> vars;
    TArithmetic p("2 + 3 * 4");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 14.0);
    EXPECT_EQ(p.GetInfix(), "2 + 3 * 4");
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
}

TEST(TArithmetic, WithVariables) {
    std::map<char, double> vars = { {'x', 2.0}, {'y', 3.0}, {'z', 4.0} };
    TArithmetic p("x + y * z");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 14.0);
    EXPECT_EQ(p.GetPostfix(), "x y z * +");
}

TEST(TArithmetic, Parentheses) {
    std::map<char, double> vars;
    TArithmetic p("(2 + 3) * 4");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 20.0);
    EXPECT_EQ(p.GetPostfix(), "2 3 + 4 *");
}

TEST(TArithmetic, UnaryMinus) {
    std::map<char, double> vars = { {'x', 5.0} };
    TArithmetic p("-x + 10");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 5.0);
    EXPECT_EQ(p.GetPostfix(), "x ~ 10 +");
}

TEST(TArithmetic, UnaryMinusInsideParentheses) {
    std::map<char, double> vars;
    TArithmetic p("2 * (-3)");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), -6.0);
    EXPECT_EQ(p.GetPostfix(), "2 3 ~ *");
}

TEST(TArithmetic, DecimalNumbers) {
    std::map<char, double> vars;
    TArithmetic p("10.5 - 0.5");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 10.0);
    EXPECT_EQ(p.GetPostfix(), "10.5 0.5 -");
}

TEST(TArithmetic, DivisionAndMultiplication) {
    std::map<char, double> vars;
    TArithmetic p("10 / 2 * 3");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 15.0);
    EXPECT_EQ(p.GetPostfix(), "10 2 / 3 *");
}

TEST(TArithmetic, AllVariables) {
    std::map<char, double> vars = { {'x', 1.0}, {'y', 2.0}, {'z', 3.0} };
    TArithmetic p("x + y + z");

    EXPECT_DOUBLE_EQ(p.Calculate(vars), 6.0);
    EXPECT_EQ(p.GetPostfix(), "x y + z +");
}

TEST(TArithmetic, Error_UnknownVariable) {
    ExpectArithmeticError("x + w", 4);
}

TEST(TArithmetic, Error_UnbalancedParentheses_Close) {
    ExpectArithmeticError("2 + 3)", 5);
}

TEST(TArithmetic, Error_UnbalancedParentheses_Open) {
    ExpectArithmeticError("(2 + 3", 0);
}

TEST(TArithmetic, Error_InvalidCharacter) {
    ExpectArithmeticError("2 + @", 4);
}

TEST(TArithmetic, Error_UnknownFunction) {
    ExpectArithmeticError("abc(5)", 0); 
}

TEST(TArithmetic, Error_DivisionByZero) {
    ExpectArithmeticError("5 / 0", 2);
}

TEST(TArithmetic, Error_MissingOperand) {
    ExpectArithmeticError("5 +", 2);
}

TEST(TArithmetic, Error_EmptyExpression) {
    ExpectArithmeticError("", 0);
}

TEST(TArithmetic, Error_MoreOperatorsThanOperands) {
    ExpectArithmeticError("5 + 3 +", 6);
}

TEST(TArithmetic, Error_MoreOperandsThanOperators) {
    ExpectArithmeticError("5 + 3 4", 6);
}

TEST(TArithmetic, MathFunctions) {
    std::map<char, double> vars;
    
    TArithmetic p1("sin(0)");
    EXPECT_DOUBLE_EQ(p1.Calculate(vars), 0.0);
    EXPECT_EQ(p1.GetPostfix(), "0 sin");

    TArithmetic p2("cos(0)");
    EXPECT_DOUBLE_EQ(p2.Calculate(vars), 1.0);
    
    TArithmetic p3("tg(0)");
    EXPECT_DOUBLE_EQ(p3.Calculate(vars), 0.0);
    
    TArithmetic p4("2 + sin(0)");
    EXPECT_DOUBLE_EQ(p4.Calculate(vars), 2.0);
}