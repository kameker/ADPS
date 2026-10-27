#include <math.h>
#include <stdio.h>

#include "lab4.h"
#include "plot.h"

#define PI 3.14159265358979323846
#define FS 500.0
#define SIGNAL_COUNT 2000
#define MAX_POINTS 5000

static void make_input(double *time, double *signal, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        time[i] = i / FS;
        signal[i] = sin(2.0 * PI * 2.0 * time[i])
                  + 0.8 * sin(2.0 * PI * 8.0 * time[i])
                  + 0.5 * sin(2.0 * PI * 25.0 * time[i]);
    }
}

static void make_sine(double *signal, int count, double frequency)
{
    int i;

    for (i = 0; i < count; i++) {
        signal[i] = sin(2.0 * PI * frequency * i / FS);
    }
}

static double rms(const double *values, int from, int to)
{
    double sum = 0.0;
    int i;

    for (i = from; i < to; i++) {
        sum += values[i] * values[i];
    }
    return sqrt(sum / (to - from));
}

static int spectrum(const double *values, int count, double *frequency,
                    double *amplitude)
{
    int bins = count / 2 + 1;
    int k;
    int n;

    for (k = 0; k < bins; k++) {
        double real = 0.0;
        double imaginary = 0.0;

        for (n = 0; n < count; n++) {
            double angle = 2.0 * PI * k * n / count;
            real += values[n] * cos(angle);
            imaginary -= values[n] * sin(angle);
        }
        frequency[k] = k * FS / count;
        amplitude[k] = 2.0 * sqrt(real * real + imaginary * imaginary) / count;
    }
    return bins;
}

static double amplitude_at(const double *values, int count, double frequency)
{
    int k = (int)round(frequency * count / FS);
    double real = 0.0;
    double imaginary = 0.0;
    int n;

    for (n = 0; n < count; n++) {
        double angle = 2.0 * PI * k * n / count;
        real += values[n] * cos(angle);
        imaginary -= values[n] * sin(angle);
    }
    return 2.0 * sqrt(real * real + imaginary * imaginary) / count;
}

static void draw_spectrum(const char *file_name, const char *title,
                          const double *input, const double *output, int count)
{
    double frequency[MAX_POINTS];
    double input_amplitude[MAX_POINTS];
    double output_frequency[MAX_POINTS];
    double output_amplitude[MAX_POINTS];
    int bins = spectrum(input, count, frequency, input_amplitude);
    int shown = bins;

    spectrum(output, count, output_frequency, output_amplitude);
    while (shown > 1 && frequency[shown - 1] > 60.0) {
        shown--;
    }
    draw_series_graph(file_name, title, frequency, input_amplitude,
                      output_amplitude, shown);
}

static void rc_filter(const double *input, double *output, int count,
                      double cutoff)
{
    double tau = 1.0 / (2.0 * PI * cutoff);
    double alpha = 1.0 - exp(-1.0 / (FS * tau));
    int i;

    output[0] = alpha * input[0];
    for (i = 1; i < count; i++) {
        output[i] = output[i - 1] + alpha * (input[i] - output[i - 1]);
    }
}

static void rlc_filter(const double *input, double *output, int count,
                       double resistance, double inductance,
                       double capacitance)
{
    double velocity = 0.0;
    double dt = 1.0 / FS;
    int i;

    output[0] = 0.0;
    for (i = 1; i < count; i++) {
        double acceleration = (input[i - 1] - output[i - 1]
                              - resistance * capacitance * velocity)
                              / (inductance * capacitance);
        velocity += dt * acceleration;
        output[i] = output[i - 1] + dt * velocity;
    }
}

static void moving_average(const double *input, double *output, int count,
                           int window)
{
    double sum = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        sum += input[i];
        if (i >= window) {
            sum -= input[i - window];
        }
        output[i] = sum / (i + 1 < window ? i + 1 : window);
    }
}

static void exponential_filter(const double *input, double *output, int count,
                               double coefficient)
{
    int i;

    output[0] = (1.0 - coefficient) * input[0];
    for (i = 1; i < count; i++) {
        output[i] = (1.0 - coefficient) * input[i]
                  + coefficient * output[i - 1];
    }
}

