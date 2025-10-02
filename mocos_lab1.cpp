#include <iostream>
#include <cmath>
#include <vector>
#include <functional>

const double PI = 3.14159265358979323846;

double f(double x) {
    return 3.0 * std::sin(3.0 * PI * x);
}

template<class Func>
double integrate_simpson(Func func, double a, double b, int steps = 10000) {
    if (steps % 2 == 1) ++steps; 
    double h = (b - a) / steps;
    double s = func(a) + func(b);

    for (int i = 1; i < steps; ++i) {
        double x = a + i * h;
        s += (i % 2 == 0 ? 2.0 : 4.0) * func(x);
    }
    return s * h / 3.0;
}

double a_k(int k) {
    auto integrand = [k](double x) {
        return f(x) * std::cos(k * x);
        };
    return (2.0 / PI) * integrate_simpson(integrand, 0.0, PI);
}

double b_k(int k) {
    auto integrand = [k](double x) {
        return f(x) * std::sin(k * x);
        };
    return (2.0 / PI) * integrate_simpson(integrand, 0.0, PI);
}

int main() {
    const int N = 10;

    double a0 = a_k(0);
    std::cout << "Fourier coefficients for f(x)=3*sin(3π x):\n";
    std::cout << "a0 = " << a0 << "\n";

    for (int k = 1; k <= N; ++k) {
        double ak = a_k(k);
        double bk = b_k(k);
        std::cout << "a" << k << " = " << ak << ", b" << k << " = " << bk << "\n";
    }

    return 0;
}
