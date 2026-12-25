#include <math.h>
#include <stdint.h>
#include <stdio.h>

#include "lab3.h"
#include "plot.h"

#define PI 3.14159265358979323846
#define MAX_POINTS 2000

typedef double (*signal_function)(double);

static double sinc(double x)
{
    if (fabs(x) < 1e-9) {
        return 1.0;
    }
    return sin(PI * x) / (PI * x);
}

static double test_signal(double t)
{
    return sin(2.0 * PI * 5.0 * t) + 0.5 * sin(2.0 * PI * 12.0 * t);
}

static double sine_signal(double t)
{
    return sin(2.0 * PI * 5.0 * t);
}

static double square_signal(double t)
{
    return sine_signal(t) >= 0.0 ? 1.0 : -1.0;
}

static double saw_signal(double t)
{
    double phase = 5.0 * t;
    return 2.0 * (phase - floor(phase + 0.5));
}

static int make_signal(signal_function signal, double duration, double fs,
                       double *time, double *values)
{
    int i;
    int count = (int)(duration * fs);

    for (i = 0; i < count; i++) {
        time[i] = i / fs;
        values[i] = signal(time[i]);
    }
    return count;
}

static void reconstruct_function(signal_function signal, double sample_fs,
                                 const double *time, double *restored,
                                 int point_count, double duration)
{
    double samples[MAX_POINTS];
    int sample_count = (int)(duration * sample_fs) + 1;
    int i;
    int k;

    for (k = 0; k < sample_count; k++) {
        samples[k] = signal(k / sample_fs);
    }

    for (i = 0; i < point_count; i++) {
        restored[i] = 0.0;
        for (k = 0; k < sample_count; k++) {
            restored[i] += samples[k] * sinc(sample_fs * time[i] - k);
        }
    }
}

static double calculate_rmse(const double *first, const double *second,
                             int from, int to)
{
    double sum = 0.0;
    int i;

    for (i = from; i < to; i++) {
        double difference = first[i] - second[i];
        sum += difference * difference;
    }
    return sqrt(sum / (to - from));
}

static int calculate_spectrum(const double *values, int count, double fs,
                              double *frequency, double *power)
{
    int bin_count = count / 2 + 1;
    int k;
    int n;

    for (k = 0; k < bin_count; k++) {
        double real = 0.0;
        double imaginary = 0.0;

        for (n = 0; n < count; n++) {
            double angle = 2.0 * PI * k * n / count;
            real += values[n] * cos(angle);
            imaginary -= values[n] * sin(angle);
        }
        frequency[k] = k * fs / count;
        power[k] = real * real + imaginary * imaginary;
    }
    return bin_count;
}

static double find_band_limit(const double *frequency, const double *power,
                              int count)
{
    double total = 0.0;
    double collected = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        total += power[i];
    }
    for (i = 0; i < count; i++) {
        collected += power[i];
        if (collected >= total * 0.99) {
            return frequency[i];
        }
    }
    return frequency[count - 1];
}

static double near_nyquist_ratio(const double *values, int count, double fs)
{
    double frequency[MAX_POINTS];
    double power[MAX_POINTS];
    double total = 0.0;
    double high = 0.0;
    int spectrum_count;
    int i;

    spectrum_count = calculate_spectrum(values, count, fs, frequency, power);
    for (i = 1; i < spectrum_count; i++) {
        total += power[i];
        if (frequency[i] >= 0.8 * fs / 2.0) {
            high += power[i];
        }
    }
    return total == 0.0 ? 0.0 : high / total;
}

static const char *risk_name(double ratio)
{
    if (ratio < 0.05) {
        return "низкий";
    }
    if (ratio < 0.15) {
        return "средний";
    }
    return "высокий";
}

static int read_ecg(const char *file_name, double *values, int limit)
{
    FILE *file = fopen(file_name, "rb");
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (count < limit) {
        unsigned char bytes[2];
        int16_t sample;

        if (fread(bytes, 1, 2, file) != 2) {
            break;
        }
        sample = (int16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8));
        values[count] = sample / 200.0;
        count++;
    }

    fclose(file);
    return count;
}

static int downsample(const double *source, int source_count, int step,
                      double *result)
{
    int count = 0;
    int i;

    for (i = 0; i < source_count; i += step) {
        result[count++] = source[i];
    }
    return count;
}

static void reconstruct_samples(const double *samples, int sample_count,
                                double sample_fs, const double *time,
                                double *restored, int point_count)
{
    int i;
    int k;

    for (i = 0; i < point_count; i++) {
        restored[i] = 0.0;
        for (k = 0; k < sample_count; k++) {
            restored[i] += samples[k] * sinc(sample_fs * time[i] - k);
        }
    }
}

static void part_a(void)
{
    double time[MAX_POINTS];
    double original[MAX_POINTS];
    double restored[MAX_POINTS];
    int count = make_signal(test_signal, 2.0, 200.0, time, original);
    double error;

    reconstruct_function(test_signal, 16.0, time, restored, count, 2.0);
    error = calculate_rmse(original, restored, 20, count - 20);

    console_printf("частота дискретизации 16 гц меньше требуемых 24 гц\n");
    console_printf("компонента 12 гц выглядит как 4 гц, ошибка %.4f\n", error);
    draw_series_graph("res_lab3/a_aliasing.svg",
                      "наложение спектров при 16 гц",
                      time, original, restored, count);
}

