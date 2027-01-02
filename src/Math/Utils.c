
#include <math.h>

#include <Math/Utils.h>

float min(float a, float b) { return a < b ? a : b; }

float max(float a, float b) { return a > b ? a : b; }

float min3(float a, float b, float c) { return min(min(a, b), c); }

float max3(float a, float b, float c) { return max(max(a, b), c); }

float clamp(float v, float min_v, float max_v) {
    return max(min(v, max_v), min_v);
}

float degrees_to_radians(float degrees) { return degrees * M_PI / 180.0; }

float radians_to_degrees(float radians) { return radians * 180.0 / M_PI; }

float sign(float f) { return (f > 0) - (f < 0); }