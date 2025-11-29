#pragma once
#include <exception>
#include <string>
using namespace std;

class ParseEsception : public exception
{
public:
  ParseEsception(string msg);
};