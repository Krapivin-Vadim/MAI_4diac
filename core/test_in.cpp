#include "tcp_client/FORTE_sender.h"
#include <string>
#include "tcp_client/tcp_client.h"
#include "sockpp/tcp_connector.h"
using namespace std;
int main()
{
  Forte_sender sender("localhost", 61499);
  std::cout << "connected\n";

  sender.send_xml_file("testfile.fboot");

  std::cout << "sent\n";
}
