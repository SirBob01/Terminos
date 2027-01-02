#include <stdlib.h>

#include <Math/Random.h>

float grandom() { return (float)rand() / RAND_MAX; }

float grandrange(float min, float max) {
    return min + ((max - min) * grandom());
}
