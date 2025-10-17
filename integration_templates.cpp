#include <iostream>
#include <cmath>



// The type T does *not* need to derive from a base class. As long as we can call
// func(x) then whatever we pass in will work.

// Advantages - no need to derive from a base class and can work with functions
//              like sin automatically without wrapping
// Disadvantages - compile time increase. Function must be in a header which can
//                 result in excessive recompilation if changes are made. Compiler
//                 errors can be difficult to interpret and understand. Is not particularly
//                 obvious what should be passed in as "func" without documentation.
//
// The template version is very much like duck typing in python

template<typename T>
double calculate_integral_midpoint(T func, double a, double b, double npoints)
{
  double dx = (b-a)/npoints;
  double sum = 0.0;
  
  for(int i = 0; i < npoints; i++)
  {
      // Center of a rectangle
      // first is at 0.5dx, second at 1.5dx
      double x = a + (i+0.5)*dx;

      // evaluates a function
      double y = func(x);

      // area of the rectangle
      sum += y*dx;
  }

  return sum;
}


class QuadraticFunctor
{
  private:
    double a_;
    double b_;
    double c_;

  public:
    QuadraticFunctor(double a, double b, double c)
      : a_(a), b_(b), c_(c) {}

    double operator()(double x) { return a_*x*x + b_*x + c_; }
};

int main() {
  std::cout << calculate_integral_midpoint(sin, 0, 1, 100) << std::endl;

  QuadraticFunctor qf(1, 0, 0); // x^2
  std::cout << calculate_integral_midpoint(qf, 0, 1, 1000) << std::endl;
}