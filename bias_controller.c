#include "bias_controller.h"

double update_bias(
    double Vbias,
    double error,
    double gain,
    double Vmin,
    double Vmax)
{
    Vbias = Vbias + gain * error;

    if(Vbias < Vmin)
        Vbias = Vmin;

    if(Vbias > Vmax)
        Vbias = Vmax;

    return Vbias;
}