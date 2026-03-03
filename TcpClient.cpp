#include "TcpClient.h"

// 1. 构造函数：仅仅是成员变量的初始化
TcpClient::TcpClient(const std::string& ip, int port) 
    : server_ip(ip), // 服务器ip
    server_port(port), // 服务器端口号
    /* 核心资源：底层的socket文件描述符，（-1）一般是失败 
    一般 >=0 才会表示陈工*/
    sock_fd(-1), 
    is_connected(false) {} // 连接状态标志位

// 2. 析构函数：RAII 的体现，对象销毁时自动关闭底层 socket
TcpClient::~TcpClient() {
    if (sock_fd != -1) {
        close(sock_fd); // 触发 TCP 四次挥手，断开连接
        std::cout << "Socket connection closed gracefully.\n";
    }
}

// 3. 核心：连接服务器
bool TcpClient::connectToServer() {
    // 步骤 A：创建一个 TCP Socket
    // AF_INET 表示 IPv4，SOCK_STREAM 表示使用面向连接的 TCP 协议
    /* Socket的作用就是向操作系统申请创建一个网络文件，domain，type，protocol */
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        std::cerr << "Failed to create socket.\n";
        return false;
    }

    // 步骤 B：配置服务器的地址信息结构体 (sockaddr_in)
    /*
        struct sockaddr_in{
            short           sin_family;     // 协议族(Address Family)
            unsigned short  sin_port;       // 端口号(port)
            struct in_addr  sin_addr        // IP地址(IP Address)
            char            sin_zero[8];    // 占位填充字节(Padding)
        };

        struct in_addr {
            unsigned int s_addr; // 一个32位的无符号整数，用来存IP
        };
    */
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET; 
    
    // htons() 是一个重要的嵌入式网络知识点：将主机字节序（通常是小端）转换为网络字节序（大端）
    server_addr.sin_port = htons(server_port); // 内存数据存放习惯是小端模式
    
    // inet_pton() 把字符串格式的 IP (如 "192.168.1.100") 转换为网络能识别的二进制格式
    if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported.\n";
        return false;
    }

    // 步骤 C：正式发起连接请求！
    // 这行代码执行时，你的网关就会向服务器发送 SYN 包，开始进行 TCP 三次握手
    // sockaddr是为了提供一个通用的“基类”
    int connect_result = connect(sock_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    // sizeof(server_addr)是为了占位符，16位
    if (connect_result < 0) {
        std::cerr << "Connection to server failed.\n";
        return false;
    }

    is_connected = true;
    std::cout << "Successfully connected to server " << server_ip << ":" << server_port << "\n";
    return true;
}

bool TcpClient::sendData(const std::string &data){
    if(!is_connected){
        std::cerr << "Not connecting the server.\n";
        return false;
    }

    /* send函数参数：号码牌，数据指针，数据长度，标志位(通常填写0)
    ssize_t 是有符号整数，用来接收发送成功的字节数 */
    ssize_t bytes_sent = send(sock_fd, data.c_str(), data.length(), 0);

    if(bytes_sent == -1){
        std::cerr << "Failed to send the message\n";
        return false;
    }

    std::cout << ">>> Successfully send " << bytes_sent << " to the buffer.\n";
    return true;
}

// 接收数据：等待服务器下发更新指令
std::string TcpClient::receiveData(int buffer_size){
    if(!is_connected) return "";

    // 准备一个字符数组作为“小推车”，用来把数据从内核拉到用户空间
    char buffer[buffer_size];

    std::cout << "<<< Waiting the server to answer...(Program will stuck here)\n";
    // resv函数：默认阻塞模式，如果没有数据，程序会卡在这里
    // 注意：只接收buffer_size - 1的长度，留一个位置给结束符号“\0”
    ssize_t bytes_received = recv(sock_fd, buffer, buffer_size - 1, 0);

    if(bytes_received > 0){
        // 成功收到数据，手动添加字符串结束符，转成string
        buffer[bytes_received] = '\0';
        std::string reply(buffer);
        std::cout << "  [Received content] " << reply;
        return reply;
    }
    else if(bytes_received == 0){
        // recv返回0，代表对服务器调用了close()，触发四次回首
        std::cout << "Server has disconnected.\n";
        is_connected = false;
    }
    else{
        std::cerr << "Fail happened when receiving the data.\n";
    }

    return "";
}
