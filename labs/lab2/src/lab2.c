#include <math.h>
#include <stdio.h>

#include "furie.h"
#include "lab2.h"
#include "plot.h"

#define PI 3.14159265358979323846

static double gaussian(double x)
{
    return exp(-x * x);
}

static double shifted_gaussian(double x)
{
    return gaussian(x - 1.0);
}

static double scaled_gaussian(double x)
{
    return gaussian(2.0 * x);
}

static double gaussian_amplitude(double omega)
{
    return sqrt(PI) * exp(-omega * omega / 4.0);
}

static double shifted_gaussian_phase(double omega)
{
    return -omega;
}

static double scaled_gaussian_amplitude(double omega)
{
    return sqrt(PI) / 2.0 * exp(-omega * omega / 16.0);
}

static double rectangle(double x)
{
    return fabs(x) <= 1.0 ? 1.0 : 0.0;
}

static double triangle(double x)
{
    double absolute_x = fabs(x);

    return absolute_x <= 2.0 ? 2.0 - absolute_x : 0.0;
}

static double pulse_width;

static double unit_pulse(double x)
{
    if (fabs(x) <= pulse_width / 2.0)
        return 1.0 / pulse_width;

    return 0.0;
}

static double convolution_spectrum(double omega)
{
    if (fabs(omega) < 1e-12)
        return 4.0;

    return 4.0 * sin(omega) * sin(omega) / (omega * omega);
}

static double series_coefficients(double omega)
{
    return gaussian_amplitude(omega) / (2.0 * PI);
}

static double unit_pulse_spectrum(double omega)
{
    if (fabs(omega) < 1e-12)
        return 1.0;

    return 2.0 * sin(omega * pulse_width / 2.0) /
           (omega * pulse_width);
}

static void fourier_transform(Function f, double omega,
                              double left, double right, int steps,
                              double *real, double *imaginary)
{
    double step = (right - left) / steps;
    double real_sum = 0.0;
    double imaginary_sum = 0.0;
    int i;

    for (i = 0; i <= steps; i++) {
        double x = left + i * step;
        double weight = (i == 0 || i == steps) ? 0.5 : 1.0;
        double value = f(x);

        real_sum += weight * value * cos(omega * x);
        imaginary_sum -= weight * value * sin(omega * x);
    }

    *real = real_sum * step;
    *imaginary = imaginary_sum * step;
}

static void lab2_part_a(void)
{
    const double frequencies[] = {-3.0, -2.0, -1.0, 0.0,
                                   1.0, 2.0, 3.0};
    const int count = sizeof(frequencies) / sizeof(frequencies[0]);
    int i;

    printf("функция f(x) = exp(-(x - 1)^2)\n");
    printf("    w    действительная  мнимая    амплитуда       фаза\n");

    for (i = 0; i < count; i++) {
        double omega = frequencies[i];
        double real;
        double imaginary;
        double amplitude;
        double phase;

        fourier_transform(shifted_gaussian, omega, -8.0, 10.0, 100000,
                          &real, &imaginary);
        amplitude = sqrt(real * real + imaginary * imaginary);
        phase = atan2(imaginary, real);

        printf("%5.1f  %10.6f %10.6f   %10.6f %10.6f\n",
               omega, real, imaginary, amplitude, phase);
    }

    printf("амплитуда = sqrt(действительная^2 + мнимая^2)\n");
    printf("фаза = atan2(мнимая, действительная)\n");
    printf("точный результат: f(w) = sqrt(pi) * exp(-w^2/4) * exp(-i*w)\n");
}

static void lab2_part_b(void)
{
    const double frequencies[] = {0.0, 1.0, 2.0, 3.0};
    int i;

    printf("\nf(2x) уменьшает амплитуду в 2 раза и растягивает спектр в 2 раза.\n");
    printf("f(x - 1) сохраняет амплитуду и изменяет фазу на -w.\n");
    printf("    w      |f|      |f для f(2x)|  |f для f(x-1)|   фаза\n");

    for (i = 0; i < 4; i++) {
        double omega = frequencies[i];
        double real;
        double imaginary;
        double base_amplitude;
        double scaled_amplitude;
        double shifted_amplitude;
        double shifted_phase;

        fourier_transform(gaussian, omega, -8.0, 8.0, 100000,
                          &real, &imaginary);
        base_amplitude = sqrt(real * real + imaginary * imaginary);

        fourier_transform(scaled_gaussian, omega, -8.0, 8.0, 100000,
                          &real, &imaginary);
        scaled_amplitude = sqrt(real * real + imaginary * imaginary);

        fourier_transform(shifted_gaussian, omega, -8.0, 10.0, 100000,
                          &real, &imaginary);
        shifted_amplitude = sqrt(real * real + imaginary * imaginary);
        shifted_phase = atan2(imaginary, real);

        printf("%5.1f %9.6f %14.6f %16.6f %14.6f\n",
               omega, base_amplitude, scaled_amplitude,
               shifted_amplitude, shifted_phase);
    }
}

