#pragma oncej

class InetAddress;  // 前置声明
class Socket {
 private:
  int fd;

 public:
  Socket();
  Socket(int);
  ~Socket();

  void bind(InetAddress*);
  void listen();
  void setnonblocking();

  int accept(InetAddress*);
  void connect(InetAddress*);

  int getFd();
};
