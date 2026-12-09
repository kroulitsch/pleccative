#ifndef EXPERIMENTS_HH
#define EXPERIMENTS_HH

#include <pleccative.hh>
#include <variant>
#include <vector>
#include <string>

enum Mode {TRIPOD, CIRCULANT};

typedef struct {
    float pos = 0.0f;
    float neg = 0.0f;
    float plecc = 0.0f;
} Circulant;

using PleccativeValue = std::variant<Number, Circulant>;

void setMode(Mode mode);
Mode getMode();

void printValue(const PleccativeValue& val);

int mandelbrotSet(const PleccativeValue& c, int maxIter = 100);
void renderMandelbrotSet(const std::string& filename, int width = 800, int height = 600, float mass = 0.0f, int maxIter = 100);

PleccativeValue collatzStep(const PleccativeValue& x);
std::vector<PleccativeValue> collatzSequence(const PleccativeValue& start, int maxSteps = 200);

#endif