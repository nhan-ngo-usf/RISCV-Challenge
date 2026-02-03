#ifndef CIRCLE_H
#define CIRCLE_H

#include "Shape.h"
#include "ShapeRegistry.h"

#ifndef PI_CONSTANT
#define PI_CONSTANT 3.14
#endif

class Circle : public Shape
{
private:
  double radius;

public:
  Circle(double r) : radius{r} {}

  double compute_area() const override
  {
    return radius * radius * PI_CONSTANT;
  }

  double compute_perimeter() const override
  {
    return radius * 2 * PI_CONSTANT;
  }

  std::string get_description() const override
  {
    return "A circle has a radius. If the user provides the radius:\n";
  }

  const std::vector<std::string> &get_properties() const override
  {
    static const std::vector<std::string> properties = {"radius"};
    return properties;
  }

  const std::vector<std::string> &get_operations() const override
  {
    static const std::vector<std::string> operations = {"perimeter", "circumference", "area"};
    return operations;
  }
};

class CircleFactory : public ShapeFactory
{
public:
  std::unique_ptr<Shape> create(std::vector<double> args) const override
  {
    if (args.size() != 1)
    {
      throw std::invalid_argument("Circle require exactly 1 argument");
    }

    return std::make_unique<Circle>(args[0]);
  }

  std::unique_ptr<Shape> create_shape_info() const override
  {
    return std::make_unique<Circle>(1.0); // dummy value
  }

  std::string get_name() const override
  {
    return "circle";
  }
};

static ShapeRegistrar<CircleFactory> circle_registar;
#endif