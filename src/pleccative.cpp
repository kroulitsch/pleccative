#include <pleccative.hh>
#include <stdexcept>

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

    return result;
}

Number operator*(const Number& lhs, const Number& rhs) {
    Number result(lhs.getSign(), lhs.getValue() * rhs.getValue());

    if(result.getValue() == 0.0f) {
        result.setSign(POSITIVE);
        return result;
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

    return result;
}

Number operator-(const Number& lhs, const Number& rhs) {
    Number minusRhs = rhs * Number(NEGATIVE, 1.0f);
    return lhs + minusRhs;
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
    return lhs * inversedRhs;
}