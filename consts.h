#ifndef CONSTS_H
#define CONSTS_H

#include "utils.h"

const int IMAGE_WIDTH = 1920;
const int IMAGE_HEIGHT = 1080;
// const int IMAGE_WIDTH = 480;
// const int IMAGE_HEIGHT = 270;

const int MAX_PERLIN_N = 32;

// Sizes from the Siggraph15 presentation
const int A_SIZE = 128;
const int B_SIZE = 32;


const vec3 CAM_POS = vec3{0, 0, 0};
const vec3 CAM_FORWARD = vec3{2, 2, 1};
const int MAX_STEPS = 300;
const double STEP_SIZE = 0.1;
const vec3 LIGHT_POS = vec3{0, 0, 50};

const double SIGMA = 1.0;

#endif