#ifndef UTILS_H
#define UTILS_H

struct vec3 {
    double x;
    double y;
    double z;
};

extern double SHAPE_SCALE;
extern double DETAIL_SCALE;
extern double EROSION_STRENGTH;
extern double COVERAGE;
extern double LAYER_BOTTOM;
extern double LAYER_TOP;

double remap(double value, double oldLow, double oldHigh, double newLow, double newHigh);
double magnitude(vec3 vector);
vec3 normalize(vec3 vector);
vec3 cross(vec3 vector1, vec3 vector2);
vec3 operator+(const vec3& self, const vec3& other);
vec3 operator-(const vec3& self, const vec3& other);
vec3 operator*(const vec3& self, const double other);
bool loadSettings();


#endif