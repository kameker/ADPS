#include <math.h>

#include "furie.h"

#define PI 3.14159265358979323846
#define STEPS 100000

static double integrate(Function f, Function g, double left, double right)
{
    double step = (right - left) / STEPS;
    double sum = 0.0;
    int i;

    for (i = 0; i <= STEPS; i++) {
        double x = left + i * step;
        double value = f(x) * g(x);

        if (i == 0 || i == STEPS)
            sum += value / 2.0;
        else
            sum += value;
    }

    return sum * step;
}

double scalar_product(Function f, Function g, double left, double right)
{
    return integrate(f, g, left, right);
}

double function_norm(Function f, double left, double right)
{
    return sqrt(scalar_product(f, f, left, right));
}

static int harmonic;

static double cosine(double x)
{
    return cos(harmonic * x);
}

static double sine(double x)
{
    return sin(harmonic * x);
}

double fourier_a(Function f, int n)
{
    harmonic = n;
    return scalar_product(f, cosine, -PI, PI) / PI;
}

double fourier_b(Function f, int n)
{
    harmonic = n;
    return scalar_product(f, sine, -PI, PI) / PI;
}
