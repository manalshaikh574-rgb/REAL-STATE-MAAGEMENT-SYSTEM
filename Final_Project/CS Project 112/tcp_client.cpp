#include "tcp_client.h"
#include <iostream>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

using namespace std;

// Starts AI help/chat mode using TCP socket connection
void startHelpMode() {

    // Windows-specific socket initialization
    #ifdef _WIN32

        WSADATA wsa;

        // Initialize Winsock library
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {

            cout << "Failed to initialize Winsock." << endl;

            return;
        }

    #endif

    // Create TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Socket creation validation
    if (sock < 0) {

        cout << "Error: Could not create socket!" << endl;

        return;
    }

    // Server address structure
    sockaddr_in server;

    // Specify IPv4 address family
    server.sin_family = AF_INET;

    // Set server port number
    server.sin_port = htons(10000);

    // Set localhost IP address
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Attempt connection with Python server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {

        cout << "Error: Could not connect to Python server!" << endl;

        // Windows-specific socket cleanup
        #ifdef _WIN32

            closesocket(sock);

            WSACleanup();

        #else

            // Linux socket cleanup
            close(sock);

        #endif

        return;
    }

    // Display help mode instructions
    cout << "\n--- Help Mode (AI Assistant) ---\n";
    cout << "Ask your issue (type 'exit' to return)\n\n";

    // Continuous chat loop
    while (true) {

        string message;

        // Take user input
        cout << "You: ";

        getline(cin, message);

        // Exit condition
        if (message == "exit") break;

        // Send user message to server
        send(sock, message.c_str(), message.length(), 0);

        // Buffer for receiving assistant response
        char buffer[2048] = {0};

        // Receive response from server
        int bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0);

        // Connection failure handling
        if (bytesReceived <= 0) {

            cout << "Connection lost from server.\n";

            break;
        }

        // Ensure the string ends correctly
        buffer[bytesReceived] = '\0';

        // Display assistant response
        cout << "\nAssistant: " << buffer << "\n\n";
    }

    // Windows-specific socket closing
    #ifdef _WIN32

        closesocket(sock);

        WSACleanup();

    #else

        // Linux socket closing
        
        close(sock);

    #endif

    // Exit message
    cout << "--- Exiting Help Mode ---\n";
}