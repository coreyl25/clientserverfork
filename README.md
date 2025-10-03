# clientserverfork
# Client-Server Fork Lab - Operating Systems

This repository contains implementations for all 7 exercises in the Client-Server Fork Lab assignment.


## Compilation Instructions

```bash
make all
```

## Running Instructions

Open two terminal windows (one for server, one for client).

### Exercise 1: Basic Fork-Based Server (C)

**Terminal 1 (Server):**
```bash
./server
```

**Terminal 2 (Client):**
```bash
./client
```

### Exercise 2: Fork-Based Server (C++)

**Terminal 1 (Server):**
```bash
./server_cpp
```

**Terminal 2 (Client):**
```bash
./client_cpp
```

### Exercise 3: Multiple Messages

**Terminal 1 (Server):**
```bash
./server_ex3
```

**Terminal 2 (Client):**
```bash
./client_ex3
```

Type messages and press Enter. Type `exit` to disconnect.

### Exercise 4: Client Counter

**Terminal 1 (Server):**
```bash
./server_ex4
```

**Terminals 2, 3, 4... (Multiple Clients):**
```bash
./client_ex4
```

The server will display the count of active clients. You can open multiple client terminals to test.

### Exercise 5: Timeout Mechanism

**Terminal 1 (Server):**
```bash
./server_ex5
```

**Terminal 2 (Client):**
```bash
./client_ex5
```

If no message is sent within 10 seconds, the server will disconnect the client.

### Exercise 6: Error Handling

**Terminal 1 (Server):**
```bash
./server_ex6
```

**Terminal 2 (Client):**
```bash
./client_ex6
```

Errors are logged to `server_errors.log`. Check the log file:
```bash
cat server_errors.log
```

### Exercise 7: Broadcast Messages

**Terminal 1 (Server):**
```bash
./server_ex7
```

**Terminals 2, 3, 4... (Multiple Clients):**
```bash
./client_ex7
```

Messages from one client are broadcasted to all other connected clients.