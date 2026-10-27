#ifndef FURIE_H
#define FURIE_H

typedef double (*Function)(double x);

double scalar_product(Function f, Function g, double left, double right);
double function_norm(Function f, double left, double right);
double fourier_a(Function f, int n);
double fourier_b(Function f, int n);

#endif
