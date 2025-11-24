// Author: Archf1end1
// Tool: Unnamed yet(mini-shodan)
// Publishers: Obliq Network

#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <cstring>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

int main(int argc, char* argv[]) {

  std::string IP_ADDRESS;
  if(argc < 2) {
    std::cout << "Usage: " << argv[0] <<  " <ip address>\n";
    return 1;
  } else {
    IP_ADDRESS = argv[1];
  }

  in_addr addr{};
  if(inet_pton(AF_INET, IP_ADDRESS.c_str(), &addr) <= 0) {
    std::cerr << "[-] Invalid IPv4 address.\n";
    return 1;
  }

  timeval tv{};
  tv.tv_sec = 1;
  tv.tv_usec = 0;

  for(int port = 1; port <= 1024; ++port) {

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
      perror("socket");
      continue;
    }

    if(setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) {
      perror("setsockopt(SO_SNDTIMEO)");
    }

    if(setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
      perror("setsockopt(SO_RCVTIMEO)");
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr = addr;


    int connection_status = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    if(connection_status == 0) {
      std::cout << "[+] Port " << port << " is open\n";
    }

    close(sockfd);

  }

  std::cout << "Scan finished.\n";
  return 0;
}
