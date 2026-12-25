#include <stdio.h>

#include "lab3.h"
#include "plot.h"

void draw_series_graph(const char *file_name, const char *title,
                       const double *x, const double *first,
                       const double *second, int count)
{
    const double graph_left = 60.0;
    const double graph_top = 40.0;
    const double graph_width = 600.0;
    const double graph_height = 340.0;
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
        console_printf("не удалось создать график %s\n", file_name);
        return;
    }

    x_axis = graph_top + maximum / (maximum - minimum) * graph_height;
    if (x_axis < graph_top || x_axis > graph_top + graph_height)
        x_axis = graph_top + graph_height;

    y_axis = graph_left - x[0] / (x[count - 1] - x[0]) * graph_width;
    if (y_axis < graph_left || y_axis > graph_left + graph_width)
        y_axis = graph_left;

    fprintf(file, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"700\" height=\"430\">\n");
    fprintf(file, "<rect width=\"700\" height=\"430\" fill=\"white\"/>\n");
    fprintf(file, "<text x=\"350\" y=\"25\" text-anchor=\"middle\" font-family=\"arial\" font-size=\"18\">%s</text>\n", title);
    fprintf(file, "<line x1=\"60\" y1=\"%.2f\" x2=\"660\" y2=\"%.2f\" stroke=\"black\"/>\n", x_axis, x_axis);
    fprintf(file, "<line x1=\"%.2f\" y1=\"40\" x2=\"%.2f\" y2=\"380\" stroke=\"black\"/>\n", y_axis, y_axis);
    fprintf(file, "<polyline fill=\"none\" stroke=\"blue\" stroke-width=\"2\" points=\"");

    for (i = 0; i < count; i++) {
        double screen_x = graph_left + (x[i] - x[0]) /
                          (x[count - 1] - x[0]) * graph_width;
        double screen_y = graph_top + (maximum - first[i]) /
                          (maximum - minimum) * graph_height;
        fprintf(file, "%.2f,%.2f ", screen_x, screen_y);
    }
    fprintf(file, "\"/>\n");

    if (second != NULL) {
        fprintf(file, "<polyline fill=\"none\" stroke=\"red\" stroke-width=\"1.5\" points=\"");
        for (i = 0; i < count; i++) {
            double screen_x = graph_left + (x[i] - x[0]) /
                              (x[count - 1] - x[0]) * graph_width;
            double screen_y = graph_top + (maximum - second[i]) /
                              (maximum - minimum) * graph_height;
            fprintf(file, "%.2f,%.2f ", screen_x, screen_y);
        }
        fprintf(file, "\"/>\n");
    }

    fprintf(file, "<text x=\"60\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", x[0]);
    fprintf(file, "<text x=\"600\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", x[count - 1]);
    fprintf(file, "</svg>\n");
    fclose(file);

    console_printf("график сохранён в %s\n", file_name);
}
