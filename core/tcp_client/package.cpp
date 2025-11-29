#include "package.h"
#include <string>
#include <cstring>
#include <cstdint>

package::package(string resource_name, string xml_string)
{
  this->resource_name = resource_name;
  this->xml_string = xml_string;
}

string package::get_str_package()
{
  std::string pack;
  pack.reserve(3 + resource_name.size() + 3 + 2 + xml_string.size());
  pack.push_back(char(0x50));
  pack.push_back(char(0x00));
  pack.push_back(char(resource_name.size()));
  pack += resource_name;
  pack.push_back(char(0x50));
  pack.push_back(char(0x00));
  uint16_t xml_len = xml_string.size();
  pack.push_back(char((xml_len >> 8) & 0xFF));
  pack.push_back(char(xml_len & 0xFF));
  pack += xml_string;
  return pack;
}