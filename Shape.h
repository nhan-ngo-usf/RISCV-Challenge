#ifndef SHAPE_H
#define SHAPE_H

#include <map>
#include <vector>
#include <string>

class Shape
{
public:
  virtual ~Shape() = default;

  virtual double compute_area() const = 0;
  virtual double compute_perimeter() const = 0;
  virtual std::string get_description() const = 0;
  virtual const std::vector<std::string> &get_properties() const = 0;
  virtual const std::vector<std::string> &get_operations() const = 0;
};

class ShapeFactory
{
public:
  virtual std::unique_ptr<Shape> create(std::vector<double> args) const = 0;
  virtual std::unique_ptr<Shape> create_shape_info() const = 0;
  virtual std::string get_name() const = 0;
  virtual ~ShapeFactory() = default;
};
#endif