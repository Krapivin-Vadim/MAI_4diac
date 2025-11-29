#include "ConnException.h"

ConnException::ConnException(const string &msg,
                             const string &addr,
                             const int port)
{
  this->message = msg;
  this->addres = addr;
  this->port = port;
}

const char *ConnException::what() const noexcept
{
  return "helllo";
}