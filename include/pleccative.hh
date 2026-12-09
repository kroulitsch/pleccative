#ifndef PLECCATIVE_HH
#define PLECCATIVE_HH

#include <string>
#include <stdexcept>
#include <ostream>

enum Sign {POSITIVE, NEGATIVE, PLECCATIVE};

class Number {
    public:
        Number() {}
        Number(Sign sign_, float value_): sign(sign_), value(value_) {
            if (value_ < 0.0f) {
                throw std::invalid_argument("Value cannot be negative");
            }

            if (value_ == 0.0f) {
                setSign(POSITIVE);
            }
        }

        void setSign(Sign sign_) {
            sign = sign_;
        }

        Sign getSign() const {
            return sign;
        }

        void setValue(float value_) {
            if (value_ < 0.0f) {
                throw std::invalid_argument("Value cannot be negative");
            }

            if (value_ == 0.0f) {
                setSign(POSITIVE);
            }

            value = value_;
        }

        float getValue() const {
            return value;
        }

        bool isPositive() const;
        bool isNegative() const;
        bool isPleccative() const;

        std::string toString() const;
        bool fromString(const std::string& str);

    protected:
        Sign sign = POSITIVE;
        float value = 0;
};

Number operator+(const Number& lhs, const Number& rhs);
Number operator-(const Number& lhs, const Number& rhs);
Number operator*(const Number& lhs, const Number& rhs);
Number operator/(const Number& lhs, const Number& rhs);

Number& operator+=(Number& lhs, const Number& rhs);
Number& operator-=(Number& lhs, const Number& rhs);
Number& operator*=(Number& lhs, const Number& rhs);
Number& operator/=(Number& lhs, const Number& rhs);

bool operator==(const Number& lhs, const Number& rhs);
bool operator!=(const Number& lhs, const Number& rhs);

Number pow(const Number& base, int exp);
Number root(const Number& base, int n);

std::ostream& operator<<(std::ostream& os, const Number& n);

class Positive : public Number {
    public:
        explicit Positive(float value_) : Number(POSITIVE, value_) {}
};

class Negative : public Number {
    public:
        explicit Negative(float value_) : Number(NEGATIVE, value_) {}
};

class Pleccative : public Number {
    public:
        explicit Pleccative(float value_) : Number(PLECCATIVE, value_) {}
};

Number makeSigned(const Number& n);

#endif