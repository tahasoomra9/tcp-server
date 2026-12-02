#include <iostream>
#include <cstring>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <WinSock2.h>
#include <Ws2tcpip.h>
#include <thread>

#define DEFAULT_BUFLEN 512


void handleClient(SOCKET clientSocket) {
    sockaddr_in clientInfo{};
    int clientInfoLen = sizeof(clientInfo);
    char clientIP[INET_ADDRSTRLEN]{};

    if (getpeername(clientSocket, reinterpret_cast<sockaddr*>(&clientInfo), &clientInfoLen) == SOCKET_ERROR)
    {
        std::cout << "Could not get client information: " << WSAGetLastError() << '\n';
        closesocket(clientSocket);
        return;
    }

    if (InetNtopA(AF_INET, &clientInfo.sin_addr, clientIP, INET_ADDRSTRLEN) == nullptr)
    {
        std::cout << "Could not format client IP: " << WSAGetLastError() << '\n';
        closesocket(clientSocket);
        return;
    }

    const int clientPort = ntohs(clientInfo.sin_port);
    const char* sending_buf = "Server Connected\n";
    int result = send(clientSocket, sending_buf, static_cast<int>(strlen(sending_buf)), 0);

    if (result == SOCKET_ERROR)
    {
        std::cout << "Send Failed: " << WSAGetLastError() << '\n';
    }
    else
    {
        std::cout << "Connected:  \n";
        std::cout << "Client IP:  " << clientIP << '\n';
        std::cout << "Client Port:  " << clientPort << '\n';
        std::cout << "Bytes Sent: " << result << '\n';
    }

    char recvbuf[DEFAULT_BUFLEN];
    do
    {
        result = recv(clientSocket, recvbuf, sizeof(recvbuf), 0);

        if (result > 0)
        {
            std::cout << "---------------\n";
            std::cout << "Client IP: " << clientIP << '\n';
            std::cout << "Received: " << result << " bytes\n";
            std::cout << "Message: ";
            std::cout.write(recvbuf, result);
            std::cout << '\n';
            std::cout << "---------------\n";
        }
        else if (result == 0)
        {
            std::cout << "Connection Closed\n";
            std::cout << "-----------------------------------------------" << '\n';
        }
        else
        {
            std::cout << "recv failed - Client closed: " << WSAGetLastError() << '\n';
            std::cout << "-----------------------------------------------" << '\n';
        }
    } while (result > 0);

    closesocket(clientSocket);
    std::cout << "Waiting for another Client .... \n";
}

int main()
{

    // initializing WSA
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    /**
     *
     * Creating a addrinfo struct called hints
     * that will specify the details we want
     */

    struct addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_INET;       // Ipv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_flags = AI_PASSIVE;     // fill in my IP

    result = getaddrinfo(nullptr, "3490", &hints, &res);

    /**
     * SERVER SOCKET
     * Creating a server socket here
     * it will contain IPV4
     * TCP CONNECTION
     *
     */

    SOCKET serverSocket = socket(

        res->ai_family,
        res->ai_socktype,
        res->ai_protocol);

    if (serverSocket == INVALID_SOCKET)
    {
        std::cout << "Invalid Socket: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }

    /**
     * BIND
     * get serverSocket Details
     * get the address
     * length of address in integers
     */

    result = bind(
        serverSocket,
        res->ai_addr,
        (int)res->ai_addrlen

    );

    if (result == SOCKET_ERROR) {
    std::cout << "Bind failed: " << WSAGetLastError() << '\n';

    closesocket(serverSocket);
    freeaddrinfo(res);
    WSACleanup();
    return 1;
}

    /**
     * Listen
     * wait for incoming requests
     */

    result = listen(serverSocket, SOMAXCONN);
    if (result == SOCKET_ERROR)
    {
        std::cout << "listen failed: " << WSAGetLastError() << "\n";
    }

    else
    {
        std::cout << "listening ... " << '\n';
    }

    // accept
    bool server_is_running = TRUE;

     while (server_is_running) 
    {
        
        struct sockaddr_storage their_addr;
        int addr_size = sizeof their_addr;
        SOCKET clientSocket = accept(serverSocket,
                          reinterpret_cast<sockaddr*>(&their_addr),
                          &addr_size
        );

        if (clientSocket == INVALID_SOCKET)
        {
            std::cout << "Accept failed: " << WSAGetLastError() << '\n';
            closesocket(serverSocket);
            freeaddrinfo(res);
            WSACleanup();
            return 1;
        }

        std::thread(handleClient, clientSocket).detach();
    }


    // clearing
    freeaddrinfo(res);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}