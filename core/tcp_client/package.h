#pragma once
#include <string>
#include <vector>
using namespace std;

class package
{
  const unsigned int MAX_LINE_LEN = 255;
  string resource_name;
  string xml_string;

public:
  package(string resource_name, string xml_string);
  string get_str_package();
};