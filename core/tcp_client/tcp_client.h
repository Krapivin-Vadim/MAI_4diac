#pragma once

#include <string>
#include <sockpp/tcp_connector.h>

class tcp_client
{
protected:
  std::string ip_addr;
  int port;
  sockpp::tcp_connector conn;

public:
  tcp_client(std::string ip_addr, int port);

  void connect();
  void send_message(const std::string &message);

  // ⬇ ДОБАВИТЬ
  std::string get_message();
};
