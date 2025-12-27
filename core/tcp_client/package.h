#pragma once

#include <string>

class package
{
private:
  std::string resource_name;
  std::string xml_string;

public:
  package(std::string resource_name, std::string xml_string);

  // ⬇ уже есть, просто проверь сигнатуру
  std::string get_str_package();
};
