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

    // 3. Адреса сервера
    std::string serverIP = "127.0.0.1";
    int serverPort = 55000;

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverIP.c_str(), &serverAddr.sin_addr);

    std::cout << "UDP client started. Server " << serverIP << ":" << serverPort << "\n";
    std::cout << "Type messages and press Enter. Type 'exit' to quit.\n\n";

    const int BUF_SIZE = 4096;
    char buffer[BUF_SIZE];

    while (true) {
        std::string userInput;
        std::cout << "> ";
        std::getline(std::cin, userInput);

        if (userInput.empty())
            continue;

        // Відправляємо повідомлення серверу
        int bytesSent = sendto(
            udpSocket,
            userInput.c_str(),
            (int)userInput.size(),
            0,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr)
        );

        if (bytesSent == SOCKET_ERROR) {
            std::cerr << "sendto() failed, error: " << WSAGetLastError() << "\n";
            break;
        }

        if (userInput == "exit") {
            std::cout << "Exiting...\n";
            break;
        }

        // Чекаємо відповідь сервера
        ZeroMemory(buffer, BUF_SIZE);
        sockaddr_in fromAddr{};
        int fromLen = sizeof(fromAddr);

        int bytesReceived = recvfrom(
            udpSocket,
            buffer,
            BUF_SIZE,
            0,
            (sockaddr*)&fromAddr,
            &fromLen
        );

        if (bytesReceived == SOCKET_ERROR) {
            std::cerr << "recvfrom() failed, error: " << WSAGetLastError() << "\n";
            break;
        }

        std::string reply(buffer, bytesReceived);
        std::cout << reply << "\n";
    }

    closesocket(udpSocket);
    WSACleanup();
    return 0;
}
