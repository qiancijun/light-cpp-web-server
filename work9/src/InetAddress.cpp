#include "InetAddress.h"

#include <cstring>

// 在进入函数体之前，先把类里的成员 addr_len 初始化为 sizeof(addr)。
InetAddress::InetAddress() : addr_len(sizeof(addr)) {
  bzero(&addr, sizeof(addr));
}

InetAddress::InetAddress(const char* ip, uint16_t port)
    : addr_len(sizeof(addr)) {
  bzero(&addr, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = inet_addr(ip);
  addr_len = sizeof(addr);
}

void InetAddress::setInetAddr(sockaddr_in _addr, socklen_t _addr_len) {
  addr = _addr;
  addr_len = _addr_len;
}

sockaddr_in InetAddress::getAddr() { return addr; }

socklen_t InetAddress::getAddr_len() { return addr_len; }

InetAddress::~InetAddress() {}
