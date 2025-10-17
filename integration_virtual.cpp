#include <iostream>
#include <cmath>
#include <vector>

class IntegrandBase
{
  public:
    // will be implemented by the derived classes
    virtual double evaluate(double x) = 0;
};

class SinIntegrand : public IntegrandBase
{
  public:
    virtual double evaluate(double x) { return std::sin(x); }
};

class CosIntegrand : public IntegrandBase
{
  public:
    virtual double evaluate(double x) { return std::cos(x); }
};

class QuadraticIntegrand : public IntegrandBase
{
  private:
    double a_;
    double b_;
    double c_;

  public:
    QuadraticIntegrand(double a, double b, double c)
      : a_(a), b_(b), c_(c) {}

    virtual double evaluate(double x) { return a_*x*x + b_*x + c_; }
};

class PolynomialIntegrand : public IntegrandBase
{
  private:
    std::vector<double> coefficients_;

  public:
    PolynomialIntegrand(const std::vector<double> & coefficients)
      : coefficients_(coefficients) {}

    virtual double evaluate(double  x) {

      double sum = 0;
      double power = 1;

      // If we assume lowest to highest power, we can efficiently keep track
      // of the current power of x. We could call std::pow(x, i) but that would be
      // less efficient (but still correct)

      for(size_t i = 0; i < coefficients_.size(); i++)
      {
        sum += power * coefficients_[i];
        power = power * x;
      }

      return sum;

    }
};

double calculate_integral_midpoint(double a, double b, double npoints, IntegrandBase & integrand)
{
  double dx = (b-a)/npoints;
  double sum = 0.0;
  
  for(int i = 0; i < npoints; i++)
  {
      // Center of a rectangle
      // first is at 0.5dx, second at 1.5dx
      double x = a + (i+0.5)*dx;

      // evaluates a function
      double y = integrand.evaluate(x);

      // area of the rectangle
      sum += y*dx;
  }

  return sum;
}

int main() {
  SinIntegrand sin_integrand;
  CosIntegrand cos_integrand;

  // Some values that are relatively simple to integrate (for testing)
  QuadraticIntegrand quad_integrand_1(1, 0, 0); // x^2
  PolynomialIntegrand poly_integrand_1({1});
  PolynomialIntegrand poly_integrand_2({0, 0, 0, 2}); // 2*x^3

  std::cout << calculate_integral_midpoint(0, 1, 100, sin_integrand) << std::endl;
  std::cout << calculate_integral_midpoint(0, 1, 1000, cos_integrand) << std::endl;
  std::cout << calculate_integral_midpoint(0, 1, 1000, quad_integrand_1) << std::endl;
  std::cout << calculate_integral_midpoint(0, 1, 1000, poly_integrand_1) << std::endl;
  std::cout << calculate_integral_midpoint(0, 1, 1000, poly_integrand_2) << std::endl;
}