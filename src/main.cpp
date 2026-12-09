#include "pleccative.hh"
#include <iostream>
#include <stdexcept>

int main() {
    Positive a(5.0f);
    Pleccative b(3.0f);
    Negative c(2.0f);

    Number sum = a + b;
    Number prod = sum * c;
    Number diff = prod - Pleccative(3.0f);
    Number quot = diff / Negative(2.0f);

    std::cout << "a: " << a.toString() << "\n";
    std::cout << "b: " << b.toString() << "\n";
    std::cout << "c: " << c.toString() << "\n";
    std::cout << std::endl;
    std::cout << "a + b = " << sum.toString() << "\n";
    std::cout << "(a + b) * c = " << prod.toString() << "\n";
    std::cout << "(a + b) * c - |3 = " << diff.toString() << "\n";
    std::cout << "((a + b) * c - |3) / (-2) = " << quot.toString() << "\n";

    Number parsed;
    if (parsed.fromString("|7.5")) {
        std::cout << "parsed = " << parsed.toString() << "\n";
    }

    try {
        Number bad = a / Positive(0.0f);
        (void)bad;
    } catch (const std::domain_error& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    return 0;
}