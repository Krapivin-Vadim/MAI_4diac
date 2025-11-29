#pragma once
#include "tcp_client.h"
#include <string>
using namespace std;

class Forte_sender : public tcp_client
{
public:
  Forte_sender(string ip_addr, int port);
  void send_xml_line(string xml);
  void send_xml_file(string file);
};