#include <pleccative.hh>
#include <experiments.hh>

#include <iostream>
#include <stdexcept>

int main() {
    setMode(TRIPOD);

    std::cout << "=== Collatz (TRIPOD) from +41 ===\n";
    auto seqT = collatzSequence(Positive(41.0f), 40);
    for (size_t i = 0; i < seqT.size(); ++i) {
        printValue(seqT[i]);
        if (i + 1 < seqT.size()) std::cout << " -> ";
    }
    std::cout << "\n\n";

    Number cTripod = Pleccative(0.5f);
    std::cout << "Mandelbrot iteration for " << cTripod << ": " << mandelbrotSet(cTripod, 100) << "\n";

    renderMandelbrotSet("mandelbrot_tripod.ppm", 800, 600, 0.0f, 100);
    std::cout << "Saved: mandelbrot_tripod.ppm\n\n";

    setMode(CIRCULANT);

    std::cout << "=== Collatz (CIRCULANT) ===\n";
    auto seqC = collatzSequence(Circulant{7.0f, 2.0f, 1.0f}, 15);
    for (size_t i = 0; i < seqC.size(); ++i) {
        printValue(seqC[i]);
        if (i + 1 < seqC.size()) std::cout << " -> ";
    }
    std::cout << "\n\n";

    renderMandelbrotSet("mandelbrot_circulant.ppm", 800, 600, 0.0f, 100);
    std::cout << "Saved: mandelbrot_circulant.ppm\n";

    return 0;
}