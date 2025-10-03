#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define TIMEOUT_SECONDS 10

using namespace std;

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    fd_set read_fds;
    struct timeval timeout;
    
    while (true) {
        FD_ZERO(&read_fds);
        FD_SET(client_sock, &read_fds);
        
        timeout.tv_sec = TIMEOUT_SECONDS;
        timeout.tv_usec = 0;
        
        int activity = select(client_sock + 1, &read_fds, NULL, NULL, &timeout);
        
        if (activity < 0) {
            perror("Select error");
            break;
        }
        
        if (activity == 0) {
            cout << "Client timeout - no message received in " << TIMEOUT_SECONDS << " seconds" << endl;
            const char* timeout_msg = "Connection closed due to timeout";
            write(client_sock, timeout_msg, strlen(timeout_msg));
            break;
        }
        
        if (FD_ISSET(client_sock, &read_fds)) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
            
            if (bytes_read <= 0) {
                cout << "Client disconnected" << endl;
                break;
            }
            
            buffer[strcspn(buffer, "\n")] = 0;
            cout << "Received: " << buffer << endl;
            
            if (strcmp(buffer, "exit") == 0) {
                cout << "Client requested exit" << endl;
                break;
            }
            
            string response = "Echo: " + string(buffer);
            write(client_sock, response.c_str(), response.length());
        }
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
    
    cout << "Server listening on port " << PORT << " (Exercise 5 - Timeout)..." << endl;
    cout << "Client timeout set to " << TIMEOUT_SECONDS << " seconds" << endl;
    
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