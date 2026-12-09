#include <pleccative.hh>
#include <sstream>
#include <cmath>

std::string Number::toString() const {
    std::string prefix;
    switch (getSign()) {
        case POSITIVE:
            prefix = "+";
            break;
        case NEGATIVE:
            prefix = "-";
            break;
        case PLECCATIVE:
            prefix = "|";
            break;
    }

    std::string num = std::to_string(value);
    if (num.find('.') != std::string::npos) {
        while (!num.empty() && num.back() == '0') {
            num.pop_back();
        }
        if (!num.empty() && num.back() == '.') {
            num.pop_back();
        }
    }

    return prefix + num;
}

bool Number::fromString(const std::string& str) {
            if (str.empty()) {
                return false;
            }

            Sign sign_;
            switch (str[0]) {
                case '+':
                    sign_ = POSITIVE;
                    break;
                case '-':
                    sign_ = NEGATIVE;
                    break;
                case '|':
                    sign_ = PLECCATIVE;
                    break;
                default:
                    return false;
            }

            float value_ = 0.0;
            std::istringstream iss(str.substr(1));
            if (!(iss >> value_) || !std::isfinite(value_) || value_ < 0.0f) {
                return false;
            }

            char extra;
            if (iss >> extra) {
                return false;
            }

            sign = sign_;
            value = value_;

            return true;
        }

Number operator+(const Number& lhs, const Number& rhs) {
    Number result(lhs.getSign(), lhs.getValue());
    if(lhs.getSign() == rhs.getSign()) {
        result.setValue(lhs.getValue() + rhs.getValue());
    } else {
        result.setValue(lhs.getValue() - rhs.getValue());
        if(result.getValue() < 0.0f) {
            result.setValue(-result.getValue());
            result.setSign(rhs.getSign());
        } else if (result.getValue() == 0) {
            result.setSign(POSITIVE);
        }
    }

    return makeSigned(result);
}

Number operator*(const Number& lhs, const Number& rhs) {
    Number result(lhs.getSign(), lhs.getValue() * rhs.getValue());

    if(result.getValue() == 0.0f) {
        result.setSign(POSITIVE);
        return makeSigned(result);
    }

    Sign newSign = lhs.getSign();
    switch(rhs.getSign()) {
        case POSITIVE:
            break;
        case NEGATIVE:
            newSign = static_cast<Sign>((static_cast<int>(lhs.getSign()) + 1) % 3);
            break;
        case PLECCATIVE:
            newSign = static_cast<Sign>(((static_cast<int>(lhs.getSign()) - 1) + 3) % 3);
            break;
    }
    result.setSign(newSign);

    return makeSigned(result);
}

Number operator-(const Number& lhs, const Number& rhs) {
    Number minusRhs = rhs * Number(NEGATIVE, 1.0f);
    return makeSigned(lhs + minusRhs);
}

Number operator/(const Number& lhs, const Number& rhs) {
    if (rhs.getValue() == 0.0f) {
        throw std::domain_error("Division by zero");
    }

    Sign invSign = POSITIVE;
    if(rhs.getSign() != POSITIVE) {
        invSign = static_cast<Sign>(((3 - static_cast<int>(rhs.getSign())) % 3));
    }

    Number inversedRhs(invSign, 1.0f / rhs.getValue());
    return makeSigned(lhs * inversedRhs);
}

Number makeSigned(const Number& n) {
    float value = n.getValue();
    switch(n.getSign()) {
        case POSITIVE:
            return Positive(value);
        case NEGATIVE:
            return Negative(value);
        case PLECCATIVE:
            return Pleccative(value);
    }

    return Positive(value);
}