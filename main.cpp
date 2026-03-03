#include<iostream>
#include "TcpClient.h"

int main(){
    /*
    127.0.0.1是本地环回地址，意思是“我自己连自己”
    8080是一个随便的端口号
    */
    TcpClient my_gateway("127.0.0.1", 8080);

    std::cout << "--- OTA Gateway Launch ---\n";

    if (my_gateway.connectToServer()) {
        // 1. 组装一段 JSON 格式的字符串（实际项目中通常会用到 JSON 库）
        // \n 是为了让服务端的 nc 打印时能换行，看得更清楚
        std::string request = "{\"device\": \"gateway_01\", \"action\": \"check_update\", \"current_version\": \"v1.0\"}\n";
        
        // 2. 发送请求
        my_gateway.sendData(request);

        // 3. 接收服务器的响应
        std::string response = my_gateway.receiveData(1024);
        
        std::cout << "--- Interaction complete, ready to exit and disconnect. ---\n";
    }

    return 0;
}