static int convolve(const double *first, int first_count,
                    const double *second, int second_count, double *result)
{
    int result_count = first_count + second_count - 1;
    int i;
    int j;

    for (i = 0; i < result_count; i++) {
        result[i] = 0.0;
    }
    for (i = 0; i < first_count; i++) {
        for (j = 0; j < second_count; j++) {
            result[i + j] += first[i] * second[j];
        }
    }
    return result_count;
}

static void fir_filter(const double *input, int count, const double *impulse,
                       int impulse_count, double *output)
{
    int i;
    int k;

    for (i = 0; i < count; i++) {
        output[i] = 0.0;
        for (k = 0; k < impulse_count; k++) {
            if (i >= k) {
                output[i] += impulse[k] * input[i - k];
            }
        }
    }
}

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
    double time[SIGNAL_COUNT];
    double input[SIGNAL_COUNT];
    double output[SIGNAL_COUNT];
    double sine[SIGNAL_COUNT];
    double sine_output[SIGNAL_COUNT];
    double impulse[200] = {0.0};
    double impulse_output[200];
    double impulse_time[200];
    double ratio;
    int i;

    make_input(time, input, SIGNAL_COUNT);
    rc_filter(input, output, SIGNAL_COUNT, 10.0);
    make_sine(sine, SIGNAL_COUNT, 10.0);
    rc_filter(sine, sine_output, SIGNAL_COUNT, 10.0);
    ratio = rms(sine_output, SIGNAL_COUNT / 2, SIGNAL_COUNT)
          / rms(sine, SIGNAL_COUNT / 2, SIGNAL_COUNT);

    printf("rc-фильтр: частота среза 10 гц, отношение мощностей %.3f\n",
           ratio * ratio);
    draw_spectrum("res_lab4/a_rc_spectrum.svg",
                  "rc-фильтр: вход синий, выход красный",
                  input, output, SIGNAL_COUNT);

    impulse[0] = 1.0;
    rc_filter(impulse, impulse_output, 200, 10.0);
    for (i = 0; i < 200; i++) {
        impulse_time[i] = i / FS;
    }
    draw_series_graph("res_lab4/a_rc_impulse.svg",
                      "импульсная характеристика rc-фильтра",
                      impulse_time, impulse_output, NULL, 200);
    printf("импульсная характеристика получена подачей единичного импульса\n");
}

static void part_b(void)
{
    const double cutoff = 10.0;
    const double capacitance = 0.0001;
    const double inductance = 1.0 /
                              (4.0 * PI * PI * cutoff * cutoff * capacitance);
    const double resistance = sqrt(2.0 * inductance / capacitance);
    double time[SIGNAL_COUNT];
    double input[SIGNAL_COUNT];
    double output[SIGNAL_COUNT];
    double sine[SIGNAL_COUNT];
    double sine_output[SIGNAL_COUNT];
    double ratio;

    make_input(time, input, SIGNAL_COUNT);
    rlc_filter(input, output, SIGNAL_COUNT, resistance, inductance, capacitance);
    make_sine(sine, SIGNAL_COUNT, cutoff);
    rlc_filter(sine, sine_output, SIGNAL_COUNT,
               resistance, inductance, capacitance);
    ratio = rms(sine_output, SIGNAL_COUNT / 2, SIGNAL_COUNT)
          / rms(sine, SIGNAL_COUNT / 2, SIGNAL_COUNT);

    printf("rlc-фильтр: частота среза 10 гц, отношение мощностей %.3f\n",
           ratio * ratio);
    draw_spectrum("res_lab4/b_rlc_spectrum.svg",
                  "rlc-фильтр: вход синий, выход красный",
                  input, output, SIGNAL_COUNT);
}

