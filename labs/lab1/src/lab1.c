#include <math.h>
#include <stdio.h>

#include "furie.h"
#include "lab1.h"
#include "plot.h"

#define PI 3.14159265358979323846

static double exp_2x(double x)
{
    return exp(2.0 * x);
}

static double cosine_x(double x)
{
    return cos(x);
}

static double one_minus_x2(double x)
{
    return 1.0 - x * x;
}

static double x_squared_plus_one(double x)
{
    return x * x + 1.0;
}

static double exp_x(double x)
{
    return exp(x);
}

static double sin_2x(double x)
{
    return sin(2.0 * x);
}

static double even_function(double x)
{
    return x * x;
}

static double odd_function(double x)
{
    return x;
}

static void print_coefficients(const char *name, Function f)
{
    int n;
    double a0 = fourier_a(f, 0);

    if (fabs(a0) < 1e-9)
        a0 = 0.0;

    printf("%s\n", name);
    printf("a0 = % .6f\n", a0);

    for (n = 1; n <= 5; n++) {
        double a = fourier_a(f, n);
        double b = fourier_b(f, n);

        if (fabs(a) < 1e-9)
            a = 0.0;
        if (fabs(b) < 1e-9)
            b = 0.0;

        printf("n = %d: a%d = % .6f, b%d = % .6f\n",
               n, n, a, n, b);
    }
}

void lab11(void)
{
    double product = scalar_product(exp_2x, cosine_x, 0.0, 2.0 * PI);
    double norm = function_norm(one_minus_x2, -1.0, 1.0);

    printf("скалярное произведение exp(2x) и cos(x) на [0, 2*pi]\n");
    printf("численный результат: %.6f\n", product);
    printf("точный результат: 2/5 * (exp(4*pi) - 1) = %.6f\n\n",
           2.0 / 5.0 * (exp(4.0 * PI) - 1.0));

    printf("норма функции 1 - x^2 на [-1, 1]\n");
    printf("численный результат: %.6f\n", norm);
    printf("точный результат: 4/sqrt(15) = %.6f\n\n",
           4.0 / sqrt(15.0));

    draw_graph("res_lab1/lab11_exp_2x.svg", "f(x) = exp(2x)",
               exp_2x, 0.0, 2.0 * PI);
    draw_graph("res_lab1/lab11_cos_x.svg", "f(x) = cos(x)",
               cosine_x, 0.0, 2.0 * PI);
    draw_graph("res_lab1/lab11_one_minus_x2.svg", "f(x) = 1 - x^2",
               one_minus_x2, -1.0, 1.0);
    printf("\n");
}

void lab12(void)
{
    double product = scalar_product(x_squared_plus_one, exp_x, 0.0, 1.0);
    double norm = function_norm(sin_2x, -PI, PI);

    printf("скалярное произведение x^2 + 1 и exp(x) на [0, 1]\n");
    printf("численный результат: %.6f\n", product);
    printf("точный результат: 2*e - 3 = %.6f\n\n",
           2.0 * exp(1.0) - 3.0);

    printf("норма функции sin(2x) на [-pi, pi]\n");
    printf("численный результат: %.6f\n", norm);
    printf("точный результат: sqrt(pi) = %.6f\n\n", sqrt(PI));

    draw_graph("res_lab1/lab12_x2_plus_1.svg", "f(x) = x^2 + 1",
               x_squared_plus_one, 0.0, 1.0);
    draw_graph("res_lab1/lab12_exp_x.svg", "f(x) = exp(x)",
               exp_x, 0.0, 1.0);
    draw_graph("res_lab1/lab12_sin_2x.svg", "f(x) = sin(2x)",
               sin_2x, -PI, PI);
    printf("\n");
}

static void lab1_part_a(void)
{
    print_coefficients("чётная функция f(x) = x^2:", even_function);
    printf("для чётной функции все коэффициенты b равны нулю.\n\n");
    print_coefficients("нечётная функция f(x) = x:", odd_function);
    printf("для нечётной функции a0 и все коэффициенты a равны нулю.\n");
}

void lab1(void)
{
    lab11();
    lab12();
    lab1_part_a();
}