static void part_b(void)
{
    double time[MAX_POINTS];
    double values[MAX_POINTS];
    double frequency[MAX_POINTS];
    double power[MAX_POINTS];
    int count = make_signal(test_signal, 2.0, 200.0, time, values);
    int spectrum_count = calculate_spectrum(values, count, 200.0,
                                            frequency, power);
    double limit = find_band_limit(frequency, power, spectrum_count);
    double recommended = ceil(2.4 * limit);

    console_printf("граница спектра по 99 процентам энергии %.1f гц\n", limit);
    console_printf("подходящая частота дискретизации %.0f гц\n", recommended);
    draw_series_graph("res_lab3/b_spectrum.svg", "спектр тестового сигнала",
                      frequency, power, NULL, spectrum_count);
}

static void part_c(void)
{
    const double rates[] = {30.0, 50.0, 80.0};
    double time[MAX_POINTS];
    double original[MAX_POINTS];
    double restored[MAX_POINTS];
    int count = make_signal(test_signal, 2.0, 200.0, time, original);
    int i;

    for (i = 0; i < 3; i++) {
        double error;
        reconstruct_function(test_signal, rates[i], time, restored, count, 2.0);
        error = calculate_rmse(original, restored, 20, count - 20);
        console_printf("при %.0f гц ошибка восстановления %.4f\n", rates[i], error);
    }

    reconstruct_function(test_signal, 50.0, time, restored, count, 2.0);
    draw_series_graph("res_lab3/c_reconstruction.svg",
                      "восстановление при 50 гц",
                      time, original, restored, count);
}

static void draw_wave(signal_function signal, const char *file_name,
                      const char *title, const char *name)
{
    double time[MAX_POINTS];
    double original[MAX_POINTS];
    double restored[MAX_POINTS];
    int count = make_signal(signal, 1.0, 400.0, time, original);
    double error;

    reconstruct_function(signal, 40.0, time, restored, count, 1.0);
    error = calculate_rmse(original, restored, 40, count - 40);
    console_printf("%s, ошибка при 40 гц %.4f\n", name, error);
    draw_series_graph(file_name, title, time, original, restored, count);
}

static void part_d(void)
{
    draw_wave(sine_signal, "res_lab3/d_sine.svg",
              "восстановление синусоиды", "синусоида");
    draw_wave(square_signal, "res_lab3/d_square.svg",
              "восстановление прямоугольного сигнала", "прямоугольный сигнал");
    draw_wave(saw_signal, "res_lab3/d_saw.svg",
              "восстановление пилообразного сигнала", "пилообразный сигнал");
    console_printf("скачки восстанавливаются неточно, потому что их спектр не ограничен\n");
}

static void part_e(void)
{
    double ecg[MAX_POINTS];
    double time[MAX_POINTS];
    double samples_50[MAX_POINTS];
    double samples_25[MAX_POINTS];
    double restored_50[MAX_POINTS];
    double restored_25[MAX_POINTS];
    double frequency[MAX_POINTS];
    double power[MAX_POINTS];
    int count = read_ecg("data/a01_10s.dat", ecg, 1000);
    int count_50;
    int count_25;
    int spectrum_count;
    int i;
    double ratio_100;
    double ratio_50;
    double ratio_25;

    if (count == 0) {
        console_printf("не удалось открыть data/a01_10s.dat\n");
        return;
    }

    for (i = 0; i < count; i++) {
        time[i] = i / 100.0;
    }
    count_50 = downsample(ecg, count, 2, samples_50);
    count_25 = downsample(ecg, count, 4, samples_25);
    reconstruct_samples(samples_50, count_50, 50.0, time, restored_50, count);
    reconstruct_samples(samples_25, count_25, 25.0, time, restored_25, count);

    console_printf("запись a01: прочитано %d отсчетов, частота 100 гц\n", count);
    console_printf("ошибка после снижения до 50 гц %.4f мв\n",
           calculate_rmse(ecg, restored_50, 50, count - 50));
    console_printf("ошибка после снижения до 25 гц %.4f мв\n",
           calculate_rmse(ecg, restored_25, 50, count - 50));

    ratio_100 = near_nyquist_ratio(ecg, count, 100.0);
    ratio_50 = near_nyquist_ratio(samples_50, count_50, 50.0);
    ratio_25 = near_nyquist_ratio(samples_25, count_25, 25.0);
    console_printf("риск при 100 гц %s, энергия у найквиста %.1f процента\n",
           risk_name(ratio_100), ratio_100 * 100.0);
    console_printf("риск при 50 гц %s, энергия у найквиста %.1f процента\n",
           risk_name(ratio_50), ratio_50 * 100.0);
    console_printf("риск при 25 гц %s, энергия у найквиста %.1f процента\n",
           risk_name(ratio_25), ratio_25 * 100.0);
    console_printf("по готовым отсчетам нельзя строго доказать отсутствие наложения спектров\n");

    draw_series_graph("res_lab3/ecg_reconstruction_25hz.svg",
                      "экг и восстановление после 25 гц",
                      time, ecg, restored_25, 300);
    spectrum_count = calculate_spectrum(ecg, count, 100.0, frequency, power);
    draw_series_graph("res_lab3/ecg_spectrum.svg", "спектр записи экг a01",
                      frequency, power, NULL, spectrum_count);
}

void lab3(void)
{
    part_a();
    part_b();
    part_c();
    part_d();
    part_e();
}
