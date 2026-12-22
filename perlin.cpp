#include "perlin.h"
#include "utils.h"
#include "consts.h"
#include <cmath>
#include <iostream>

using namespace std;

Perlin::Perlin() : Perlin(8) {
    // N = 8; // Arbitrary base N

    // gradients.resize(N * N * N);

    // for(int x = 0; x < N; x++) {
    //     for(int y = 0; y < N; y++) {
    //         for(int z = 0; z < N; z++) {
    //             double randomValX = static_cast<double>(rand()) / RAND_MAX; // 0.0 to 1.0
    //             double randomValY = static_cast<double>(rand()) / RAND_MAX;
    //             double randomValZ = static_cast<double>(rand()) / RAND_MAX;

    //             randomValX = (randomValX * 2.0) - 1.0; // -1.0 to 1.0
    //             randomValY = (randomValY * 2.0) - 1.0;
    //             randomValZ = (randomValZ * 2.0) - 1.0;

    //             gradients.at(((x * N * N) + (y * N) + z)) = vec3{randomValX, randomValY, randomValZ};
    //         }
    //     }
    // }
}

Perlin::Perlin(int N) {
    if (N > MAX_PERLIN_N) N = MAX_PERLIN_N; // Clamp for memory sake (it tiles anyway so it sacrifices randomness for memory)
    this->N = N;

    gradients.resize(N * N * N);

    for(int x = 0; x < N; x++) {
        for(int y = 0; y < N; y++) {
            for(int z = 0; z < N; z++) {
                double randomValX = static_cast<double>(rand()) / RAND_MAX; // 0.0 to 1.0
                double randomValY = static_cast<double>(rand()) / RAND_MAX;
                double randomValZ = static_cast<double>(rand()) / RAND_MAX;

                randomValX = (randomValX * 2.0) - 1.0; // -1.0 to 1.0
                randomValY = (randomValY * 2.0) - 1.0;
                randomValZ = (randomValZ * 2.0) - 1.0;

                gradients.at(((x * N * N) + (y * N) + z)) = vec3{randomValX, randomValY, randomValZ};
            }
        }
    }
}

double Perlin::noise(double x, double y, double z) {
    // multiply in here so it's easier for me to save textures
    x *= N;
    y *= N;
    z *= N;

    int X = floor(x);
    int Y = floor(y);
    int Z = floor(z);

    X = X % N;
    Y = Y % N;
    Z = Z % N;

    // X, Y, Z are now the indices for the correct unit cube

    // Convert x, y, and z to just the coords within the unit cube (relative x,y,z)
    x -= floor(x);
    y -= floor(y);
    z -= floor(z);

    // Compute fade curves for x,y,z (idk why)
    double u = fade(x);
    double v = fade(y);
    double w = fade(z);

    // Final interpolation of all gradients
    double finalVal = lerp(w, lerp(v, lerp(u, dotGradient(X, Y, Z, x, y, z),
                                        dotGradient(X+1, Y, Z, x-1, y, z)),
                                lerp(u, dotGradient(X, Y+1, Z, x, y-1, z),
                                        dotGradient(X+1, Y+1, Z, x-1, y-1, z))),
                        lerp(v, lerp(u, dotGradient(X, Y, Z+1, x, y, z-1),
                                        dotGradient(X+1, Y, Z+1, x-1, y, z-1)),
                                lerp(u, dotGradient(X, Y+1, Z+1, x, y-1, z-1),
                                        dotGradient(X+1, Y+1, Z+1, x-1, y-1, z-1))));

    // Force the result to be between 0 and 1
    // finalVal = (finalVal+1) / 2.0; // ~-1..1 -> ~0..1
    // if (finalVal < 0) finalVal = 0;
    // if (finalVal > 1) finalVal = 1;

    return finalVal;
}

double Perlin::fade(double t) {
    return t * t * t * (t * (t * 6 - 15) + 10); // Borrowed from the official improved perlin implementation
}

double Perlin::lerp(double t, double a, double b) {
    return a + t * (b - a); // linear interpolation FROM a TO b
}

double Perlin::dotGradient(int X, int Y, int Z, double x, double y, double z) {
    // Just in case the +1 goes over so it loops over to the other side
    X = ((X % N) + N) % N;
    Y = ((Y % N) + N) % N;
    Z = ((Z % N) + N) % N;

    vec3 g = gradients.at(((X * N * N) + (Y * N) + Z)); // Gradient at the given indices
    return g.x * x + g.y * y + g.z * z; // Dot product between the random gradient and the relative pos
}