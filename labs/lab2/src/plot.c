#include <stdio.h>

#include "plot.h"

void draw_graph(const char *file_name, const char *title,
                Function f, double left, double right)
{
    const int points = 500;
    const double graph_left = 60.0;
    const double graph_top = 40.0;
    const double graph_width = 600.0;
    const double graph_height = 340.0;
    double minimum = f(left);
    double maximum = minimum;
    double x_axis;
    double y_axis;
    FILE *file;
    int i;

    for (i = 1; i <= points; i++) {
        double x = left + (right - left) * i / points;
        double y = f(x);

        if (y < minimum)
            minimum = y;
        if (y > maximum)
            maximum = y;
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

    x_axis = graph_top + maximum / (maximum - minimum) * graph_height;
    if (x_axis < graph_top || x_axis > graph_top + graph_height)
        x_axis = graph_top + graph_height;

    y_axis = graph_left - left / (right - left) * graph_width;
    if (y_axis < graph_left || y_axis > graph_left + graph_width)
        y_axis = graph_left;

    fprintf(file, "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n");
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" ");
    fprintf(file, "width=\"700\" height=\"430\">\n");
    fprintf(file, "<rect width=\"700\" height=\"430\" fill=\"white\"/>\n");
    fprintf(file, "<text x=\"350\" y=\"25\" text-anchor=\"middle\" ");
    fprintf(file, "font-family=\"arial\" font-size=\"18\">%s</text>\n", title);
    fprintf(file, "<line x1=\"60\" y1=\"%.2f\" x2=\"660\" y2=\"%.2f\" ",
            x_axis, x_axis);
    fprintf(file, "stroke=\"black\"/>\n");
    fprintf(file, "<line x1=\"%.2f\" y1=\"40\" x2=\"%.2f\" y2=\"380\" ",
            y_axis, y_axis);
    fprintf(file, "stroke=\"black\"/>\n");
    fprintf(file, "<polyline fill=\"none\" stroke=\"blue\" stroke-width=\"2\" points=\"");

    for (i = 0; i <= points; i++) {
        double x = left + (right - left) * i / points;
        double y = f(x);
        double screen_x = graph_left + (x - left) / (right - left) * graph_width;
        double screen_y = graph_top + (maximum - y) / (maximum - minimum) * graph_height;

        fprintf(file, "%.2f,%.2f ", screen_x, screen_y);
    }

    fprintf(file, "\"/>\n");
    fprintf(file, "<text x=\"60\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", left);
    fprintf(file, "<text x=\"600\" y=\"410\" font-family=\"arial\" font-size=\"12\">x = %.2f</text>\n", right);
    fprintf(file, "</svg>\n");
    fclose(file);

    printf("график сохранён в %s\n", file_name);
}
