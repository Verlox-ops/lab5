#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double f(double x) {
    return 1.0 / pow(sin(2.0 * x), 2);
}

double exact_integral(double a, double b) {
    return 0.5 * (1.0 - 1.0 / sqrt(3.0));
}


double rectangle_left(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += f(a + i * h);
    }
    return sum * h;
}

double rectangle_right(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 1; i <= n; i++) {
        sum += f(a + i * h);
    }
    return sum * h;
}

double rectangle_center(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += f(a + i * h + h / 2.0);
    }
    return sum * h;
}


double trapezoid(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;
    for (int i = 1; i < n; i++) {
        sum += f(a + i * h);
    }
    return sum * h;
}


double simpson(double a, double b, int n) {
    if (n % 2 != 0) n++;
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2.0 * f(x);
        else
            sum += 4.0 * f(x);
    }
    return sum * h / 3.0;
}


typedef double (*IntegrationMethod)(double, double, int);

void integrate_with_precision(const char* name, IntegrationMethod method, double a, double b, double eps, double p) {
    double I_n, I_2n;
    int n = 4;
    int steps = 0;

    I_n = method(a, b, n);

    do {
        n *= 2;
        I_2n = method(a, b, n);
        steps++;

        if (fabs(I_2n - I_n) / pow(2.0, p) <= eps) break;

        I_n = I_2n;

        if (steps > 20) {
             break;
        }
    } while (1);

    double exact = exact_integral(a, b);
    double error = fabs(I_2n - exact);

    printf("| %-15s | %18.10f | %-12d | %15.10f |\n",
           name, I_2n, n, error);
}


int main() {
    double a = M_PI / 8.0;
    double b = M_PI / 6.0;
    double eps = 1e-5;
    double exact_I = exact_integral(a, b);

    printf("================================================================================\n");
    printf("Task 18: Integral of 1/sin^2(2x) from pi/8 to pi/6. Precision: %g\n", eps);
    printf("Exact Value: %18.10f\n", exact_I);
    printf("================================================================================\n");
    printf("| Method          | Calculated Integral  | Partitions (n) | Absolute Error |\n");
    printf("|-----------------|----------------------|----------------|----------------|\n");

    integrate_with_precision("Rect. Left", rectangle_left, a, b, eps, 1.0);

    integrate_with_precision("Rect. Right", rectangle_right, a, b, eps, 1.0);

    integrate_with_precision("Rect. Center", rectangle_center, a, b, eps, 2.0);

    integrate_with_precision("Trapezoid", trapezoid, a, b, eps, 2.0);

    integrate_with_precision("Simpson (Parabol)|", simpson, a, b, eps, 4.0);

    printf("================================================================================\n");

    return 0;
}
