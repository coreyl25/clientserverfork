#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <thread>

#define PORT 8080
#define BUFFER_SIZE 1024

using namespace std;

bool running = true;

void receive_messages(int sock) {
    char buffer[BUFFER_SIZE];
    
    while (running) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(sock, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read > 0) {
            cout << "\n" << buffer << endl;
            cout << "Enter message: " << flush;
        } else if (bytes_read == 0) {
            cout << "\nServer disconnected" << endl;
            running = false;
            break;
        }
    }
}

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
    
    cout << "Connected to broadcast server (Exercise 7). Type 'exit' to quit." << endl;
    cout << "Your messages will be broadcasted to all other connected clients." << endl;
    
    // Start thread to receive messages
    thread receiver(receive_messages, sock);
    
    while (running) {
        cout << "Enter message: ";
        cin.getline(buffer, BUFFER_SIZE);
        
        if (!running) break;
        
        send(sock, buffer, strlen(buffer), 0);
        
        if (strcmp(buffer, "exit") == 0) {
            cout << "Exiting..." << endl;
            running = false;
            break;
        }
    }
    
    receiver.join();
    close(sock);
    return 0;
}