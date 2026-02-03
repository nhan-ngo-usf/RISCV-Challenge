#ifndef Rectangle_H
#define Rectangle_H

#include "Shape.h"
#include "ShapeRegistry.h"

class Rectangle : public Shape
{
private:
  double side_1;
  double side_2;

public:
  Rectangle(double length_1, double length_2) : side_1{length_1}, side_2{length_2} {}

  double compute_area() const override
  {
    return side_1 * side_2;
  }

  double compute_perimeter() const override
  {
    return (side_1 + side_2) * 2;
  }

  std::string get_description() const override
  {
    return "A rectangle has 4 sides broken into 2 side pairs of equal length and are parallel.  If the user provides the length of each pair:\n";
  }

  const std::vector<std::string> &get_properties() const override
  {
    static const std::vector<std::string> properties = {"length side 1", "length side 2"};
    return properties;
  }

  const std::vector<std::string> &get_operations() const override
  {
    static const std::vector<std::string> operations = {"perimeter, area"};
    return operations;
  }
};

class RectangleFactory : public ShapeFactory
{
  std::unique_ptr<Shape> create(std::vector<double> args) const override
  {
    if (args.size() != 2)
    {
      throw std::invalid_argument("Rectangle requires exactly 2 arguments");
    }

    return std::make_unique<Rectangle>(args[0], args[1]);
  }

  std::unique_ptr<Shape> create_shape_info() const override
  {
    return std::make_unique<Rectangle>(1.0, 2.0); // dummy value
  }

  std::string get_name() const override
  {
    return "rectangle";
  }
};

static ShapeRegistrar<RectangleFactory> Rectangle_registrar;
#endif