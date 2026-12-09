// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"

TArithmetic::TArithmetic(const std::string& s) : infix(s) {
    priority = { {"+", 1}, {"-", 1}, {"*", 2}, {"/", 2}, {"~", 3},{"sin", 4}, {"cos", 4}, {"tg", 4},{"(", 0}};
    Parse();
    ToPostfix();
}
bool TArithmetic::isOperator(const std::string& s) const {
    return s == "+" || s == "-" || s == "*" || s == "/" || s == "~";
}
bool TArithmetic::isFunction(const std::string& s) const {
    return s == "sin" || s == "cos" || s == "tg";
}
bool TArithmetic::isVariable(const std::string& s) const {
    return s == "x" || s == "y" || s == "z";
}
bool TArithmetic::isNumber(const std::string& s) const {
    if (s.empty()) return false;
    return std::isdigit(s[0]);
}
bool TArithmetic::Automaton(const std::string& s, size_t& i, std::string& o) const {
    size_t start = i;
    int state = 0; 
    std::string num = "";

    while (i < s.length()) {
        char c = s[i];

        if (state == 0) {
            if (std::isdigit(c)) { 
                state = 1; 
                num += c; 
                i++; 
            }
            else return false;
        }
        else if (state == 1) {
            if (std::isdigit(c)) { 
                num += c; 
                i++; 
            }
            else if (c == '.') { 
                state = 2; 
                num += c; 
                i++; 
            }
            else if (c == 'e' || c == 'E') { 
                state = 4; 
                num += c; 
                i++; 
            }
            else break;
        }
        else if (state == 2) {
            if (std::isdigit(c)) { 
                state = 3; 
                num += c; 
                i++; 
            }
            else throw TArithmeticError("Expected digit after dot", i);
        }
         else if (state == 3) {
            if (std::isdigit(c)) { 
                num += c; 
                i++; 
            }
            else if (c == 'e' || c == 'E') { 
                state = 4; 
                num += c; 
                i++; 
            }
            else break;
        }
        else if (state == 4) {
            if (c == '+' || c == '-') { 
                state = 5; 
                num += c; 
                i++; 
            }
            else if (std::isdigit(c)) { 
                state = 6; 
                num += c; 
                i++; 
            }
            else throw TArithmeticError("Expected digit or sign after 'e'", i);
        }
        else if (state == 5) {
            if (std::isdigit(c)) { state = 6; num += c; i++; }
            else throw TArithmeticError("Expected digit after exponent sign", i);
        }
        else if (state == 6) {
            if (std::isdigit(c)) { num += c; i++; }
            else break;
        }
    }

    if (state == 1 || state == 3 || state == 6) {
        o = num;
        return true;
    }
    if (state == 2) throw TArithmeticError("Incorrect number (ends with dot)", start);
    if (state == 4) throw TArithmeticError("Incorrect number (ends with 'e')", start);
    if (state == 5) throw TArithmeticError("Incorrect number (ends with exponent sign)", start);

    return false;
}
void TArithmetic::Parse() {
    infLex.clear();
    for (size_t i = 0; i < infix.length(); i++){
        char c = infix[i];
        if (std::isspace(c)) continue;

        if (std::isdigit(c)){
            std::string numStr;
            if (Automaton(infix, i, numStr)){
                i--;
                infLex.push_back({numStr, i - numStr.length() + 1});
            }
        }

        else if (c == '.') throw TArithmeticError("Number cannot start with dot", i);

        else if (std::isalpha(c)) {
            size_t startPos = i;
            std::string word = "";
            while (i < infix.length() && std::isalpha(infix[i])) {
                word += infix[i];
                i++;
            }
            i--;

            if (isVariable(word) || isFunction(word)) {
                infLex.push_back({word, startPos});
            } else {
                throw TArithmeticError("Unknown variable or function", startPos);
            }
        }

        else if (c == '(' || c == ')' || c == '+' || c == '*' || c == '/') {
            infLex.push_back({std::string(1, c), i});
        }

        else if (c == '-') {
            bool isUnary = false;

            if (infLex.empty()) isUnary = true;
            else if (infLex.back().lexeme == "(") isUnary = true;
            else if (isOperator(infLex.back().lexeme)) isUnary = true;
            else if (isFunction(infLex.back().lexeme)) isUnary = true;
            
            if (isUnary) infLex.push_back({"~", i});
            else infLex.push_back({"-", i});
        }

        else if (c == '~') {
            infLex.push_back({"~", i});
        }

        else {
            throw TArithmeticError("Invalid character", i);
        }
    }
}