static void part_c(void)
{
    double time[SIGNAL_COUNT];
    double input[SIGNAL_COUNT];
    double output_5[SIGNAL_COUNT];
    double output_20[SIGNAL_COUNT];
    double input_25;

    make_input(time, input, SIGNAL_COUNT);
    moving_average(input, output_5, SIGNAL_COUNT, 5);
    moving_average(input, output_20, SIGNAL_COUNT, 20);
    input_25 = amplitude_at(input, SIGNAL_COUNT, 25.0);

    printf("скользящее среднее 5 отсчётов: амплитуда 25 гц уменьшена в %.3f раза\n",
           amplitude_at(output_5, SIGNAL_COUNT, 25.0) / input_25);
    printf("скользящее среднее 20 отсчётов: амплитуда 25 гц уменьшена в %.3f раза\n",
           amplitude_at(output_20, SIGNAL_COUNT, 25.0) / input_25);
    draw_spectrum("res_lab4/c_moving_average_spectrum.svg",
                  "скользящее среднее: вход синий, окно 20 красный",
                  input, output_20, SIGNAL_COUNT);
    draw_series_graph("res_lab4/c_moving_average_signal.svg",
                      "сигнал: вход синий, окно 20 красный",
                      time, input, output_20, 500);
}

static void part_d(void)
{
    double time[SIGNAL_COUNT];
    double input[SIGNAL_COUNT];
    double output_07[SIGNAL_COUNT];
    double output_09[SIGNAL_COUNT];
    double impulse_time[80];
    double impulse_07[80];
    double impulse_09[80];
    int i;

    make_input(time, input, SIGNAL_COUNT);
    exponential_filter(input, output_07, SIGNAL_COUNT, 0.7);
    exponential_filter(input, output_09, SIGNAL_COUNT, 0.9);

    printf("экспонента 0.7: амплитуда 25 гц уменьшена в %.3f раза\n",
           amplitude_at(output_07, SIGNAL_COUNT, 25.0)
           / amplitude_at(input, SIGNAL_COUNT, 25.0));
    printf("экспонента 0.9: амплитуда 25 гц уменьшена в %.3f раза\n",
           amplitude_at(output_09, SIGNAL_COUNT, 25.0)
           / amplitude_at(input, SIGNAL_COUNT, 25.0));
    draw_spectrum("res_lab4/d_exponential_spectrum.svg",
                  "экспоненциальный фильтр: вход синий, выход красный",
                  input, output_09, SIGNAL_COUNT);

    for (i = 0; i < 80; i++) {
        impulse_time[i] = i / FS;
        impulse_07[i] = 0.3 * pow(0.7, i);
        impulse_09[i] = 0.1 * pow(0.9, i);
    }
    draw_series_graph("res_lab4/d_exponential_impulse.svg",
                      "импульс: 0.7 синий, 0.9 красный",
                      impulse_time, impulse_07, impulse_09, 80);
}

static void part_e(void)
{
    const int impulse_count = 401;
    const int center = impulse_count / 2;
    const double low = 5.0;
    const double high = 12.0;
    double time[SIGNAL_COUNT];
    double input[SIGNAL_COUNT];
    double output[SIGNAL_COUNT];
    double impulse[401];
    double impulse_time[401];
    int i;

    for (i = 0; i < impulse_count; i++) {
        int n = i - center;
        double ideal;
        double window = 0.54 - 0.46 * cos(2.0 * PI * i /
                                          (impulse_count - 1));

        if (n == 0) {
            ideal = 2.0 * (high - low) / FS;
        } else {
            ideal = (sin(2.0 * PI * high * n / FS)
                    - sin(2.0 * PI * low * n / FS)) / (PI * n);
        }
        impulse[i] = ideal * window;
        impulse_time[i] = n / FS;
    }

    make_input(time, input, SIGNAL_COUNT);
    fir_filter(input, SIGNAL_COUNT, impulse, impulse_count, output);
    printf("полосовой фильтр 5–12 гц: коэффициенты для 2, 8 и 25 гц равны %.3f, %.3f и %.3f\n",
           amplitude_at(output, SIGNAL_COUNT, 2.0)
           / amplitude_at(input, SIGNAL_COUNT, 2.0),
           amplitude_at(output, SIGNAL_COUNT, 8.0)
           / amplitude_at(input, SIGNAL_COUNT, 8.0),
           amplitude_at(output, SIGNAL_COUNT, 25.0)
           / amplitude_at(input, SIGNAL_COUNT, 25.0));
    printf("бесконечная характеристика ограничена 401 отсчётом и окном хэмминга\n");
    draw_series_graph("res_lab4/e_bandpass_impulse.svg",
                      "импульсная характеристика полосового фильтра",
                      impulse_time, impulse, NULL, impulse_count);
    draw_spectrum("res_lab4/e_bandpass_spectrum.svg",
                  "полосовой фильтр: вход синий, выход красный",
                  input, output, SIGNAL_COUNT);
}

