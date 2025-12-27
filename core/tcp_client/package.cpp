#include "package.h"
#include <string>
#include <cstring>
#include <cstdint>
#include <iostream>

package::package(string resource_name, string xml_string)
{
  this->resource_name = resource_name;
  this->xml_string = xml_string;
}

string package::get_str_package()
{
  // std::string pack;
  // pack.reserve(3 + resource_name.size() + 3 + 2 + xml_string.size());
  // pack.push_back(char(0x50));
  // pack.push_back(char(0x00));
  // pack.push_back(char(resource_name.size()));
  // pack += resource_name;
  // pack.push_back(char(0x50));
  // pack.push_back(char(0x00));
  // uint16_t xml_len = xml_string.size();
  // pack.push_back(char((xml_len >> 8) & 0xFF));
  // pack.push_back(char(xml_len & 0xFF));
  // pack += xml_string;
  // return pack;
  std::string pack;
  pack.reserve(3 + resource_name.size() + 3 + 2 + xml_string.size());

  pack.push_back(0x50);
  pack.push_back(0x00);

  if (resource_name.size() > 255)
    throw std::runtime_error("Resource name too long");
  // std::cout << "Resource name too long\n";
  pack.push_back(static_cast<unsigned char>(resource_name.size()));
  pack += resource_name;

  pack.push_back(0x50);
  pack.push_back(0x00);

  if (xml_string.size() > 65535)
    throw std::runtime_error("XML string too long");
  uint16_t xml_len = static_cast<uint16_t>(xml_string.size());
  pack.push_back(static_cast<unsigned char>((xml_len >> 8) & 0xFF));
  pack.push_back(static_cast<unsigned char>(xml_len & 0xFF));

  pack += xml_string;

  return pack;
}