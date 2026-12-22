#include "perlin-worley.h"
#include "perlin.h"
#include "worley.h"
#include "utils.h"

using namespace std;

PerlinWorley::PerlinWorley() : PerlinWorley(8) {
    // N = 8; // Arbitrary base N

    // // Initialize layered worley
    // lw = LayeredWorley(N);

    // // Initialize all 7 perlins
    // p1 = Perlin(N);
    // p2 = Perlin(N*2);
    // p3 = Perlin(N*4);
    // p4 = Perlin(N*8);
    // p5 = Perlin(N*16);
    // p6 = Perlin(N*32);
    // p7 = Perlin(N*64);
}

PerlinWorley::PerlinWorley(int N) :
    N(N), lw(N),
    p1(N), p2(N*2), p3(N*4), p4(N*8), p5(N*16), p6(N*32), p7(N*64)
    {
    // // Initialize layered worley
    // lw = LayeredWorley(N);

    // // Initialize all 7 perlins
    // p1 = Perlin(N);
    // p2 = Perlin(N*2);
    // p3 = Perlin(N*4);
    // p4 = Perlin(N*8);
    // p5 = Perlin(N*16);
    // p6 = Perlin(N*32);
    // p7 = Perlin(N*64);

    // this->N = N;
}

double PerlinWorley::noise(double x, double y, double z) {
    // ik how bad this looks but i js want it to work
    double worleyFBmValue = lw.noise(x, y, z);

    double perlinFBmValue = 0.5078125*p1.noise(x, y, z) +
                            0.25*p2.noise(x, y, z) +
                            0.125*p3.noise(x, y, z) +
                            0.0625*p4.noise(x, y, z) +
                            0.03125*p5.noise(x, y, z) +
                            0.015625*p6.noise(x, y, z) +
                            0.0078125*p7.noise(x, y, z);

    perlinFBmValue = remap(perlinFBmValue, -0.25, 1, 0, 1); // -0.25 is an arbitrary value instead of -1 cus I wanna make the noise darker
    if (perlinFBmValue > 1) perlinFBmValue = 1;
    if (perlinFBmValue < 0) perlinFBmValue = 0;

    return remap(perlinFBmValue, 0, 1, worleyFBmValue, 1);
    // return perlinFBmValue;
}