static void part_f(void)
{
    const double x[] = {1.0, 2.0, 3.0};
    const double h1[] = {1.0, -0.5};
    const double h2[] = {0.5, 0.25};
    double first[10];
    double second[10];
    double temp1[10];
    double temp2[10];
    double sum_h[2];
    double doubled_x[3];
    int count;
    int i;

    count = convolve(x, 3, h1, 2, first);
    convolve(h1, 2, x, 3, second);
    printf("переместительность свёртки: ошибка %.12f\n",
           max_difference(first, second, count));

    count = convolve(x, 3, h1, 2, temp1);
    count = convolve(temp1, count, h2, 2, first);
    convolve(h1, 2, h2, 2, temp2);
    convolve(x, 3, temp2, 3, second);
    printf("сочетательность свёртки: ошибка %.12f\n",
           max_difference(first, second, count));

    for (i = 0; i < 2; i++) {
        sum_h[i] = h1[i] + h2[i];
    }
    count = convolve(x, 3, sum_h, 2, first);
    convolve(x, 3, h1, 2, temp1);
    convolve(x, 3, h2, 2, temp2);
    for (i = 0; i < count; i++) {
        second[i] = temp1[i] + temp2[i];
    }
    printf("распределительность свёртки: ошибка %.12f\n",
           max_difference(first, second, count));

    for (i = 0; i < 3; i++) {
        doubled_x[i] = 2.0 * x[i];
    }
    count = convolve(doubled_x, 3, h1, 2, first);
    convolve(x, 3, h1, 2, second);
    for (i = 0; i < count; i++) {
        second[i] *= 2.0;
    }
    printf("однородность свёртки: ошибка %.12f\n",
           max_difference(first, second, count));
}

static void part_yo(void)
{
    double time[MAX_POINTS];
    double input[200];
    double h1[5];
    double h2[20];
    double sum_h[20];
    double combined[30];
    double first_stage[MAX_POINTS];
    double series_first[MAX_POINTS];
    double series_second[MAX_POINTS];
    double parallel_first[MAX_POINTS];
    double parallel_second[MAX_POINTS];
    double y1[MAX_POINTS];
    double y2[MAX_POINTS];
    int combined_count;
    int first_stage_count;
    int series_count;
    int parallel_count;
    int i;

    for (i = 0; i < 200; i++) {
        time[i] = i / FS;
        input[i] = sin(2.0 * PI * 8.0 * time[i]);
    }
    for (i = 0; i < 5; i++) {
        h1[i] = 0.2;
    }
    for (i = 0; i < 20; i++) {
        h2[i] = 0.2 * pow(0.8, i);
        sum_h[i] = h2[i] + (i < 5 ? h1[i] : 0.0);
    }

    first_stage_count = convolve(input, 200, h1, 5, first_stage);
    series_count = convolve(first_stage, first_stage_count, h2, 20,
                            series_first);
    combined_count = convolve(h1, 5, h2, 20, combined);
    convolve(input, 200, combined, combined_count, series_second);

    convolve(input, 200, h1, 5, y1);
    parallel_count = convolve(input, 200, h2, 20, y2);
    for (i = 0; i < parallel_count; i++) {
        parallel_first[i] = (i < 204 ? y1[i] : 0.0) + y2[i];
    }
    convolve(input, 200, sum_h, 20, parallel_second);

    printf("последовательное соединение систем: ошибка %.12f\n",
           max_difference(series_first, series_second, series_count));
    printf("параллельное соединение систем: ошибка %.12f\n",
           max_difference(parallel_first, parallel_second, parallel_count));
    draw_series_graph("res_lab4/yo_system_connections.svg",
                      "соединения: последовательное синий, параллельное красный",
                      time, series_first, parallel_first, 200);
}

void lab4(void)
{
    part_a();
    part_b();
    part_c();
    part_d();
    part_e();
    part_f();
    part_yo();
}
