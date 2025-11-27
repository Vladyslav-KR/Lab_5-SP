#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. Ініціалізація WinSock
    WSADATA wsaData;
    int res = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (res != 0) {
        std::cerr << "WSAStartup failed: " << res << "\n";
        return 1;
    }

    // 2. Створюємо UDP-сокет
    SOCKET udpSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (udpSocket == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    // 3. Прив'язуємо до порту 55000
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(55000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;   // слухати всі інтерфейси

    if (bind(udpSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "bind() failed, error: " << WSAGetLastError() << "\n";
        closesocket(udpSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "UDP server started. Listening on port 55000...\n";

    // 4. Основний цикл чату
    const int BUF_SIZE = 4096;
    char buffer[BUF_SIZE];

    sockaddr_in clientAddr{};
    int clientAddrLen = sizeof(clientAddr);

    while (true) {
        ZeroMemory(buffer, BUF_SIZE);
        clientAddrLen = sizeof(clientAddr);

        // отримуємо повідомлення від будь-якого клієнта
        int bytesReceived = recvfrom(
            udpSocket,
            buffer,
            BUF_SIZE,
            0,
            (sockaddr*)&clientAddr,
            &clientAddrLen
        );

        if (bytesReceived == SOCKET_ERROR) {
            std::cerr << "recvfrom() failed, error: " << WSAGetLastError() << "\n";
            continue; // не зупиняємось через одне падіння
        }

        std::string msg(buffer, bytesReceived);

        char clientIp[256];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));
        int clientPort = ntohs(clientAddr.sin_port);

        std::cout << "[Client " << clientIp << ":" << clientPort << "] " << msg << "\n";

        if (msg == "exit") {
            std::cout << "Client requested exit. (Server continues)\n";
            // не закриваємо сервер, просто не відповідаємо
            continue;
        }

        // Ехо-відповідь клієнту
        std::string reply = "Server echo: " + msg;
        int bytesSent = sendto(
            udpSocket,
            reply.c_str(),
            (int)reply.size(),
            0,
            (sockaddr*)&clientAddr,
            clientAddrLen
        );

        if (bytesSent == SOCKET_ERROR) {
            std::cerr << "sendto() failed, error: " << WSAGetLastError() << "\n";
        }
    }

    closesocket(udpSocket);
    WSACleanup();
    return 0;
}
