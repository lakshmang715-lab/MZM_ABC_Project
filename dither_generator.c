#include <math.h>
#include "dither_generator.h"

#define PI 3.141592653589793

double generate_dither(double Vbias, double amplitude, double phase)
{
    return Vbias + amplitude * sin(phase);
}