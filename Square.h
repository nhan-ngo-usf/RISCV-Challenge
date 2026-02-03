#ifndef SQUARE_H
#define SQUARE_H

#include "Shape.h"
#include "ShapeRegistry.h"

class Square : public Shape
{
private:
  double side;

public:
  Square(double side) : side{side} {}

  double compute_area() const override
  {
    return side * side;
  }

  double compute_perimeter() const override
  {
    return side * 4;
  }

  std::string get_description() const override
  {
    return "A square has four sides that are of equal length.  If the user provides the length:\n";
  }

  const std::vector<std::string> &get_properties() const override
  {
    static const std::vector<std::string> properties = {"length"};
    return properties;
  }

  const std::vector<std::string> &get_operations() const override
  {
    static const std::vector<std::string> operations = {"perimeter, area"};
    return operations;
  }
};

class SquareFactory : public ShapeFactory
{
  std::unique_ptr<Shape> create(std::vector<double> args) const override
  {
    if (args.size() != 1)
    {
      throw std::invalid_argument("Square requires exactly 1 argument");
    }

    return std::make_unique<Square>(args[0]);
  }

  std::unique_ptr<Shape> create_shape_info() const override
  {
    return std::make_unique<Square>(1.0); // dummy value
  }

  std::string get_name() const override
  {
    return "square";
  }
};

static ShapeRegistrar<SquareFactory> square_registrar;
#endif