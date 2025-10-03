#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

using namespace std;

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(1);
    }
    
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }
    
    cout << "Connected to server (Exercise 5 - Timeout). Type 'exit' to quit." << endl;
    cout << "Note: Server will disconnect if no message is sent within 10 seconds." << endl;
    
    while (true) {
        cout << "Enter message: ";
        cin.getline(buffer, BUFFER_SIZE);
        
        send(sock, buffer, strlen(buffer), 0);
        
        if (strcmp(buffer, "exit") == 0) {
            cout << "Exiting..." << endl;
            break;
        }
        
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(sock, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read > 0) {
            cout << "Server response: " << buffer << endl;
        } else {
            cout << "Server disconnected" << endl;
            break;
        }
    }
    
    close(sock);
    return 0;
}