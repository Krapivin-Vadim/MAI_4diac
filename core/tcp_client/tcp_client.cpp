#include "tcp_client.h"
#include "ConnException.h"
#include <iostream>
#include <vector>
#include <cstring>

#define BUFFER_SIZE 1024

tcp_client::tcp_client(std::string ip_addr, int port)
    : ip_addr(ip_addr), port(port)
{
  sockpp::initialize();
}

void tcp_client::connect()
{
  sockpp::result<> res = conn.connect(ip_addr, port);
  if (!res)
  {
    throw ConnException("connection error", ip_addr, port);
  }
}

void tcp_client::send_message(const std::string &message)
{
  sockpp::result<size_t> res = conn.write(message);
  if (!res)
  {
    throw ConnException("send failed", ip_addr, port);
  }
}

/*
 * Читает ОДИН полный ответ:
 * [uint32 length][payload]
 */
std::string tcp_client::get_message()
{
  static std::vector<uint8_t> buffer;

  while (true)
  {
    uint8_t temp[BUFFER_SIZE];
    sockpp::result<size_t> res = conn.read(temp, BUFFER_SIZE);
    size_t n = res.value();
    if (n == 0)
    {
      throw ConnException("connection closed", ip_addr, port);
    }

    buffer.insert(buffer.end(), temp, temp + n);

    // Минимум 4 байта длины
    if (buffer.size() < 4)
      continue;

    uint32_t msg_len =
        (buffer[0] << 24) |
        (buffer[1] << 16) |
        (buffer[2] << 8) |
        buffer[3];

    if (buffer.size() < 4 + msg_len)
      continue;

    std::string message(
        buffer.begin() + 4,
        buffer.begin() + 4 + msg_len);

    buffer.erase(buffer.begin(), buffer.begin() + 4 + msg_len);
    return message;
  }
}
