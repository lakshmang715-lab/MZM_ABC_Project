#include <math.h>
#include "synchronous_detector.h"

#define PI 3.141592653589793

double synchronous_detect_2f(
    const double samples[],
    const double phases[],
    int count)
{
    double sum = 0.0;

    for(int i = 0; i < count; i++)
    {
        sum += samples[i] * cos(2.0 * phases[i]);
    }

    return sum / count;
}