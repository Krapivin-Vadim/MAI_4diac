#include "tcp_client/FORTE_sender.h"
#include <string>
#include "tcp_client/tcp_client.h"
#include "sockpp/tcp_connector.h"
#include "unistd.h"
using namespace std;
int main()
{
  string filename("testfile.fboot");
  Forte_sender sender("localhost", 61499);
  cout << "start\n";
  sender.connect();
  cout << "connected\n";
  // sender.send_xml_line("EMB_RES;<Request ID=\" 3 \" Action=\" CREATE \"><FB Name=\" STRING2STRING \" Type=\" STRING2STRING \" /></Request>");
  sender.send_xml_file("test.fboot");
  cout << "sent\n";
  sleep(5);
}