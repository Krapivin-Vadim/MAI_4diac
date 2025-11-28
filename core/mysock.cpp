// tcpecho.cpp
//
// Simple TCP echo client
//
// --------------------------------------------------------------------------
// This file is part of the "sockpp" C++ socket library.
//
// Copyright (c) 2014-2017 Frank Pagliughi
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
// 1. Redistributions of source code must retain the above copyright notice,
// this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright
// notice, this list of conditions and the following disclaimer in the
// documentation and/or other materials provided with the distribution.
//
// 3. Neither the name of the copyright holder nor the names of its
// contributors may be used to endorse or promote products derived from this
// software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
// IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
// THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
// PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
// CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
// EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
// PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
// PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
// LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
// NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// --------------------------------------------------------------------------

#include <iostream>
#include <string>

#include <sockpp/tcp_connector.h>
#include <sockpp/version.h>

using namespace std;
using namespace std::chrono;

// --------------------------------------------------------------------------

int main()
{
  cout << "Sample IPv4 TCP echo client for 'sockpp' " << sockpp::SOCKPP_VERSION << '\n'
       << endl;

  string host = "localhost";
  in_port_t port = sockpp::TEST_PORT;

  sockpp::initialize();
  sockpp::tcp_connector conn;

  // Attempt to connect with a 10 sec timeout.
  if (auto res = conn.connect(host, port, 10s); !res)
  {
    cerr << "Error connecting to server at: '" << host << "':\n\t" << res.error_message()
         << endl;
    return 1;
  }

  cout << "Created a connection from " << conn.address() << endl;

  auto wres = conn.write("Hello");
  if (!wres)
  {
    cout << "Write error\n";
    return 1;
  }

  char buf[1024];
  auto rres = conn.read(buf, sizeof(buf));
  if (!rres)
  {
    cout << "Read error\n";
    return 1;
  }

  std::cout << "Получено от сервера:\n";
  for (int i = 0; i != 1024; ++i)
  {
    cout << buf[i];
  }
  cout << endl;

  return 0;
}