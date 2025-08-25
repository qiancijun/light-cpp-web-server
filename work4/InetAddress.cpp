#include "InetAddress.h"
#include <cstring>

// 在进入函数体之前，先把类里的成员 addr_len 初始化为 sizeof(addr)。
InetAddress::InetAddress()
    : addr_len(sizeof(addr))
{
    bzero(&addr, sizeof(addr));
}

InetAddress::InetAddress(const char* ip, uint16_t port)
    : addr_len(sizeof(addr))
{
    bzero(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    addr_len = sizeof(addr);
}

InetAddress::~InetAddress()
{
}
