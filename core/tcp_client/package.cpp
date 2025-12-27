#include "package.h"
#include <stdexcept>
#include <cstdint>

package::package(std::string resource_name, std::string xml_string)
    : resource_name(resource_name), xml_string(xml_string)
{
  if (resource_name.size() > 255)
    throw std::runtime_error("resource_name too long");
}

std::string package::get_str_package()
{
  std::string pack;

  uint32_t total_len =
      3 + resource_name.size() +
      4 + xml_string.size();

  // Длина сообщения (4 байта, big endian)
  pack.push_back((total_len >> 24) & 0xFF);
  pack.push_back((total_len >> 16) & 0xFF);
  pack.push_back((total_len >> 8) & 0xFF);
  pack.push_back(total_len & 0xFF);

  // Resource block
  pack.push_back(0x50);
  pack.push_back(0x00);
  pack.push_back(static_cast<uint8_t>(resource_name.size()));
  pack += resource_name;

  // XML block
  pack.push_back(0x50);
  pack.push_back(0x00);
  uint16_t xml_len = xml_string.size();
  pack.push_back((xml_len >> 8) & 0xFF);
  pack.push_back(xml_len & 0xFF);
  pack += xml_string;

  return pack;
}
