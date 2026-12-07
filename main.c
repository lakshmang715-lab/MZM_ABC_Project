#include <stdio.h>
#include <math.h>

#include "mzm_model.h"
#include "dither_generator.h"
#include "optical_detector.h"
#include "synchronous_detector.h"
#include "bias_controller.h"

#define PI 3.141592653589793

#define SAMPLES_PER_PERIOD 100
#define NUM_PERIODS 8

#define TOTAL_SAMPLES (SAMPLES_PER_PERIOD * NUM_PERIODS)

int main()
{
    double Pin = 1.0;
    double Vpi = 4.0;

    double Vbias = 2.5;

    double Vd = 0.1;

    double gain = 300.0;

    double Vmin = 0.0;
    double Vmax = 4.0;

    double phases[TOTAL_SAMPLES];
    double detector_samples[TOTAL_SAMPLES];

    double Vinstant;
    double Pout;

    double average_power;
    double feedback_error;

    int iteration;

    printf("\n");
    printf("========================================\n");
    printf(" MZM AUTOMATIC BIAS CONTROLLER\n");
    printf("========================================\n");

    printf("Target: Quadrature (50%% transmission)\n");

    printf("\nInitial Bias Voltage: %.3f V\n", Vbias);

    printf("\n");
    printf("Iteration   Bias(V)   Output(mW)   Feedback\n");

    printf("-----------------------------------------------\n");

    for(iteration = 0; iteration < 100; iteration++)
    {
        average_power = 0.0;

        // Generate dither and simulate MZM
        for(int i = 0; i < TOTAL_SAMPLES; i++)
        {
            double phase = 2.0 * PI * (i % SAMPLES_PER_PERIOD)
                           / SAMPLES_PER_PERIOD;

            phases[i] = phase;

            Vinstant = generate_dither(Vbias, Vd, phase);

            Pout = mzm_output(Pin, Vinstant, Vpi);

            detector_samples[i] = optical_detect(Pout);

            average_power += detector_samples[i];
        }

        average_power /= TOTAL_SAMPLES;

        // Detect second harmonic feedback
        feedback_error = synchronous_detect_2f(
            detector_samples,
            phases,
            TOTAL_SAMPLES
        );

        // Display simulation results
        if(iteration % 5 == 0)
        {
            printf("%5d       %.4f      %.4f      %.7f\n",
                   iteration,
                   Vbias,
                   average_power,
                   feedback_error);
        }

        // Automatic bias correction
        Vbias = update_bias(
            Vbias,
            feedback_error,
            gain,
            Vmin,
            Vmax
        );
    }

    printf("\n========================================\n");

    printf("FINAL SIMULATION RESULTS\n");

    printf("Final Bias Voltage : %.6f V\n", Vbias);

    printf("Final Output Power : %.6f mW\n",
           mzm_output(Pin, Vbias, Vpi));

    printf("Final Transmission : %.2f %%\n",
           mzm_output(Pin, Vbias, Vpi) / Pin * 100.0);

    printf("========================================\n");

    return 0;
}