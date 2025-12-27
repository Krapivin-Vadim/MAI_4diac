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
  size_t end_name_index = xml.find(';');
  string resource_name = xml.substr(0, end_name_index);
  package pack(resource_name, xml);
  this->send_message(pack.get_str_package());

  // ЖДЁМ ОТВЕТ (FIFO, как в TS)
  std::string response = this->get_message();

  std::cout << "Response received (" << response.size() << " bytes)\n";
}

void Forte_sender::send_xml_file(std::string filename)
{
  ifstream file(filename);
  string input_str;
  while (getline(file, input_str))
  {
    this->send_xml_line(input_str);
  }
}
