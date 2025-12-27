#include "FORTE_sender.h"
// #include "../pugixml-1.15/src/pugixml.hpp"
#include "package.h"
#include <fstream>
#include "ParseException.h"

Forte_sender::Forte_sender(string ip_addr, int port) : tcp_client(ip_addr, port)
{
}

void Forte_sender::send_xml_line(string xml)
{
  size_t end_name_index = xml.find(';');
  string resource_name = xml.substr(0, end_name_index);
  package pack(resource_name, xml.substr(end_name_index + 1 /*, xml.length()*/));
  this->send_message(pack.get_str_package());
}

void Forte_sender::send_xml_file(string filename)
{
  ifstream file("../" + filename);
  if (!file)
  {
    cout << "WTF\n";
  }
  string input_str;
  cout << "upcall\n";
  while (getline(file, input_str))
  {
    cout << "call\n";
    this->send_xml_line(input_str);
  }
}