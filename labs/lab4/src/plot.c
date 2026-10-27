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
    double y_axis;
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

    if (maximum - minimum < 1e-12) {
        minimum -= 1.0;
        maximum += 1.0;
    } else {
        double padding = (maximum - minimum) * 0.05;
        minimum -= padding;
        maximum += padding;
    }

    file = fopen(file_name, "w");
    if (file == NULL) {
        printf("не удалось создать график %s\n", file_name);
        return;
    }

    x_axis = top + maximum / (maximum - minimum) * height;
    if (x_axis < top || x_axis > top + height)
        x_axis = top + height;

    y_axis = left - x[0] / (x[count - 1] - x[0]) * width;
    if (y_axis < left || y_axis > left + width)
        y_axis = left;

    fprintf(file, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"700\" height=\"430\">\n");
    fprintf(file, "<rect width=\"700\" height=\"430\" fill=\"white\"/>\n");
    fprintf(file, "<text x=\"350\" y=\"25\" text-anchor=\"middle\" font-family=\"arial\" font-size=\"18\">%s</text>\n", title);
    fprintf(file, "<line x1=\"60\" y1=\"%.2f\" x2=\"660\" y2=\"%.2f\" stroke=\"black\"/>\n", x_axis, x_axis);
    fprintf(file, "<line x1=\"%.2f\" y1=\"40\" x2=\"%.2f\" y2=\"380\" stroke=\"black\"/>\n", y_axis, y_axis);
    fprintf(file, "<polyline fill=\"none\" stroke=\"blue\" stroke-width=\"2\" points=\"");

    for (i = 0; i < count; i++) {
        double screen_x = left + (x[i] - x[0]) /
                          (x[count - 1] - x[0]) * width;
        double screen_y = top + (maximum - first[i]) /
                          (maximum - minimum) * height;
        fprintf(file, "%.2f,%.2f ", screen_x, screen_y);
    }
    fprintf(file, "\"/>\n");

    if (second != NULL) {
        fprintf(file, "<polyline fill=\"none\" stroke=\"red\" stroke-width=\"1.5\" points=\"");
        for (i = 0; i < count; i++) {
            double screen_x = left + (x[i] - x[0]) /
                              (x[count - 1] - x[0]) * width;
            double screen_y = top + (maximum - second[i]) /
                              (maximum - minimum) * height;
            fprintf(file, "%.2f,%.2f ", screen_x, screen_y);
        }
        fprintf(file, "\"/>\n");
    }

    fprintf(file, "<text x=\"60\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", x[0]);
    fprintf(file, "<text x=\"600\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", x[count - 1]);
    fprintf(file, "</svg>\n");
    fclose(file);

    printf("график сохранён в %s\n", file_name);
}