static void lab2_part_c(void)
{
    const double frequencies[] = {0.0, 1.0, 2.0, 3.0};
    int i;

    printf("\nf и g — прямоугольные импульсы на [-1, 1].\n");
    printf("их свёртка равна 2 - |x| на [-2, 2].\n");
    printf("    w   действительная f(f*g)  действительная f(f)*f(g)  разница\n");

    for (i = 0; i < 4; i++) {
        double omega = frequencies[i];
        double f_real;
        double f_imaginary;
        double convolution_real;
        double convolution_imaginary;
        double product_real;

        fourier_transform(rectangle, omega, -1.0, 1.0, 120000,
                          &f_real, &f_imaginary);
        fourier_transform(triangle, omega, -2.0, 2.0, 120000,
                          &convolution_real, &convolution_imaginary);
        product_real = f_real * f_real - f_imaginary * f_imaginary;

        printf("%5.1f %14.6f %18.6f %16.6e\n",
               omega, convolution_real, product_real,
               fabs(convolution_real - product_real));
    }
}

static void lab2_part_d(void)
{
    const double limits[] = {3.0, 3.0, 6.0, 6.0};
    const int steps[] = {10, 1000, 1000, 10000};
    const double omega = 2.0;
    const double exact = sqrt(PI) * exp(-omega * omega / 4.0);
    int i;

    printf("\nдля f(x) = exp(-x^2), w = 2, точное значение = %.8f\n", exact);
    printf(" пределы       шаги       результат       ошибка\n");

    for (i = 0; i < 4; i++) {
        double real;
        double imaginary;

        fourier_transform(gaussian, omega, -limits[i], limits[i], steps[i],
                          &real, &imaginary);
        printf("[-%g,%g] %8d   %.8f   %.3e\n",
               limits[i], limits[i], steps[i], real, fabs(real - exact));
    }
}

static void lab2_part_e(void)
{
    int n;

    printf("\nна [-pi, pi]: c_n = f(n)/(2*pi), a_n = 2*c_n для чётной функции.\n");
    printf("  n       f(n)          c_n          a_n\n");

    for (n = 0; n <= 4; n++) {
        double real;
        double imaginary;
        double c_n;
        double a_n;

        fourier_transform(gaussian, n, -PI, PI, 100000,
                          &real, &imaginary);
        c_n = real / (2.0 * PI);
        a_n = real / PI;

        printf("%3d   %11.7f   %11.7f   %11.7f\n",
               n, real, c_n, a_n);
    }
}

static void lab2_part_f(void)
{
    const double widths[] = {4.0, 2.0, 1.0, 0.5, 0.25};
    int i;

    printf("\nширина    высота       f(0)       действительная f(1)  действительная f(3)\n");

    for (i = 0; i < 5; i++) {
        double real_0;
        double real_1;
        double real_3;
        double imaginary;
        double half_width;

        pulse_width = widths[i];
        half_width = pulse_width / 2.0;
        fourier_transform(unit_pulse, 0.0, -half_width, half_width, 100000,
                          &real_0, &imaginary);
        fourier_transform(unit_pulse, 1.0, -half_width, half_width, 100000,
                          &real_1, &imaginary);
        fourier_transform(unit_pulse, 3.0, -half_width, half_width, 100000,
                          &real_3, &imaginary);

        printf("%6.2f %9.2f   %10.6f   %10.6f   %10.6f\n",
               pulse_width, 1.0 / pulse_width,
               real_0, real_1, real_3);
    }

    printf("при стремлении ширины к нулю f(w) стремится к 1 для каждого w.\n");
    printf("предельный импульс является дельта-функцией дирака.\n");
}

static void draw_lab2_graphs(void)
{
    draw_graph("res_lab2/lab2_a_amplitude.svg",
               "амплитудный спектр", gaussian_amplitude, -6.0, 6.0);
    draw_graph("res_lab2/lab2_a_phase.svg",
               "фазовый спектр", shifted_gaussian_phase, -3.0, 3.0);
    draw_graph("res_lab2/lab2_b_scaled_amplitude.svg",
               "амплитуда после масштабирования",
               scaled_gaussian_amplitude, -8.0, 8.0);
    draw_graph("res_lab2/lab2_c_convolution_spectrum.svg",
               "спектр свёртки", convolution_spectrum, -10.0, 10.0);
    draw_graph("res_lab2/lab2_d_gaussian.svg",
               "функция exp(-x^2)", gaussian, -6.0, 6.0);
    draw_graph("res_lab2/lab2_e_coefficients.svg",
               "коэффициенты ряда", series_coefficients, -6.0, 6.0);

    pulse_width = 4.0;
    draw_graph("res_lab2/lab2_f_spectrum_w4.svg",
               "спектр импульса ширины 4", unit_pulse_spectrum, -10.0, 10.0);
    pulse_width = 2.0;
    draw_graph("res_lab2/lab2_f_spectrum_w2.svg",
               "спектр импульса ширины 2", unit_pulse_spectrum, -10.0, 10.0);
    pulse_width = 1.0;
    draw_graph("res_lab2/lab2_f_spectrum_w1.svg",
               "спектр импульса ширины 1", unit_pulse_spectrum, -10.0, 10.0);
    pulse_width = 0.5;
    draw_graph("res_lab2/lab2_f_spectrum_w05.svg",
               "спектр импульса ширины 0.5", unit_pulse_spectrum, -10.0, 10.0);
    pulse_width = 0.25;
    draw_graph("res_lab2/lab2_f_spectrum_w025.svg",
               "спектр импульса ширины 0.25", unit_pulse_spectrum, -10.0, 10.0);
}

void lab2(void)
{
    lab2_part_a();
    lab2_part_b();
    lab2_part_c();
    lab2_part_d();
    lab2_part_e();
    lab2_part_f();
    draw_lab2_graphs();
}
