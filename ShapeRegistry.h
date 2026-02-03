#ifndef SHAPE_REGISTRY_H
#define SHAPE_REGISTRY_H

#include "Shape.h"
#include <map>

/*
Singleton Pattern: Create one central registry that all shape factories register with.
This allow easy extensibility: adding new shape required only creating header file and call registar
*/
class ShapeRegistry
{
private:
  std::map<std::string, std::shared_ptr<ShapeFactory>> factories;

  ShapeRegistry() = default;
  ShapeRegistry(const ShapeRegistry &) = delete;
  ShapeRegistry &operator=(const ShapeRegistry &) = delete;
  ShapeRegistry(ShapeRegistry &&) = delete;
  ShapeRegistry &operator=(ShapeRegistry &&) = delete;

  static std::string to_lower(const std::string &raw_str)
  {
    std::string lowerStr = raw_str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                   [](unsigned char c)
                   { return std::tolower(c); });
    return lowerStr;
  }

public:
  static ShapeRegistry &instance()
  {
    static ShapeRegistry registry;
    return registry;
  }

  void register_factory(std::shared_ptr<ShapeFactory> factory)
  {
    auto shape_name = factory->get_name();
    factories[to_lower(shape_name)] = factory;
  }

  std::unique_ptr<Shape> create_shape(const std::string &name, const std::vector<double> &args) const
  {
    std::string key = to_lower(name);

    auto it = factories.find(key);

    if (it == factories.end())
    {
      throw std::invalid_argument("unknown shape " + name);
    }

    return it->second->create(args);
  }

  std::unique_ptr<Shape> get_metadata(const std::string &name)
  {
    std::string key = to_lower(name);

    auto it = factories.find(key);
    if (it == factories.end())
    {
      throw std::invalid_argument("unkown shape " + name);
    }

    return it->second->create_shape_info();
  }

  std::vector<std::string> get_all_shape()
  {
    std::vector<std::string> shape_name_list;

    for (const auto &pair : factories)
    {
      shape_name_list.push_back(pair.second->get_name());
    }

    return shape_name_list;
  }

  bool has_shape(const std::string &name) const
  {
    return factories.find(to_lower(name)) != factories.end();
  }
};

/*
Init ShapeRegistrar to add new shape to the program
*/
template <typename FactoryType>
class ShapeRegistrar
{
public:
  ShapeRegistrar()
  {
    ShapeRegistry::instance().register_factory(std::make_shared<FactoryType>());
  }
};

#endif