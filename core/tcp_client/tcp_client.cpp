#include "tcp_client.h"
#include "ConnException.h"
#include <cstdlib>
#include <iomanip>

void print_hex(const std::string &data)
{
  for (unsigned char c : data)
  {
    std::cout << std::hex << std::setw(2) << std::setfill('0')
              << static_cast<int>(c) << " ";
  }
  std::cout << std::dec << std::endl; // сброс на десятичное для будущего cout
}

tcp_client::tcp_client(string ip_addr, int port)
{
  this->ip_addr = ip_addr;
  this->port = port;
  sockpp::initialize();
}

void tcp_client::connect()
{
  sockpp::result<> res = conn.connect(ip_addr, port);
  if (!res)
  {
    throw ConnException(string("connection error"),
                        ip_addr,
                        port);
  }
}

void tcp_client::send_message(string message)
{
  cout << "Message:\n";
  print_hex(message);
  sockpp::result<size_t>
      res = conn.write(message);
  if (!res)
  {
    printf("Failed to send message {%s} to %s%d\n", message, ip_addr, port);
  }
}

string tcp_client::get_message()
{
  const char *buffer[BUFFER_SIZE];
  sockpp::result<size_t> res = conn.read(buffer, BUFFER_SIZE);
}