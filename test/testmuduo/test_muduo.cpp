#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include <iostream>
using namespace muduo::net;
using namespace muduo;
using namespace std;
using namespace placeholders;

class chatServer{
public:
    chatServer(EventLoop* loop, //时间循环
            const InetAddress& listenAddr, //IP PORT
            const string& nameArg) // 名字
            : _loop(loop), _server(loop, listenAddr, nameArg){
                //服务器注册连接回调和用户读写事件回调函数
                _server.setConnectionCallback(std::bind(&chatServer::onConnection, this, _1));
                _server.setMessageCallback(std::bind(&chatServer::onMessage, this, _1, _2, _3));

                //一个IO线程 三个工作线程
                _server.setThreadNum(4);
            }

    void start(){
        _server.start();
    }

private:

    void onConnection(const TcpConnectionPtr& conn){
        cout << conn->peerAddress().toIpPort() << "->" <<
        conn->localAddress().toIpPort() << endl;
        if(conn->connected()){
            cout << conn->peerAddress().toIpPort() << "->" <<
            conn->localAddress().toIpPort() << "   state:online" << endl;    
        }else{
            cout << conn->peerAddress().toIpPort() << "->" <<
            conn->localAddress().toIpPort() << " state:offline" << endl;  
            conn->shutdown(); // 相当于close();
            //_loop->quit();
        }
    }

    void onMessage(const TcpConnectionPtr& conn, //链接
                            Buffer* buf, //缓冲区
                            Timestamp time) //接收数据的时间信息
    {
        string buffer = buf->retrieveAllAsString();
        cout << "buf:" << buffer << " time:" << time.toString() << endl;
        conn->send(buffer);
    }



    TcpServer _server;
    EventLoop* _loop;


};


int main(){

    EventLoop loop;// 相当于epoll
    InetAddress addr("127.0.0.1", 6000);
    chatServer server(&loop, addr, "chatServer");
    server.start(); // 相当于listenfd通过epoll_ctl添加到epoll上
    loop.loop(); // 相当于epoll_wait以阻塞的方式等待新用户连接或读写事件



    return 0;
}
