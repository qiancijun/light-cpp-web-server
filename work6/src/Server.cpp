#include "Server.h"
#include "Channel.h"
#include "InetAddress.h"
#include "Socket.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <errno.h>
#include <functional>
#include <stdio.h>
#include <unistd.h>

#define READ_BUFFER 1024

Server::Server(EventLoop* _loop)
    : loop(_loop)
{
    Socket* serv_sock = new Socket();
    InetAddress* serv_addr = new InetAddress("127.0.0.1", 8888);
    serv_sock->bind(serv_addr);
    serv_sock->listen();
    serv_sock->setnonblocking();

    Channel* servChannel = new Channel(loop, serv_sock->getFd());
    std::function<void()> cb = std::bind(&Server::newConnection, this, serv_sock);
    servChannel->setCallback(cb);
    servChannel->enableReading();
}

Server::~Server()
{
}

void Server::handleReadEvent(int sockfd)
{
    char buf[READ_BUFFER];
    while (true) {
        bzero(&buf, sizeof buf);
        ssize_t bytes_read = read(sockfd, buf, sizeof buf);
        if (bytes_read > 0) {
            printf("message from client fd %d: %s\n", sockfd, buf);
            write(sockfd, buf, sizeof buf);
        } else if (bytes_read == -1 && errno == EINTR) {
            // 客户端正常中断
            printf("continue reading");
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            // 非阻塞 IO，表示数据全部读取完毕
            printf("finish reading once, errno: %d\n", errno);
            break;
        } else if (bytes_read == 0) {
            // EOF，客户端断开连接
            printf("EOF, client fd %d disconnected\n", sockfd);
            close(sockfd);
            break;
        }
    }
}

void Server::newConnection(Socket* serv_sock)
{
    // 会发生内存泄漏，没有 delete
    InetAddress* client_addr = new InetAddress();
    // 会发生内存泄漏，没有 delete
    Socket* client_sock = new Socket(serv_sock->accept(client_addr));

    printf("new client fd %d! IP: %s Port: %d\n", client_sock->getFd(), inet_ntoa(client_addr->addr.sin_addr), ntohs(client_addr->addr.sin_port));
    client_sock->setnonblocking();
    Channel* clientChannel = new Channel(loop, client_sock->getFd());
    std::function<void()> cb = std::bind(&Server::handleReadEvent, this, client_sock->getFd());
    clientChannel->setCallback(cb);
    clientChannel->enableReading();
}
