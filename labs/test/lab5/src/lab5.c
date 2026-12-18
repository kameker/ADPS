#include <math.h>
#include <stdio.h>

#include "lab5.h"
#include "plot.h"

#define POINTS 20

static double max_difference(const double *first, const double *second,
                             int count)
{
    double maximum = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        double difference = fabs(first[i] - second[i]);
        if (difference > maximum) {
            maximum = difference;
        }
    }
    return maximum;
}

static void part_a(void)
{
    double n[POINTS];
    double exponential[POINTS];
    double moving_average[POINTS] = {0.0};
    int i;

    for (i = 0; i < POINTS; i++) {
        n[i] = i;
        exponential[i] = pow(0.7, i);
    }
    moving_average[0] = 1.0 / 3.0;
    moving_average[1] = 1.0 / 3.0;
    moving_average[2] = 1.0 / 3.0;

    printf("фильтр 1: h1(z) = 1 / (1 - 0.7z^-1)\n");
    printf("ряд фильтра 1: 1 + 0.7z^-1 + 0.49z^-2 + ...\n");
    printf("область сходимости фильтра 1: |z| > 0.7\n");
    printf("фильтр 2: h2(z) = (1 + z^-1 + z^-2) / 3\n");
    printf("область сходимости фильтра 2: |z| > 0\n");
    printf("у ких-фильтра область ограничена только нулём, у бих-фильтра — полюсом 0.7\n");

    draw_series_graph("res_lab5/a_filter_impulses.svg",
                      "импульсы: экспонента синий, среднее красный",
                      n, exponential, moving_average, POINTS);
}

static void part_b(void)
{
    double n[POINTS];
    double calculated[POINTS];
    double modeled[POINTS];
    double input[POINTS] = {0.0};
    int i;

    printf("нули системы: z = 0 кратности 2\n");
    printf("полюсы системы: z = 0.4 и z = 0.8\n");
    printf("возможные области сходимости: |z| > 0.8, 0.4 < |z| < 0.8, 0 < |z| < 0.4\n");
    printf("причинная система: |z| > 0.8\n");
    printf("устойчивая система: |z| > 0.8\n");
    printf("одновременно причинная и устойчивая система: |z| > 0.8\n");
    printf("импульсная характеристика: h[n] = 2·0.8^n - 0.4^n при n >= 0\n");

    input[0] = 1.0;
    for (i = 0; i < POINTS; i++) {
        n[i] = i;
        calculated[i] = 2.0 * pow(0.8, i) - pow(0.4, i);
        modeled[i] = input[i];
        if (i >= 1) {
            modeled[i] += 1.2 * modeled[i - 1];
        }
        if (i >= 2) {
            modeled[i] -= 0.32 * modeled[i - 2];
        }
    }

    for (i = 0; i < 6; i++) {
        printf("n = %d, расчёт %.6f, модель %.6f\n",
               i, calculated[i], modeled[i]);
    }
    printf("максимальная ошибка моделирования %.12f\n",
           max_difference(calculated, modeled, POINTS));

    draw_pole_zero_graph("res_lab5/b_poles_zeros.svg");
    draw_series_graph("res_lab5/b_impulse_check.svg",
                      "импульс: расчёт синий, модель красный",
                      n, calculated, modeled, POINTS);
}

static void part_c(void)
{
    double n[POINTS];
    double first_filter[POINTS];
    double second_filter[3] = {1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0};
    double convolution[POINTS];
    double from_transfer[POINTS];
    int i;
    int k;

    for (i = 0; i < POINTS; i++) {
        n[i] = i;
        first_filter[i] = pow(0.7, i);
        convolution[i] = 0.0;
        for (k = 0; k < 3; k++) {
            if (i >= k) {
                convolution[i] += second_filter[k] * first_filter[i - k];
            }
        }

        from_transfer[i] = i < 3 ? 1.0 / 3.0 : 0.0;
        if (i >= 1) {
            from_transfer[i] += 0.7 * from_transfer[i - 1];
        }
    }

    printf("каскад: hc(z) = (1 + z^-1 + z^-2) / (3(1 - 0.7z^-1))\n");
    for (i = 0; i < 4; i++) {
        printf("каскад n = %d, h[n] = %.6f\n", i, convolution[i]);
    }
    printf("ошибка между свёрткой и произведением передаточных функций %.12f\n",
           max_difference(convolution, from_transfer, POINTS));
    printf("для длинных последовательностей z-преобразование упрощает анализ каскада\n");

    draw_series_graph("res_lab5/c_cascade_impulse.svg",
                      "каскад: свёртка синий, z-преобразование красный",
                      n, convolution, from_transfer, POINTS);
}

void lab5(void)
{
    part_a();
    part_b();
    part_c();
}
