#include "utils.h"
#include <cmath>
#include <string>
#include <fstream>
#include <iostream>

double SHAPE_SCALE;
double DETAIL_SCALE;
double EROSION_STRENGTH;
double COVERAGE;
double LAYER_BOTTOM;
double LAYER_TOP;

using namespace std;

double remap(double value, double oldLow, double oldHigh, double newLow, double newHigh) {
    return (((value - oldLow) / (oldHigh - oldLow)) * (newHigh - newLow)) + newLow;
}

double magnitude(vec3 vector) {
    return sqrt((vector.x * vector.x) + (vector.y * vector.y) + (vector.z * vector.z));
}

vec3 normalize(vec3 vector) {
    double magnitude = sqrt((vector.x * vector.x) + (vector.y * vector.y) + (vector.z * vector.z));

    vec3 normalizedVector = vector;
    normalizedVector.x /= magnitude;
    normalizedVector.y /= magnitude;
    normalizedVector.z /= magnitude;

    return normalizedVector;
}

vec3 cross(vec3 vector1, vec3 vector2) {
    vec3 crossedVector;

    crossedVector.x = (vector1.y * vector2.z) - (vector2.y * vector1.z);
    crossedVector.y = -((vector1.x * vector2.z) - (vector2.x * vector1.z));
    crossedVector.z = (vector1.x * vector2.y) - (vector2.x * vector1.y);

    return crossedVector;
}

vec3 operator+(const vec3& self, const vec3& other) {
    return vec3{self.x + other.x, self.y + other.y, self.z + other.z};
}

vec3 operator-(const vec3& self, const vec3& other) {
    return vec3{self.x - other.x, self.y - other.y, self.z - other.z};
}

vec3 operator*(const vec3& self, const double other) {
    return vec3{self.x * other, self.y * other, self.z * other};
}

bool loadSettings() {
    ifstream settings;
    settings.open("cloudSettings.dat");

    if(!settings.is_open()) {
        cout << "Couldn't open 'cloudSettings.dat'!!!" << endl;
        return false;
    }

    string label; // we ignore the label since its js for readability

    settings >> label >> SHAPE_SCALE;
    settings >> label >> DETAIL_SCALE;
    settings >> label >> EROSION_STRENGTH;
    settings >> label >> COVERAGE;
    settings >> label >> LAYER_BOTTOM;
    settings >> label >> LAYER_TOP;

    return true; // success
}