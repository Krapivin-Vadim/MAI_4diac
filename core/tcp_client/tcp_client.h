#pragma once
#include <string>
#include <sockpp/tcp_connector.h>

using namespace std;

class tcp_client
{
  const unsigned int BUFFER_SIZE = 1024;
  string ip_addr;
  int port;
  sockpp::tcp_connector conn;
public:
  tcp_client(string ip_addr, int port);
  void connect();
  void disconnect();
  void send_message(string msg);
  string get_message();
};