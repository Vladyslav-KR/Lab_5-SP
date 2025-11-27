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

    // 2. Створення сокета
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    // 3. Адреса сервера
    std::string serverIP = "127.0.0.1";
    int serverPort = 54000;

    sockaddr_in hint{};
    hint.sin_family = AF_INET;
    hint.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverIP.c_str(), &hint.sin_addr);

    // 4. Підключення
    if (connect(sock, (sockaddr*)&hint, sizeof(hint)) == SOCKET_ERROR) {
        std::cerr << "connect() failed, error: " << WSAGetLastError() << "\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server " << serverIP << ":" << serverPort << "\n";

    // 5. Цикл спілкування
    while (true) {
        std::string userInput;
        std::cout << "> ";
        std::getline(std::cin, userInput);

        if (userInput.empty())
            continue;

        int sendRes = send(sock, userInput.c_str(), userInput.size(), 0);
        if (sendRes == SOCKET_ERROR) {
            std::cerr << "send() failed, error: " << WSAGetLastError() << "\n";
            break;
        }

        if (userInput == "exit") {
            std::cout << "Disconnecting...\n";
            break;
        }

        char buf[4096];
        ZeroMemory(buf, 4096);

        int bytesReceived = recv(sock, buf, 4096, 0);
        if (bytesReceived > 0) {
            std::cout << "Server: " << std::string(buf, bytesReceived) << "\n";
        }
        else if (bytesReceived == 0) {
            std::cout << "Server closed connection.\n";
            break;
        }
        else {
            std::cerr << "recv() failed, error: " << WSAGetLastError() << "\n";
            break;
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

