#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double f(double x) {
    return sqrt(x) - 2 * cos((M_PI / 2.0) * x);
}

double df(double x) {
    return (1.0 / (2.0 * sqrt(x))) + M_PI * sin((M_PI / 2.0) * x);
}

double phi(double x) {
    double val = sqrt(x) / 2.0;
    if (val > 1.0) val = 1.0;
    if (val < -1.0) val = -1.0;
    return (2.0 / M_PI) * acos(val);
}

void bisection(double a, double b, double eps) {
    int step = 0;
    double x;
    
    if (f(a) * f(b) >= 0) {
        printf("| Bisection      | Error (Bad Interval) |   -   |\n");
        return;
    }

    while ((b - a) >= eps) {
        step++;
        x = (a + b) / 2.0;
        if (f(x) == 0.0) break;
        if (f(x) * f(a) < 0)
            b = x;
        else
            a = x;
    }
    printf("| Bisection      | %12.8f         | %5d |\n", (a + b) / 2.0, step);
}

void simple_iteration(double x0, double eps) {
    int step = 0;
    double x = x0, x_next;
    
    do {
        step++;
        x_next = phi(x);
        if (fabs(x_next - x) < eps) break;
        x = x_next;
        if (step > 1000) break; 
    } while (1);
    
    printf("| Simple Iter.   | %12.8f         | %5d |\n", x_next, step);
}

void chord_method(double a, double b, double eps) {
    int step = 0;
    double x = a, x_prev;
    
    do {
        step++;
        x_prev = x;
        x = a - f(a) * (b - a) / (f(b) - f(a));
        
        if (f(a) * f(x) < 0) {
            b = x;
        } else {
            a = x;
        }
    } while (fabs(x - x_prev) > eps && step < 1000);

    printf("| Chord Method   | %12.8f         | %5d |\n", x, step);
}

void newton_method(double x0, double eps) {
    int step = 0;
    double x = x0, h;
    
    do {
        step++;
        double der = df(x);
        if (fabs(der) < 1e-9) break; 
        
        h = f(x) / der;
        x = x - h;
    } while (fabs(h) > eps && step < 1000);
    
    printf("| Newton (Tang)  | %12.8f         | %5d |\n", x, step);
}

void secant_method(double x0, double x1, double eps) {
    int step = 0;
    double x_curr = x1;
    double x_prev = x0;
    double x_next, d;
    
    do {
        step++;
        if (fabs(f(x_curr) - f(x_prev)) < 1e-9) break;

        x_next = x_curr - f(x_curr) * (x_curr - x_prev) / (f(x_curr) - f(x_prev));
        d = x_next - x_curr;
        
        x_prev = x_curr;
        x_curr = x_next;
    } while (fabs(d) > eps && step < 1000);
    
    printf("| Secant Method  | %12.8f         | %5d |\n", x_curr, step);
}

int main() {
    double a = 0.0, b = 1.0; 
    double eps = 1e-6;
    double start_point = 0.5; 

    printf("Equation: sqrt(x) - 2*cos(pi*x/2) = 0\n");
    printf("Interval: [%.1f, %.1f], Eps: %g\n\n", a, b, eps);
    printf("| Method         | Root                 | Steps |\n");
    printf("|----------------|----------------------|-------|\n");

    bisection(a, b, eps);
    simple_iteration(start_point, eps);
    chord_method(a, b, eps);
    newton_method(start_point, eps);
    secant_method(a, b, eps); 

    printf("|----------------|----------------------|-------|\n");

    return 0;
}