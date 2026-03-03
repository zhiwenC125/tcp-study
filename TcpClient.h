#include<iostream>
#include<string>
#include<sys/socket.h> // Linux Socket核心库
#include<arpa/inet.h> // 包含IP地址转换函数
#include<unistd.h> // 包含close()函数

class TcpClient{
    private:
        int sock_fd; // 核心资源：底层的socket文件描述符
        std::string server_ip; // 服务器IP
        int server_port; // 服务器端口号
        bool is_connected; // 连接状态标志位

    public:
        // 构造函数：初始化参数
        TcpClient(const std::string &ip, int port);

        // 析构函数：负责清理战场，断开连接
        ~TcpClient();

        // 发起连接（内部触发TCP三次握手）
        bool connectToServer();

        // 发送数据：模拟网关上报信息
        bool sendData(const std::string &data);

        // 接收数据，然后等待服务器下发更新指令
        std::string receiveData(int buffer_size=1024);
};
