#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <ctime>
#include <vector>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 100
#define SHM_KEY 5678
#define LOG_FILE "server_errors.log"

using namespace std;

struct ClientList {
    int sockets[MAX_CLIENTS];
    int count;
};

void log_error(const string& message) {
    ofstream log_file(LOG_FILE, ios::app);
    if (log_file.is_open()) {
        time_t now = time(0);
        char* dt = ctime(&now);
        dt[strlen(dt) - 1] = '\0';
        log_file << "[" << dt << "] " << message << endl;
        log_file.close();
    }
}

void broadcast_message(const string& message, int sender_sock, ClientList* clients) {
    string broadcast_msg = "Broadcast: " + message;
    
    for (int i = 0; i < clients->count; i++) {
        if (clients->sockets[i] != sender_sock && clients->sockets[i] > 0) {
            int result = write(clients->sockets[i], broadcast_msg.c_str(), broadcast_msg.length());
            if (result < 0) {
                log_error("Failed to broadcast to socket " + to_string(clients->sockets[i]));
            }
        }
    }
}

void remove_client(int client_sock, ClientList* clients) {
    for (int i = 0; i < clients->count; i++) {
        if (clients->sockets[i] == client_sock) {
            for (int j = i; j < clients->count - 1; j++) {
                clients->sockets[j] = clients->sockets[j + 1];
            }
            clients->count--;
            break;
        }
    }
}

void handle_client(int client_sock, ClientList* clients) {
    char buffer[BUFFER_SIZE];
    
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read < 0) {
            log_error("Read error on socket " + to_string(client_sock));
            break;
        }
        
        if (bytes_read == 0) {
            log_error("Client disconnected - socket " + to_string(client_sock));
            cout << "Client disconnected" << endl;
            break;
        }
        
        buffer[strcspn(buffer, "\n")] = 0;
        cout << "Received from client " << client_sock << ": " << buffer << endl;
        
        if (strcmp(buffer, "exit") == 0) {
            cout << "Client " << client_sock << " requested exit" << endl;
            break;
        }
        
        // Broadcast to all other clients
        broadcast_message(string(buffer), client_sock, clients);
        
        // Send confirmation to sender
        string response = "Message broadcasted to " + to_string(clients->count - 1) + " other client(s)";
        int write_result = write(client_sock, response.c_str(), response.length());
        
        if (write_result < 0) {
            log_error("Write error on socket " + to_string(client_sock));
            break;
        }
    }
    
    remove_client(client_sock, clients);
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    
    // Create shared memory for client list
    int shm_id = shmget(SHM_KEY, sizeof(ClientList), IPC_CREAT | 0666);
    if (shm_id < 0) {
        log_error("Shared memory creation failed");
        perror("Shared memory creation failed");
        exit(1);
    }
    
    ClientList* clients = (ClientList*)shmat(shm_id, NULL, 0);
    if (clients == (void*)-1) {
        log_error("Shared memory attach failed");
        perror("Shared memory attach failed");
        exit(1);
    }
    
    clients->count = 0;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients->sockets[i] = -1;
    }
    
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
    
    cout << "Server listening on port " << PORT << " (Exercise 7 - Broadcast)..." << endl;
    cout << "Messages from clients will be broadcasted to all other connected clients" << endl;
    
    while (true) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);
        
        if (client_sock < 0) {
            log_error("Accept failed");
            perror("Accept failed");
            continue;
        }
        
        if (clients->count >= MAX_CLIENTS) {
            log_error("Maximum clients reached");
            cout << "Maximum clients reached, rejecting connection" << endl;
            close(client_sock);
            continue;
        }
        
        clients->sockets[clients->count] = client_sock;
        clients->count++;
        
        cout << "New client connected (Total: " << clients->count << ")" << endl;
        
        pid_t pid = fork();
        
        if (pid < 0) {
            log_error("Fork failed");
            perror("Fork failed");
            clients->count--;
            close(client_sock);
            continue;
        }
        
        if (pid == 0) {
            close(server_sock);
            handle_client(client_sock, clients);
            shmdt(clients);
            exit(0);
        }
        
        close(client_sock);
    }
    
    shmdt(clients);
    shmctl(shm_id, IPC_RMID, NULL);
    
    return 0;
}