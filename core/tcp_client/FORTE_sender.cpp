#include "FORTE_sender.h"
#include "package.h"
#include <fstream>
#include <iostream>

Forte_sender::Forte_sender(std::string ip_addr, int port)
    : tcp_client(ip_addr, port)
{
  this->connect();
}

void Forte_sender::send_xml_line(std::string xml)
{
  size_t sep = xml.find(';');
  if (sep == std::string::npos)
    throw std::runtime_error("invalid xml line format");

  std::string resource_name = xml.substr(0, sep);
  std::string xml_body = xml.substr(sep + 1);

  package pack(resource_name, xml_body);

  this->send_message(pack.get_str_package());

  // ЖДЁМ ОТВЕТ (FIFO, как в TS)
  std::string response = this->get_message();

  std::cout << "Response received (" << response.size() << " bytes)\n";
}

void Forte_sender::send_xml_file(std::string filename)
{
  std::ifstream file(filename);
  if (!file)
    throw std::runtime_error("cannot open file");

  std::string line;
  while (std::getline(file, line))
  {
    if (!line.empty())
      send_xml_line(line);
  }
}
