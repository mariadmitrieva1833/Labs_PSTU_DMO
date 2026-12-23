#include <iostream>
#include <cmath>
using namespace std;

float f(float x)
{
    return 0.1*x*x-x*log(x);
}

double df(double x)
{
    return 0.2 * x - log(x) - 1;
}


int main()
{
    double a = 1;
    double b = 2;
    double e = 0.00001;
    while (e<=b-a)
    {
        double mid = (a+b)/2;
        if (f(a)*f(mid)<0)
        {
            b = mid;
        }
        else
        {
            a = mid;
        }
        cout<<a<<'\t'<<b<<endl;
    }
    cout<<a<<endl;
}
