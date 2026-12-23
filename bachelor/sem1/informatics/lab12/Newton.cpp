#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double f(double x)
{
    return 0.1 * x * x - x * log(x);
}

double df(double x)
{
    return 0.2 * x - log(x) - 1;
}

int main()
{
    double a = 1.0;
    double b = 2.0;
    double x = b;
    double e = 0.00001;
    double x0;
    int n = 0;

    cout << "[" << a << "; " << b << "]" << endl;
    cout << fixed << setprecision(10);
    cout << "x0 = " << x << endl;

    do
    {
        x0 = x;
        n++;
        x = x0 - f(x0) / df(x0);
        cout << "x" << n << " = " << x << endl;
        cout << "|dx| = " << fabs(x - x0) << endl;
    }
    while (fabs(x - x0) > e);

    cout << "f(x) = " << scientific << f(x) << endl;
    cout << "x = " << fixed << setprecision(5) << x << endl;
    return 0;
}
