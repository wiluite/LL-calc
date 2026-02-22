#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>

class LLParser {
    std::string expr_;
    mutable size_t pos;

    char token() const {
        return pos < expr_.length() ? expr_[pos] : '\0';
    }

    void leave_token() const {
        ++pos;
    }

    auto primary() const {
        auto const tok = token();
        if (tok == '\0')
            throw std::logic_error("ожидалось число или выражение");
        if (tok == '(') {
            leave_token();
            auto const result = expr();
            if (token() != ')')
                throw std::runtime_error("ожидалась )");
            leave_token(); // skip ')'
            return result;
        } else {
            leave_token();
            if (!isdigit(tok))
                throw std::logic_error("ожидалось число");
            return tok - 0x30;
        }
    }

    auto term() const {
        auto result = primary();
        while (token() == '*') {
            leave_token();
            result *= primary();
        }
        return result;
    }

    int expr() const {
        auto result = term();
        while (token() == '+') {
            leave_token();
            result += term();
        }
        return result;
    }

public:
    LLParser(std::string s) : expr_(std::move(s)), pos(0) {}
    auto parse() { return expr(); }
};

int main() {
    std::string input = "1+2+3*4+7*(1+3)+((1+2)*3)"; // 52
    try {
        LLParser p(input);
        std::cout << "Результат: " << p.parse() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}


