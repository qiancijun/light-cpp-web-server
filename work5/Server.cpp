#include "Channel.h"
#include "Epoll.h"
#include "InetAddress.h"
#include "Socket.h"
#include "util.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/epoll.h>
#include <unistd.h>
#include <vector>

#define MAX_EVENTS 1024
#define READ_BUFFER 1024

void setnonblocking(int fd)
{
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

void handleReadEvent(int);

int main()
{
    Socket* serv_sock = new Socket();
    InetAddress* serv_addr = new InetAddress("127.0.0.1", 8888);
    serv_sock->bind(serv_addr);
    serv_sock->listen();
    Epoll* ep = new Epoll();
    serv_sock->setnonblocking();
    Channel* servChannel = new Channel(ep, serv_sock->getFd());
    servChannel->enableReading();
    while (true) {
        std::vector<Channel*> activeChannels = ep->poll();
        int nfds = activeChannels.size();
        for (int i = 0; i < nfds; i++) {
            int chfd = activeChannels[i]->getFd();
            if (chfd == serv_sock->getFd()) {
                InetAddress* client_addr = new InetAddress(); // 有内存泄漏
                Socket* client_sock = new Socket(serv_sock->accept(client_addr));
                printf("new client fd %d! IP: %s Port %d\n", client_sock->getFd(), inet_ntoa(client_addr->addr.sin_addr), ntohs(client_addr->addr.sin_port));
                client_sock->setnonblocking();
                Channel* clientChannel = new Channel(ep, client_sock->getFd());
                clientChannel->enableReading();
            } else if (activeChannels[i]->getRevents() & EPOLLIN) {
                // 可读事件
                handleReadEvent(activeChannels[i]->getFd());
            } else {
                // 其他事件
                printf("something else happended\n");
            }
        }
    }
    delete serv_sock;
    delete serv_addr;
    return 0;
}

void handleReadEvent(int sockfd)
{
    char buf[READ_BUFFER];
    while (true) {
        bzero(&buf, sizeof buf);
        ssize_t bytes_read = read(sockfd, buf, sizeof buf);
        if (bytes_read > 0) {
            printf("message from client fd %d: %s\n", sockfd, buf);
            write(sockfd, buf, sizeof buf);
        } else if (bytes_read == -1 && errno == EINTR) {
            printf("continue reading");
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            printf("finish reading once, errno: %d\n", errno);
            break;
        } else if (bytes_read == 0) {
            // EOF
            printf("EOF, client fd %d disconnected\n", sockfd);
            close(sockfd); // 关闭socket会自动将文件描述符从epoll树上移除
            break;
        }
    }
}