void TArithmetic::ToPostfix() {
    postLex.clear();
    TStack<TLexeme> stack;

    for (size_t i = 0; i < infLex.size(); ++i) {
        const TLexeme& lex = infLex[i];
        const std::string& s = lex.lexeme;

        if (isNumber(s) || isVariable(s)) {
            postLex.push_back(lex);
        }
        else if (s == "(") {
            stack.Push(lex);
        }
        else if (s == ")") {
            bool foundOpen = false;
            while (!stack.IsEmpty()) {
                TLexeme top = stack.Top();
                stack.Pop();
                if (top.lexeme == "(") {
                    foundOpen = true;
                    break;
                }
                postLex.push_back(top);
            }
            if (!foundOpen) throw TArithmeticError("Unbalanced parentheses: extra ')'", lex.pos);
            
            if (!stack.IsEmpty() && isFunction(stack.Top().lexeme)) {
                postLex.push_back(stack.Top());
                stack.Pop();
            }
        }
        else if (isOperator(s) || isFunction(s)) {
            while (!stack.IsEmpty() && (stack.Top().lexeme != "(") && (priority[stack.Top().lexeme] >= priority[s])) {
                postLex.push_back(stack.Top());
                stack.Pop();
            }
            stack.Push(lex);
        }
    }

    while (!stack.IsEmpty()) {
        if (stack.Top().lexeme == "(") throw TArithmeticError("Unbalanced parentheses", stack.Top().pos);
        postLex.push_back(stack.Top());
        stack.Pop();
    }
}

std::string TArithmetic::GetPostfix() const {
    std::string result;
    for (size_t i = 0; i < postLex.size(); i++) {
        result += postLex[i].lexeme;
        if (i < postLex.size() - 1) result += " ";
    }
    return result;
}

double TArithmetic::Calculate(const std::map<char, double>& vars) {
    if (postLex.empty()) throw TArithmeticError("Empty", 0);

    TStack<double> stack;

    for (size_t i = 0; i < postLex.size(); i++) {
        const TLexeme& lex = postLex[i];
        const std::string& s = lex.lexeme;

        if (isNumber(s)) {
            stack.Push(std::stod(s));
        }
        else if (isVariable(s)) {
            if (vars.count(s[0]) == 0) throw TArithmeticError("This variable is not provided", lex.pos);
            stack.Push(vars.at(s[0]));
        }
        else if (isFunction(s)) {
            if (stack.IsEmpty()) throw TArithmeticError("Not enough operands for function", lex.pos);
            double a = stack.Top(); 
            stack.Pop();
            if (s == "sin") stack.Push(std::sin(a));
            else if (s == "cos") stack.Push(std::cos(a));
            else if (s == "tg") stack.Push(std::tan(a));
        }
        else if (isOperator(s)) {
            if (s == "~") {
                if (stack.IsEmpty()) throw TArithmeticError("Not enough operands for operation", lex.pos);
                double a = stack.Top(); 
                stack.Pop();
                stack.Push(-a);
            } else {
                if (stack.IsEmpty()) throw TArithmeticError("Not enough operands for operation", lex.pos);
                double b = stack.Top(); 
                stack.Pop();
                
                if (stack.IsEmpty()) throw TArithmeticError("Not enough operands for operation", lex.pos);
                double a = stack.Top(); 
                stack.Pop();

                if (s == "+") stack.Push(a + b);
                else if (s == "-") stack.Push(a - b);
                else if (s == "*") stack.Push(a * b);
                else if (s == "/") {
                    if (std::abs(b) < 1e-12) throw TArithmeticError("Division by zero", lex.pos);
                    stack.Push(a / b);
                }
            }
        }
    }

    if (stack.IsEmpty()) throw TArithmeticError("No result", 0);
    double result = stack.Top();
    stack.Pop();
    
    if (!stack.IsEmpty()) throw TArithmeticError("Extra operands", infLex.back().pos);

    return result;
}