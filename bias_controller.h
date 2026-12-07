#ifndef BIAS_CONTROLLER_H
#define BIAS_CONTROLLER_H

double update_bias(
    double Vbias,
    double error,
    double gain,
    double Vmin,
    double Vmax
);

#endif