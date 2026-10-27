#include <stdio.h>

#include "plot.h"

void draw_series_graph(const char *file_name, const char *title,
                       const double *x, const double *first,
                       const double *second, int count)
{
    const double left = 60.0;
    const double top = 40.0;
    const double width = 600.0;
    const double height = 340.0;
    double minimum = first[0];
    double maximum = first[0];
    double x_axis;
    FILE *file;
    int i;

    for (i = 0; i < count; i++) {
        if (first[i] < minimum)
            minimum = first[i];
        if (first[i] > maximum)
            maximum = first[i];
        if (second != NULL && second[i] < minimum)
            minimum = second[i];
        if (second != NULL && second[i] > maximum)
            maximum = second[i];
    }
    if (minimum > 0.0)
        minimum = 0.0;
    if (maximum - minimum < 1e-12)
        maximum = minimum + 1.0;
    else
        maximum += (maximum - minimum) * 0.08;

    file = fopen(file_name, "w");
    if (file == NULL) {
        printf("не удалось создать график %s\n", file_name);
        return;
    }

    x_axis = top + maximum / (maximum - minimum) * height;
    fprintf(file, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"700\" height=\"430\">\n");
    fprintf(file, "<rect width=\"700\" height=\"430\" fill=\"white\"/>\n");
    fprintf(file, "<text x=\"350\" y=\"25\" text-anchor=\"middle\" font-family=\"arial\" font-size=\"18\">%s</text>\n", title);
    fprintf(file, "<line x1=\"60\" y1=\"%.2f\" x2=\"660\" y2=\"%.2f\" stroke=\"black\"/>\n", x_axis, x_axis);
    fprintf(file, "<line x1=\"60\" y1=\"40\" x2=\"60\" y2=\"380\" stroke=\"black\"/>\n");

    for (i = 0; i < count; i++) {
        double screen_x = left + (x[i] - x[0]) /
                          (x[count - 1] - x[0]) * width;
        double screen_y = top + (maximum - first[i]) /
                          (maximum - minimum) * height;
        fprintf(file, "<line x1=\"%.2f\" y1=\"%.2f\" x2=\"%.2f\" y2=\"%.2f\" stroke=\"blue\" stroke-width=\"2\"/>\n",
                screen_x, x_axis, screen_x, screen_y);
        fprintf(file, "<circle cx=\"%.2f\" cy=\"%.2f\" r=\"3\" fill=\"blue\"/>\n",
                screen_x, screen_y);
    }

    if (second != NULL) {
        for (i = 0; i < count; i++) {
            double screen_x = left + (x[i] - x[0]) /
                              (x[count - 1] - x[0]) * width + 2.0;
            double screen_y = top + (maximum - second[i]) /
                              (maximum - minimum) * height;
            fprintf(file, "<circle cx=\"%.2f\" cy=\"%.2f\" r=\"3\" fill=\"red\"/>\n",
                    screen_x, screen_y);
        }
    }

    fprintf(file, "<text x=\"60\" y=\"410\" font-family=\"arial\" font-size=\"12\">n = %.0f</text>\n", x[0]);
    fprintf(file, "<text x=\"600\" y=\"410\" font-family=\"arial\" font-size=\"12\">n = %.0f</text>\n", x[count - 1]);
    fprintf(file, "</svg>\n");
    fclose(file);
    printf("график сохранён в %s\n", file_name);
}

static void draw_cross(FILE *file, double x, double y)
{
    fprintf(file, "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"red\" stroke-width=\"3\"/>\n",
            x - 6.0, y - 6.0, x + 6.0, y + 6.0);
    fprintf(file, "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"red\" stroke-width=\"3\"/>\n",
            x - 6.0, y + 6.0, x + 6.0, y - 6.0);
}

void draw_pole_zero_graph(const char *file_name)
{
    const double center_x = 350.0;
    const double center_y = 220.0;
    const double scale = 150.0;
    FILE *file = fopen(file_name, "w");

    if (file == NULL) {
        printf("не удалось создать график %s\n", file_name);
        return;
    }

    fprintf(file, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"700\" height=\"450\">\n");
    fprintf(file, "<rect width=\"700\" height=\"450\" fill=\"white\"/>\n");
    fprintf(file, "<text x=\"350\" y=\"25\" text-anchor=\"middle\" font-family=\"arial\" font-size=\"18\">нули и полюсы</text>\n");
    fprintf(file, "<line x1=\"80\" y1=\"220\" x2=\"620\" y2=\"220\" stroke=\"black\"/>\n");
    fprintf(file, "<line x1=\"350\" y1=\"45\" x2=\"350\" y2=\"395\" stroke=\"black\"/>\n");
    fprintf(file, "<circle cx=\"350\" cy=\"220\" r=\"150\" fill=\"none\" stroke=\"gray\" stroke-dasharray=\"5,5\"/>\n");
    fprintf(file, "<circle cx=\"350\" cy=\"220\" r=\"7\" fill=\"white\" stroke=\"blue\" stroke-width=\"3\"/>\n");
    fprintf(file, "<text x=\"360\" y=\"210\" font-family=\"arial\" font-size=\"14\" fill=\"blue\">2 нуля</text>\n");
    draw_cross(file, center_x + 0.4 * scale, center_y);
    draw_cross(file, center_x + 0.8 * scale, center_y);
    fprintf(file, "<text x=\"405\" y=\"245\" font-family=\"arial\" font-size=\"13\">0.4</text>\n");
    fprintf(file, "<text x=\"465\" y=\"245\" font-family=\"arial\" font-size=\"13\">0.8</text>\n");
    fprintf(file, "<text x=\"505\" y=\"80\" font-family=\"arial\" font-size=\"13\" fill=\"gray\">единичная окружность</text>\n");
    fprintf(file, "</svg>\n");
    fclose(file);
    printf("график сохранён в %s\n", file_name);
}
