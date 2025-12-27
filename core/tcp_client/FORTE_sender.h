#pragma once

#include "tcp_client.h"
#include <string>

class Forte_sender : public tcp_client
{
public:
  Forte_sender(std::string ip_addr, int port);

  void send_xml_line(std::string xml);
  void send_xml_file(std::string filename);
};
