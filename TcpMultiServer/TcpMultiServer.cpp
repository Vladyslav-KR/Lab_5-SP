#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <thread>
#include <mutex>

#pragma comment(lib, "ws2_32.lib")

std::mutex consoleMutex;

// Потокова функція обробки клієнта
void HandleClient(SOCKET clientSocket, sockaddr_in clientAddr) {
    char clientIP[256];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, sizeof(clientIP));

    {
        std::lock_guard<std::mutex> lock(consoleMutex);
        std::cout << "[THREAD] Client connected: "
            << clientIP << ":" << ntohs(clientAddr.sin_port) << "\n";
    }

    char buffer[4096];

    while (true) {
        ZeroMemory(buffer, sizeof(buffer));

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytesReceived > 0) {
            std::string msg(buffer, bytesReceived);

            {
                std::lock_guard<std::mutex> lock(consoleMutex);
                std::cout << "[" << clientIP << "] says: " << msg << "\n";
            }

            // Команда на вихід
            if (msg == "exit") {
                {
                    std::lock_guard<std::mutex> lock(consoleMutex);
                    std::cout << "[" << clientIP << "] disconnected.\n";
                }
                break;
            }

            // Echo назад
            send(clientSocket, msg.c_str(), (int)msg.size(), 0);
        }
        else if (bytesReceived == 0) {
            // Клієнт відключився
            {
                std::lock_guard<std::mutex> lock(consoleMutex);
                std::cout << "[" << clientIP << "] connection closed.\n";
            }
            break;
        }
        else {
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cerr << "recv() error: " << WSAGetLastError() << "\n";
            break;
        }
    }

    closesocket(clientSocket);
}

int main() {
    // 1. WSA Startup
    WSADATA wsaData;
    int res = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (res != 0) {
        std::cerr << "WSAStartup failed: " << res << "\n";
        return 1;
    }

    // 2. socket()
    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == INVALID_SOCKET) {
        std::cerr << "socket() failed, error: " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }

    // 3. bind()
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "bind() failed: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    // 4. listen()
    if (listen(listening, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen() failed: " << WSAGetLastError() << "\n";
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    std::cout << "MULTI-CLIENT TCP SERVER STARTED (port 54000)\n";

    // 5. Основний цикл прийому клієнтів
    while (true) {
        sockaddr_in clientAddr{};
        int addrSize = sizeof(clientAddr);

        SOCKET clientSocket = accept(listening, (sockaddr*)&clientAddr, &addrSize);

        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "accept() failed: " << WSAGetLastError() << "\n";
            continue;
        }

        // Запускаємо новий потік обробки
        std::thread clientThread(HandleClient, clientSocket, clientAddr);
        clientThread.detach(); // потік працює самостійно
    }

    // Ніколи сюди не дійдемо у цьому варіанті :)
    closesocket(listening);
    WSACleanup();
    return 0;
}
