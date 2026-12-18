#ifndef PLOT_H
#define PLOT_H

void draw_series_graph(const char *file_name, const char *title,
                       const double *x, const double *first,
                       const double *second, int count);
void draw_pole_zero_graph(const char *file_name);

#endif
