#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>

class LLParser {
    std::string expr_;
    mutable size_t pos;

    char token() const {
        while (pos < expr_.length() and isspace(expr_[pos]))
            ++pos;
        if (pos == expr_.length())
            return '\0';
        switch (expr_[pos]) {
            case '+': return '+';
            case '-': return '-';
            case '*': return '*';
            case '/': return '/';
            case '(': return '(';
            case ')': return ')';
            default : return 'N';
        }
    }

    void leave_token() const {
        ++pos;
    }

    auto primary() const {
        auto const tok = token();
        if (tok == '\0')
            throw std::logic_error("ожидалось число или выражение");
        switch (tok) {
            case '(': {
                leave_token();
                auto const result = expr();
                if (token() != ')')
                    throw std::runtime_error("ожидалась )");
                leave_token(); // skip ')'
                return result;
            }
            case 'N': {
                std::string s;
                while (isdigit(expr_[pos]) or expr_[pos] == '.')
                    s += expr_[pos++];
                if (empty(s))
                    throw std::runtime_error("ожидалось число");
                // --pos;           
                // leave_token(); <- делается автоматически
                return std::stod(s);
            }
            default:
                throw std::runtime_error("непредвиденная ошибка выражения");
        }
    }

    auto term() const {
        auto result = primary();
        while (token() == '*' or token() == '/') {
            auto const tok = token();
            leave_token();
            result = tok == '*' ? result * primary() : result / primary(); // <- сделать обработку деления на 0
        }
        return result;
    }

    double expr() const {
        auto result = term();
        while (token() == '+' or token() == '-') {
            auto const tok = token();
            leave_token();
            result = tok == '+' ? result + term() : result - term();
        }
        return result;
    }

public:
    LLParser(std::string s) : expr_(std::move(s)), pos(0) {}
    auto parse() { return expr(); }
};

int main() {
    std::string input = "1-2+3*4+ 7 *( 1 + 3 ) + ( ( 1 + 2 ) / 3.1 ) "; // 39.9667
    try {
        LLParser p(input);
        std::cout << "Результат: " << p.parse() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}
