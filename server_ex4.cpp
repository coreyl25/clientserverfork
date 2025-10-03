#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SHM_KEY 1234

using namespace std;

struct SharedCounter {
    int active_clients;
};

void handle_client(int client_sock, SharedCounter* counter) {
    char buffer[BUFFER_SIZE];
    
    while (true) {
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
    
    // Decrement counter
    counter->active_clients--;
    cout << "Active clients: " << counter->active_clients << endl;
    
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    
    // Create shared memory for counter
    int shm_id = shmget(SHM_KEY, sizeof(SharedCounter), IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("Shared memory creation failed");
        exit(1);
    }
    
    SharedCounter* counter = (SharedCounter*)shmat(shm_id, NULL, 0);
    if (counter == (void*)-1) {
        perror("Shared memory attach failed");
        exit(1);
    }
    
    counter->active_clients = 0;
    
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
    
    cout << "Server listening on port " << PORT << " (Exercise 4 - Client Counter)..." << endl;
    
    while (true) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);
        
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Increment counter
        counter->active_clients++;
        cout << "New client connected. Active clients: " << counter->active_clients << endl;
        
        if (fork() == 0) {
            close(server_sock);
            handle_client(client_sock, counter);
            shmdt(counter);
            exit(0);
        }
        
        close(client_sock);
    }
    
    // Cleanup
    shmdt(counter);
    shmctl(shm_id, IPC_RMID, NULL);
    
    return 0;
}