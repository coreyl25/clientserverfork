#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <ctime>

#define PORT 8080
#define BUFFER_SIZE 1024
#define TIMEOUT_SECONDS 10
#define LOG_FILE "server_errors.log"

using namespace std;

void log_error(const string& message) {
    ofstream log_file(LOG_FILE, ios::app);
    if (log_file.is_open()) {
        time_t now = time(0);
        char* dt = ctime(&now);
        dt[strlen(dt) - 1] = '\0'; // Remove newline
        log_file << "[" << dt << "] " << message << endl;
        log_file.close();
    }
}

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
            log_error("Select error for client socket " + to_string(client_sock));
            perror("Select error");
            break;
        }
        
        if (activity == 0) {
            log_error("Client timeout - socket " + to_string(client_sock));
            cout << "Client timeout - no message received in " << TIMEOUT_SECONDS << " seconds" << endl;
            const char* timeout_msg = "Connection closed due to timeout";
            write(client_sock, timeout_msg, strlen(timeout_msg));
            break;
        }
        
        if (FD_ISSET(client_sock, &read_fds)) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
            
            if (bytes_read < 0) {
                log_error("Read error on socket " + to_string(client_sock));
                perror("Read error");
                break;
            }
            
            if (bytes_read == 0) {
                log_error("Client disconnected - socket " + to_string(client_sock));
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
            int write_result = write(client_sock, response.c_str(), response.length());
            
            if (write_result < 0) {
                log_error("Write error on socket " + to_string(client_sock));
                perror("Write error");
                break;
            }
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
        log_error("Socket creation failed");
        perror("Socket creation failed");
        exit(1);
    }
    
    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        log_error("Setsockopt failed");
        perror("Setsockopt failed");
        exit(1);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        log_error("Bind failed on port " + to_string(PORT));
        perror("Bind failed");
        exit(1);
    }
    
    if (listen(server_sock, 5) < 0) {
        log_error("Listen failed");
        perror("Listen failed");
        exit(1);
    }
    
    cout << "Server listening on port " << PORT << " (Exercise 6 - Error Handling)..." << endl;
    cout << "Errors logged to " << LOG_FILE << endl;
    
    while (true) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);
        
        if (client_sock < 0) {
            log_error("Accept failed");
            perror("Accept failed");
            continue;
        }
        
        cout << "New client connected" << endl;
        
        pid_t pid = fork();
        
        if (pid < 0) {
            log_error("Fork failed");
            perror("Fork failed");
            close(client_sock);
            continue;
        }
        
        if (pid == 0) {
            close(server_sock);
            handle_client(client_sock);
            exit(0);
        }
        
        close(client_sock);
    }
    
    return 0;
}