#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#include "json.hpp"        // підключаємо nlohmann::json
using nlohmann::json;

#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. WSAStartup
    WSADATA wsaData;
    int res = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (res != 0) {
        std::cerr << "WSAStartup failed: " << res << "\n";
        return 1;
    }

    // 2. Створюємо слушаючий сокет
    SOCKET listening = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listening == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54010);           // окремий порт для JSON-варианта
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "bind() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    if (listen(listening, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    std::cout << "JSON TCP server listening on port 54010...\n";

    // 3. Приймаємо клієнта
    sockaddr_in clientAddr{};
    int clientSize = sizeof(clientAddr);
    SOCKET clientSocket = accept(listening, (sockaddr*)&clientAddr, &clientSize);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "accept() failed, error: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    char clientIp[256];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));
    std::cout << "Client connected: " << clientIp
        << ":" << ntohs(clientAddr.sin_port) << "\n";

    closesocket(listening); // для простоти — один клієнт

    // 4. Приймаємо один JSON-пакет за раз (можна в циклі)
    const int BUF_SIZE = 4096;
    char buffer[BUF_SIZE];

    while (true) {
        ZeroMemory(buffer, BUF_SIZE);

        int bytesReceived = recv(clientSocket, buffer, BUF_SIZE, 0);
        if (bytesReceived > 0) {
            std::string msg(buffer, bytesReceived);

            if (msg == "exit") {
                std::cout << "Client requested exit.\n";
                break;
            }

            std::cout << "Raw JSON received: " << msg << "\n";

            try {
                json j = json::parse(msg);

                std::string name = j.value("name", "unknown");
                int age = j.value("age", -1);
                double score = j.value("averageScore", 0.0);

                std::cout << "Parsed struct:\n";
                std::cout << "  name         = " << name << "\n";
                std::cout << "  age          = " << age << "\n";
                std::cout << "  averageScore = " << score << "\n";

                // Формуємо відповідь у текстовому форматі (можна теж JSON)
                std::string reply = "Server: received user '" + name +
                    "', age=" + std::to_string(age) +
                    ", score=" + std::to_string(score);

                send(clientSocket, reply.c_str(), (int)reply.size(), 0);
            }
            catch (const std::exception& ex) {
                std::cerr << "JSON parse error: " << ex.what() << "\n";
                std::string err = "Server: invalid JSON\n";
                send(clientSocket, err.c_str(), (int)err.size(), 0);
            }
        }
        else if (bytesReceived == 0) {
            std::cout << "Client disconnected.\n";
            break;
        }
        else {
            std::cerr << "recv() failed, error: " << WSAGetLastError() << "\n";
            break;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    std::cout << "JSON TCP server stopped.\n";
    return 0;
}
