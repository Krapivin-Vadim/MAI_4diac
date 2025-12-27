#include "tcp_client/FORTE_sender.h"
#include <string>
#include "tcp_client/tcp_client.h"
#include "sockpp/tcp_connector.h"
using namespace std;
int main()
{
  string filename("testfile.fboot");
  Forte_sender sender("172.27.240.1", 61499);
  cout << "start\n";
  sender.connect();
  cout << "connected\n";
  sender.send_xml_file(filename);
  cout << "sent\n";
}
