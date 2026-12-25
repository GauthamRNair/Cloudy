#include "raymarcher.h"
#include "consts.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

RayMarcher::RayMarcher() : RayMarcher(vec3{0, 0, 0}) {

}

RayMarcher::RayMarcher(vec3 origin) : origin(origin) {

}

double RayMarcher::march(vec3 forward, Texture& density) {
    double totalTransmittance = 0;
    double lightTransmittance;
    double viewTransmittance;

    double cloudDensity; // density at each sample point
    double stepDepth; // density * step_size for each iteration
    double totalDensity = 0; // actually the running total density during the loop
    
    vec3 currentPos = CAM_POS;

    if(forward.z <= 0) return 0.0; // Clouds don't exist if you look below the horizon

    // Start the ray marching from right below the cloud layer
    double verticalDist = LAYER_BOTTOM - currentPos.z - STEP_SIZE;
    double scale = verticalDist / forward.z;
    currentPos = currentPos + (forward * scale);

    // Normalize to scale to the correct step size
    vec3 step = normalize(forward);
    step = step * STEP_SIZE;

    for(int i = 0; i < MAX_STEPS; i++) {
        // double j = rand() / ((double)RAND_MAX * 10) + 0.9; // add noise to avoid banding from the step size
        currentPos = currentPos + (step);

        // Early exits
        if(currentPos.z > LAYER_TOP) return totalTransmittance;
        // if(SIGMA * opticalDepth > 5.0) return totalTransmittance; // everything behind is so marginal

        cloudDensity = density.sample(currentPos.x, currentPos.y, currentPos.z);
        
        if(cloudDensity > 0.0) {
            stepDepth = cloudDensity * STEP_SIZE;
            totalDensity += stepDepth; // running total

            lightTransmittance = lightMarch(currentPos, density); // how much light that makes it to this point
            viewTransmittance = exp(-SIGMA * totalDensity); // how much light would make it from this point to the camera
            totalTransmittance += lightTransmittance * viewTransmittance * stepDepth; // how much light to go thru this point and into the camera
        }
    }

    vec3 returnVals = {totalTransmittance, totalDensity, 0}; // totalDensity needed to tell diff between cloud shadow and cloud

    return totalTransmittance;
}

double RayMarcher::lightMarch(vec3 pos, Texture& density) {
    double totalDensity = 0;
    double lightTransmittance;

    vec3 step = LIGHT_POS - pos; // a vector from the given position to the sun
    double stepSize = magnitude(step) / 100; // Might replace 100 with a consts.h var
    step = normalize(step) * stepSize; // normalize for scaling

    for(int i = 0; i < 100; i++) {
        pos = pos + step;

        if(pos.z > LAYER_TOP) break;

        totalDensity += density.sample(pos.x, pos.y, pos.z) * stepSize;
    }

    lightTransmittance = exp(-SIGMA * totalDensity);
    return lightTransmittance;
}
