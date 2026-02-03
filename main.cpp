#include <iostream>
#include "ShapeRegistry.h"

#include "Circle.h"
#include "Square.h"
#include "Rectangle.h"

void display_shape_metadata(const std::string &shape_name);

int main(int argc, char *argv[])
{
  if (argc <= 1)
  {
    std::cerr << "Missing input arguments.\n";
    return EXIT_FAILURE;
  }

  std::string shape_name = argv[1];
  std::vector<double> args;

  if (argc == 2)
  {
    display_shape_metadata(shape_name);
    return EXIT_SUCCESS;
  }

  for (int i = 2; i < argc; i++)
  {
    try
    {
      args.push_back(std::stod(argv[i]));
    }
    catch (const std::exception &e)
    {
      std::cerr << "Invalid parameter " << argv[i] << std::endl;
      return EXIT_FAILURE;
    }
  }

  try
  {
    auto shape = ShapeRegistry::instance().create_shape(shape_name, args);

    std::cout << "The area is: " << shape->compute_area() << std::endl;
    std::cout << "The perimeter is: " << shape->compute_perimeter() << std::endl;
  }

  catch (const std::exception &e)
  {
    std::cerr << "Invalid argument: " << e.what() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

void display_shape_metadata(const std::string &shape_name)
{
  try
  {
    auto metadata = ShapeRegistry::instance().get_metadata(shape_name);

    std::cout << metadata->get_description();
    std::cout << "\"describe_object " << shape_name;

    const std::vector<std::string> &properties = metadata->get_properties();
    const std::vector<std::string> &operations = metadata->get_operations();

    for (const auto &property : properties)
    {
      std::cout << " <" << property << ">";
    }

    std::cout << "\"\n";
    std::cout << "The program can calculate: ";

    for (size_t i = 0; i < operations.size(); i++)
    {
      std::cout << operations[i];
      if (i != operations.size() - 1)
      {
        std::cout << ", ";
      }
    }

    std::cout << "\n";
  }
  catch (const std::exception &e)
  {
    std::cerr << "Invalid input argument: " << e.what() << std::endl;
  }
}