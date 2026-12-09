#include <pleccative.hh>
#include <sstream>
#include <ostream>
#include <cmath>
#include <cfloat>
#include <stdexcept>

bool Number::isPositive() const {
    return getSign() == POSITIVE;
}

bool Number::isNegative() const {
    return getSign() == NEGATIVE;
}

bool Number::isPleccative() const {
    return getSign() == PLECCATIVE;
}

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

            setSign(sign_);
            setValue(value_);

            return true;
        }

Number operator+(const Number& lhs, const Number& rhs) {
    Number result(lhs.getSign(), lhs.getValue());
    if(lhs.getSign() == rhs.getSign()) {
        result.setValue(lhs.getValue() + rhs.getValue());
    } else {
        float value = lhs.getValue() - rhs.getValue();
        if(value < 0.0f) {
            result.setSign(rhs.getSign());
        } else if (value == 0.0f) {
            result.setSign(POSITIVE);
        }

        result.setValue(std::fabs(value));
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
    if(rhs.isNegative()) {
            newSign = static_cast<Sign>((static_cast<int>(lhs.getSign()) + 1) % 3);
    } else if(rhs.isPleccative()) {
            newSign = static_cast<Sign>(((static_cast<int>(lhs.getSign()) - 1) + 3) % 3);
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
    if(!rhs.isPositive()) {
        invSign = static_cast<Sign>(((3 - static_cast<int>(rhs.getSign())) % 3));
    }

    Number inversedRhs(invSign, 1.0f / rhs.getValue());
    return makeSigned(lhs * inversedRhs);
}

Number& operator+=(Number& lhs, const Number& rhs) {
    lhs = lhs + rhs;
    return lhs;
}

Number& operator-=(Number& lhs, const Number& rhs) {
    lhs = lhs - rhs;
    return lhs;
}

Number& operator*=(Number& lhs, const Number& rhs) {
    lhs = lhs * rhs;
    return lhs;
}

Number& operator/=(Number& lhs, const Number& rhs) {
    lhs = lhs / rhs;
    return lhs;
}

bool operator==(const Number& lhs, const Number& rhs) {
    return (lhs.getSign() == rhs.getSign() && std::fabs(lhs.getValue() - rhs.getValue()) < FLT_EPSILON);
}

bool operator!=(const Number& lhs, const Number& rhs) {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& os, const Number& n) {
    return os << n.toString();
}

Number pow(const Number& base, int exp) {
    if (exp == 0) {
        return Positive(1.0f);
    }

    if (base.getValue() == 0.0f) {
        if (exp < 0) {
            throw std::domain_error("Zero cannot be raised to a negative power");
        }
        return Positive(0.0f);
    }

    float value = std::pow(base.getValue(), exp);
    int rawSign = (static_cast<int>(base.getSign()) * exp) % 3;
    Sign sign = static_cast<Sign>((rawSign + 3) % 3);
    return makeSigned(Number(sign, value));
}

Number root(const Number& base, int n) {
    if (n <= 0) {
        throw std::invalid_argument("Root degree must be positive");
    }
    if (base.getValue() == 0.0f) {
        return Positive(0.0f);
    }

    float value = std::pow(base.getValue(), 1.0f / static_cast<float>(n));
    int s = static_cast<int>(base.getSign());

    if (n % 3 == 0) {
        if (s != 0) {
            throw std::domain_error("No n-th root exists for non-positive sign when 3 divides n");
        }
        return Positive(value);
    }

    int inversedN = n % 3;
    Sign sign = static_cast<Sign>((s * inversedN) % 3);
    return makeSigned(Number(sign, value));
}

Number makeSigned(const Number& n) {
    float value = n.getValue();
    if(n.isPositive()) {
        return Positive(value);
    } else if(n.isNegative()) {
        return Negative(value);
    } else if(n.isPleccative()) {
        return Pleccative(value);
    }

    return Positive(value);
}