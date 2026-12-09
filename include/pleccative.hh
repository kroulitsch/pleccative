#ifndef PLECCATIVE_HH
#define PLECCATIVE_HH

#include <string>
#include <sstream>

enum Sign {POSITIVE, NEGATIVE, PLECCATIVE};

class Number {
    public:
        Number(Sign sign_, float value_): sign(sign_), value(value_) {}

        void setSign(Sign sign_) {
            sign = sign_;
        }

        Sign getSign() const {
            return sign;
        }

        void setValue(float value_) {
            value = value_;
        }

        float getValue() const {
            return value;
        }

        std::string toString() const {
            std::string result;

            switch (sign) {
                case POSITIVE:
                    result = "+";
                    break;
                case NEGATIVE:
                    result = "-";
                    break;
                case PLECCATIVE:
                    result = "|";
                    break;
            }

            result.append(std::to_string(value));

            return result;
        }

        bool fromString(std::string& str) {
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
            if (!(iss >> value_) || !std::isfinite(value_)) {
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

    protected:
        Sign sign = POSITIVE;
        float value = 0;
};

Number operator+(const Number& lhs, const Number& rhs);
Number operator-(const Number& lhs, const Number& rhs);
Number operator*(const Number& lhs, const Number& rhs);
Number operator/(const Number& lhs, const Number& rhs);

#endif