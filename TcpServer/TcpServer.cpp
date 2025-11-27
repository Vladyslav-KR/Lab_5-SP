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
    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    // 3. Прив'язка до IP/порту
    sockaddr_in serverHint{};
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(54000);
    serverHint.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR) {
        std::cerr << "bind() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    // 4. Початок прослуховування
    if (listen(listening, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    std::cout << "Server started. Listening on port 54000...\n";

    // 5. Приймаємо клієнта
    sockaddr_in clientHint{};
    int clientSize = sizeof(clientHint);

    SOCKET clientSocket = accept(listening, (sockaddr*)&clientHint, &clientSize);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "accept() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    // Виводимо інформацію про клієнта
    char clientIP[256];
    inet_ntop(AF_INET, &clientHint.sin_addr, clientIP, 256);

    std::cout << "Client connected: " << clientIP
        << ":" << ntohs(clientHint.sin_port) << "\n";

    closesocket(listening); // більше не слухаємо

    // 6. Обмін даними
    char buf[4096];
    while (true) {
        ZeroMemory(buf, 4096);

        int bytesReceived = recv(clientSocket, buf, 4096, 0);
        if (bytesReceived > 0) {
            std::string msg(buf, bytesReceived);
            std::cout << "Received: " << msg << "\n";

            if (msg == "exit") {
                std::cout << "Client requested disconnect.\n";
                break;
            }

            // Відправляємо echo назад
            send(clientSocket, buf, bytesReceived, 0);
        }
        else if (bytesReceived == 0) {
            std::cout << "Client disconnected.\n";
            break;
        }
        else {
            std::cerr << "recv() failed. Error: " << WSAGetLastError() << "\n";
            break;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    std::cout << "Server stopped.\n";
    return 0;
}

