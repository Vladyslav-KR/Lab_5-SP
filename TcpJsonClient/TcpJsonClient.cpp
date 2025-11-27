#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#include "json.hpp"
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

    // 2. socket()
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    // 3. Підключення до сервера (localhost:54010)
    std::string serverIP = "127.0.0.1";
    int serverPort = 54010;

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverIP.c_str(), &serverAddr.sin_addr);

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "connect() failed, error: " << WSAGetLastError() << "\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to JSON server " << serverIP << ":" << serverPort << "\n";

    while (true) {
        std::string name;
        std::string ageStr;
        std::string scoreStr;

        std::cout << "\nEnter user name (or 'exit' to quit): ";
        std::getline(std::cin, name);

        if (name == "exit") {
            // шлемо exit як окреме повідомлення
            std::string exitMsg = "exit";
            send(sock, exitMsg.c_str(), (int)exitMsg.size(), 0);
            break;
        }

        std::cout << "Enter age: ";
        std::getline(std::cin, ageStr);

        std::cout << "Enter average score: ";
        std::getline(std::cin, scoreStr);

        int age = std::stoi(ageStr);
        double score = std::stod(scoreStr);

        // Формуємо JSON
        json j;
        j["name"] = name;
        j["age"] = age;
        j["averageScore"] = score;

        std::string jsonStr = j.dump(); // серіалізація в текст

        std::cout << "Sending JSON: " << jsonStr << "\n";

        // Відправка JSON рядка
        int sendRes = send(sock, jsonStr.c_str(), (int)jsonStr.size(), 0);
        if (sendRes == SOCKET_ERROR) {
            std::cerr << "send() failed, error: " << WSAGetLastError() << "\n";
            break;
        }

        // Читаємо відповідь сервера
        char buffer[4096];
        ZeroMemory(buffer, sizeof(buffer));

        int bytesReceived = recv(sock, buffer, sizeof(buffer), 0);
        if (bytesReceived > 0) {
            std::string reply(buffer, bytesReceived);
            std::cout << "Server reply: " << reply << "\n";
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
    std::cout << "Client finished.\n";
    return 0;
}
