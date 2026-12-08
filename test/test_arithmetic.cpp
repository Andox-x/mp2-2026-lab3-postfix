// тесты для вычисления арифметических выражений
#include <map>
#include <stdexcept>
#include "arithmetic.h"
#include <gtest.h>

//Разрешены только переменные x, y, z 

void ExpectPostfixError(TPostfix& p, size_t expPos) {
    try {
        p.Calculate();
        FAIL() << "Expected TPostfixError";
    }
    catch (const TPostfixError& e) {
        EXPECT_EQ(e.pos, expPos) << "Wrong position of error";
    }
    catch (...) {
        FAIL() << "Thrown exception another type";
    }
}

TEST(TPostfix, SimpleArithmetic) {
    std::map<char, double> vars;
    TPostfix p("2 + 3 * 4", vars);

    EXPECT_EQ(p.Calculate(), 14.0);
    EXPECT_EQ(p.GetInfix(), "2 + 3 * 4");
    EXPECT_EQ(p.GetPostfix(), "2 3 4 * +");
}

TEST(TPostfix, WithVariables) {
    std::map<char, double> vars = { {'x', 2.0}, {'y', 3.0}, {'z', 4.0} };
    TPostfix p("x + y * z", vars);

    EXPECT_EQ(p.Calculate(), 14.0);
    EXPECT_EQ(p.GetPostfix(), "x y z * +");
}

TEST(TPostfix, Parentheses) {
    std::map<char, double> vars;
    TPostfix p("(2 + 3) * 4", vars);

    EXPECT_EQ(p.Calculate(), 20.0);
    EXPECT_EQ(p.GetPostfix(), "2 3 + 4 *");
}

TEST(TPostfix, UnaryMinus) {
    std::map<char, double> vars = { {'x', 5.0} };
    
    TPostfix p("-x + 10", vars);

    EXPECT_EQ(p.Calculate(), 5.0);
    EXPECT_EQ(p.GetPostfix(), "x ~ 10 +");
}

TEST(TPostfix, UnaryMinusInsideParentheses) {
    std::map<char, double> vars;
    
    TPostfix p("2 * (-3)", vars);

    EXPECT_EQ(p.Calculate(), -6.0);
    EXPECT_EQ(p.GetPostfix(), "2 3 ~ *");
}

TEST(TPostfix, DecimalNumbers) {
    std::map<char, double> vars;
    TPostfix p("10.5 - 0.5", vars);

    EXPECT_EQ(p.Calculate(), 10.0);
    EXPECT_EQ(p.GetPostfix(), "10.5 0.5 -");
}

TEST(TPostfix, DivisionAndMultiplication) {
    std::map<char, double> vars;
    TPostfix p("10 / 2 * 3", vars);

    EXPECT_EQ(p.Calculate(), 15.0);
    EXPECT_EQ(p.GetPostfix(), "10 2 / 3 *");
}

TEST(TPostfix, AllVariables) {
    std::map<char, double> vars = { {'x', 1.0}, {'y', 2.0}, {'z', 3.0} };
    TPostfix p("x + y + z", vars);

    EXPECT_EQ(p.Calculate(), 6.0);
    EXPECT_EQ(p.GetPostfix(), "x y z + +");
}

TEST(TPostfix, Error_UnknownVariable) {
    std::map<char, double> vars = { {'x', 1.0} };
    TPostfix p("x + w", vars);

    ExpectPostfixError(p, 4);
}

TEST(TPostfix, Error_UnbalancedParentheses_Close) {
    std::map<char, double> vars;
    TPostfix p("2 + 3)", vars);

    ExpectPostfixError(p, 5);
}

TEST(TPostfix, Error_UnbalancedParentheses_Open) {
    std::map<char, double> vars;
    TPostfix p("(2 + 3", vars);

    ExpectPostfixError(p, 0);
}

TEST(TPostfix, Error_DivisionByZero) {
    std::map<char, double> vars;
    TPostfix p("5 / 0", vars);

    ExpectPostfixError(p, 2);
}

TEST(TPostfix, Error_MissingOperand) {
    std::map<char, double> vars;
    TPostfix p("5 +", vars);

    ExpectPostfixError(p, 2);
}

TEST(TPostfix, Error_InvalidCharacter) {
    std::map<char, double> vars;
    TPostfix p("2 + @", vars);

    ExpectPostfixError(p, 4);
}

TEST(TPostfix, Error_EmptyExpression) {
    std::map<char, double> vars;
    TPostfix p("", vars);

    ExpectPostfixError(p, 0);
}

TEST(TPostfix, Error_MoreOperatorsThanOperands) {
    std::map<char, double> vars;
    TPostfix p("5 + 3 +", vars);

    ExpectPostfixError(p, 6);
}

TEST(TPostfix, Error_MoreOperandsThanOperators) {
    std::map<char, double> vars;
    TPostfix p("5 + 3 4", vars);

    ExpectPostfixError(p, 6);
}