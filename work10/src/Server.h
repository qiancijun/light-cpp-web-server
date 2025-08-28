#pragma once
#include <map>

class Connection;
class Acceptor;
class EventLoop;
class Socket;
class Server {
 private:
  EventLoop* loop;
  Acceptor* acceptor;
  std::map<int, Connection*> connections;

 public:
  Server(EventLoop*);
  ~Server();

  void handleReadEvent(int);
  void newConnection(Socket* serv_sock);
  void deleteConnection(Socket* sock);
};
