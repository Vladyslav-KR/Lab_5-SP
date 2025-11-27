# Лабораторна робота №5  
## Мережеве програмування (Windows Sockets API)

**Дисципліна:** Системне програмування  
**Мета роботи:**  
Ознайомитись з мережевим програмуванням у Windows, навчитися створювати TCP/UDP клієнт-серверні програми, працювати з багатопотоковістю та реалізувати передачу складних структур даних за допомогою JSON.

##  Зміст

1. [Мета роботи](#мета-роботи)  
2. [Використані технології](#використані-технології)  
3. [Структура проєкту](#структура-проєкту)  
4. [1. TCP-сервер](#1-tcp-сервер)  
5. [2. TCP-клієнт](#2-tcp-клієнт)  
6. [3. Багатопоточний TCP-сервер](#3-багатопоточний-tcp-сервер)  
7. [4. UDP-сервер і клієнт](#4-udp-сервер-і-клієнт)  
8. [5. JSON-серіалізація структур у TCP](#5-json-серіалізація-структур-у-tcp)  
9. [Приклади запуску](#приклади-запуску)  
10. [Висновки](#висновки)


## Мета роботи

Ознайомитися з основами мережевого програмування у Windows, навчитися розробляти клієнт-серверні додатки з використанням протоколів TCP та UDP, а також освоїти серіалізацію та десеріалізацію даних для передачі складних структур по мережі.


## Використані технології

- **Мова:** C++  
- **Платформа:** Windows  
- **Бібліотеки:**  
  - Windows Sockets API (WinSock2)  
  - std::thread або CreateThread (WinAPI)  
  - Бібліотека для JSON: _nlohmann/json (json.hpp)_  


## Структура проєкту
Lab_5/
├── TcpServer/ # Простіший TCP сервер
├── TcpClient/ # Простий TCP клієнт
├── MultiTcpServer/ # Багатопоточний TCP сервер
├── UdpServer/ # UDP сервер
├── UdpClient/ # UDP клієнт
├── TcpJsonServer/ # TCP сервер з JSON
├── TcpJsonClient/ # TCP клієнт з JSON
└── json.hpp # JSON бібліотека




# 1. TCP-сервер

### Функціональність:
- Ініціалізація WinSock.
- Створення TCP сокета.
- Прив’язка до порту (`bind()`).
- Прослуховування (`listen()`).
- Прийом клієнтів (`accept()`).
- Обробка запитів (`recv()`, `send()`).

### Основні функції WinAPI:
```cpp
WSAStartup();
socket();
bind();
listen();
accept();
recv();
send();
closesocket();


 $ 2. TCP-клієнт
Функціональність:

Підключення до сервера (connect()).

Відправлення та отримання даних.

Коректне завершення роботи.

# 3. Багатопоточний TCP-сервер
Реалізація:

Після accept() запускається окремий потік:
CreateThread(NULL, 0, ClientThread, (LPVOID)client_socket, 0, NULL);

Сервер може одночасно приймати кілька клієнтів.

Використано синхронізацію для доступу до спільних ресурсів (якщо необхідно).

# 4. UDP-сервер і клієнт
UDP сервер:

Використовує socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)

Очікує повідомлення від будь-якого клієнта.

Відправляє відповідь через sendto().

UDP клієнт:

Відправляє текстові повідомлення.

Отримує відповідь у режимі реального часу.

Разом формують простий чат.

# 5. JSON-серіалізація структур у TCP

Для передачі структури:
struct User {
    std::string name;
    int age;
    double averageScore;
};

Клієнт формує JSON:
json j;
j["name"] = user.name;
j["age"] = user.age;
j["averageScore"] = user.averageScore;

std::string data = j.dump();
send(socket, data.c_str(), data.size(), 0);

Сервер розбирає JSON:
json j = json::parse(buffer);
User u;
u.name = j["name"];
u.age = j["age"];
u.averageScore = j["averageScore"];

json j = json::parse(buffer);
User u;
u.name = j["name"];
u.age = j["age"];
u.averageScore = j["averageScore"];
Сервер надсилає відповідь у форматі JSON або тексту.

# Приклади запуску
TCP JSON клієнт:
Enter user name: Vlad
Enter age: 20
Enter average score: 89.5
Sending JSON: {"name":"Vlad","age":20,"averageScore":89.5}
Server reply: Server received user 'Vlad', age=20, score=89.5

Client connected: 127.0.0.1
Raw JSON: {"name":"Vlad","age":20,"averageScore":89.5}
Parsed:
 name = Vlad
 age = 20
 score = 89.5

UDP
[Client] Hello server!
[Server] Received: Hello server!


Висновки

У ході виконання лабораторної роботи:
-Отримано практичні навички роботи з Windows Sockets API.
-Реалізовано TCP-клієнт, TCP-сервер, а також багатопоточний TCP-сервер, що дозволяє обслуговувати одночасно декілька клієнтів.
-Створено UDP чат, котрий працює в режимі реального часу.
-Освоєно серіалізацію/десеріалізацію складних структур у форматі JSON для передачі даних через мережу.
-Проведено порівняння моделей взаємодії (TCP vs UDP).


