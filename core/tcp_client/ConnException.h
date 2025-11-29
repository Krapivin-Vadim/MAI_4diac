#pragma once
#include <exception>
#include <string>

using namespace std;

class ConnException : public exception
{
private:
  string message;
  string addres;
  int port;

public:
  ConnException(const string &msg,
                const string &addr,
                const int port);

  // Переопределяем метод what() из std::exception
  const char *what() const noexcept override;
};