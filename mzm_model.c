#include <math.h>
#include "mzm_model.h"

#define PI 3.141592653589793

double mzm_output(double Pin, double V, double Vpi)
{
    double phase;

    phase = (PI * V) / (2.0 * Vpi);

    return Pin * pow(cos(phase), 2);
}