#include <experiments.hh>

#include <cmath>
#include <numbers>
#include <iostream>
#include <fstream>

static Mode currentMode = TRIPOD;

static constexpr float SQRT3 = std::sqrt(3.0f);
static constexpr float TWO_PI = 2.0f * std::numbers::pi_v<float>;

static Number toTripodPoint(float x, float y) {
    float r = std::hypot(x, y);
    if(r == 0.0f) {
        return Positive(0.0f);
    }

    float angle = std::atan2(y, x);
    if(angle < 0.0f) {
        angle += TWO_PI;
    }
    
    int sector = static_cast<int>(std::floor((angle + TWO_PI / 6.0f) / (TWO_PI / 3.0f))) % 3;
    return makeSigned(Number(static_cast<Sign>(sector), r));
}

static int mandelbrotSetT(const Number& c, int maxIter) {
    Number z = Positive(0.0f);
    for (int i = 0; i < maxIter; ++i) {
        z = pow(z, 2) + c;
        if (z.getValue() > 2.0f) {
            return i;
        }
    }
    return maxIter;
}

static int mandelbrotSetC(const Circulant& c0, int maxIter) {
    Circulant z{0.0f, 0.0f, 0.0f};
    for (int i = 0; i < maxIter; ++i) {
        float pos = z.pos * z.pos + 2.0f * z.neg * z.plecc + c0.pos;
        float neg = z.neg * z.neg + 2.0f * z.pos * z.plecc + c0.neg;
        float plecc = z.plecc * z.plecc + 2.0f * z.pos * z.neg + c0.plecc;
        z = {pos, neg, plecc};

        float m = z.pos + z.neg + z.plecc;
        float wx = z.pos - 0.5f * (z.neg + z.plecc);
        float wy = SQRT3 / 2.0f * (z.neg - z.plecc);
        if (m * m > 4.0f || (wx * wx + wy * wy) > 4.0f) {
            return i;
        }
    }
    return maxIter;
}

static Number collatzStepT(const Number& x) {
    int mag = static_cast<int>(std::round(x.getValue()));
    if (mag == 0) {
        return Positive(0.0f);
    }
    if (mag % 2 == 0) {
        return x / Positive(2.0f);
    }
    return (x * Negative(3.0f)) + Positive(1.0f);
}

static Circulant collatzStepC(const Circulant& x) {
    int mass = static_cast<int>(std::round(std::fabs(x.pos + x.neg + x.plecc)));
    if (mass == 0) {
        return {0.0f, 0.0f, 0.0f};
    }
    if (mass % 2 == 0) {
        return {x.pos * 0.5f, x.neg * 0.5f, x.plecc * 0.5f};
    }

    return {3.0f * x.plecc + 1.0f, 3.0f * x.pos, 3.0f * x.neg};
}

void setMode(Mode mode) {
    currentMode = mode;
}

Mode getMode() {
    return currentMode;
}

int mandelbrotSet(const PleccativeValue& c, int maxIter) {
    if (currentMode == TRIPOD) {
        if (!std::holds_alternative<Number>(c)) {
            throw std::invalid_argument("Mode::TRIPOD expects Number");
        }
        return mandelbrotSetT(std::get<Number>(c), maxIter);
    }
    if (!std::holds_alternative<Circulant>(c)) {
        throw std::invalid_argument("Mode::CIRCULANT expects Circulant");
    }
    return mandelbrotSetC(std::get<Circulant>(c), maxIter);
}

PleccativeValue collatzStep(const PleccativeValue& x) {
    if (currentMode == TRIPOD) {
        if (!std::holds_alternative<Number>(x)) {
            throw std::invalid_argument("Mode::TRIPOD expects Number");
        }
        return collatzStepT(std::get<Number>(x));
    }
    if (!std::holds_alternative<Circulant>(x)) {
        throw std::invalid_argument("Mode::CIRCULANT expects Circulant");
    }
    return collatzStepC(std::get<Circulant>(x));
}

std::vector<PleccativeValue> collatzSequence(const PleccativeValue& start, int maxSteps) {
    std::vector<PleccativeValue> seq;
    seq.push_back(start);

    PleccativeValue curr = start;
    for (int i = 0; i < maxSteps; ++i) {
        curr = collatzStep(curr);
        seq.push_back(curr);
        if (currentMode == TRIPOD) {
            const auto& n = std::get<Number>(curr);
            if (n == Positive(1.0f) || n == Positive(0.0f)) {
                break;
            }
        }
    }
    return seq;
}

void renderMandelbrotSet(const std::string& filename, int width, int height, float mass, int maxIter) {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Cannot open output PPM file");
    }

    out << "P3\n" << width << " " << height << "\n255\n";

    for (int py = 0; py < height; ++py) {
        float y = 1.2f - (2.4f * static_cast<float>(py)) / static_cast<float>(height - 1);
        for (int px = 0; px < width; ++px) {
            float x = -2.0f + (3.0f * static_cast<float>(px)) / static_cast<float>(width - 1);

            int iter = 0;
            if (currentMode == TRIPOD) {
                iter = mandelbrotSetT(toTripodPoint(x, y), maxIter);
            } else {
                Circulant c0{
                    (mass + 2.0f * x) / 3.0f,
                    (mass - x + SQRT3 * y) / 3.0f,
                    (mass - x - SQRT3 * y) / 3.0f
                };
                iter = mandelbrotSetC(c0, maxIter);
            }

            if (iter == maxIter) {
                out << "0 0 0 ";
            } else {
                int shade = static_cast<int>((255.0f * iter) / maxIter);
                out << shade << " " << (shade / 2) << " " << (255 - shade) << " ";
            }
        }
        out << "\n";
    }
}

void printValue(const PleccativeValue& val) {
    if (std::holds_alternative<Number>(val)) {
        std::cout << std::get<Number>(val);
    } else {
        const auto& c = std::get<Circulant>(val);
        std::cout << "(" << c.pos << ", " << c.neg << ", " << c.plecc << ")";
    }
}