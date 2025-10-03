#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

using namespace std;

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read <= 0) {
            cout << "Client disconnected" << endl;
            break;
        }
        
        // Remove newline if present
        buffer[strcspn(buffer, "\n")] = 0;
        
        cout << "Received: " << buffer << endl;
        
        // Check for exit command
        if (strcmp(buffer, "exit") == 0) {
            cout << "Client requested exit" << endl;
            break;
        }
        
        // Echo back with prefix
        string response = "Echo: " + string(buffer);
        write(client_sock, response.c_str(), response.length());
    }
    
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    
    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }
    
    if (listen(server_sock, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }
    
    cout << "Server listening on port " << PORT << " (Exercise 3)..." << endl;
    
    while (true) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);
        
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        cout << "New client connected" << endl;
        
        if (fork() == 0) {
            close(server_sock);
            handle_client(client_sock);
            exit(0);
        }
        
        close(client_sock);
    }
    
    return 0;
}