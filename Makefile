# Makefile for Client-Server Fork Lab

CC = gcc
CXX = g++
CFLAGS = -Wall -g
CXXFLAGS = -Wall -g -std=c++11 -pthread

# Exercise 1 - C
ex1: server_ex1 client_ex1

server_ex1: server.c
	$(CC) $(CFLAGS) server.c -o server

client_ex1: client.c
	$(CC) $(CFLAGS) client.c -o client

# Exercise 2 - C++
ex2: server_ex2 client_ex2

server_ex2: server.cpp
	$(CXX) $(CXXFLAGS) server.cpp -o server_cpp

client_ex2: client.cpp
	$(CXX) $(CXXFLAGS) client.cpp -o client_cpp

# Exercise 3
ex3: server_ex3.cpp client_ex3.cpp
	$(CXX) $(CXXFLAGS) server_ex3.cpp -o server_ex3
	$(CXX) $(CXXFLAGS) client_ex3.cpp -o client_ex3

# Exercise 4
ex4: server_ex4.cpp client_ex4.cpp
	$(CXX) $(CXXFLAGS) server_ex4.cpp -o server_ex4
	$(CXX) $(CXXFLAGS) client_ex4.cpp -o client_ex4

# Exercise 5
ex5: server_ex5.cpp client_ex5.cpp
	$(CXX) $(CXXFLAGS) server_ex5.cpp -o server_ex5
	$(CXX) $(CXXFLAGS) client_ex5.cpp -o client_ex5

# Exercise 6
ex6: server_ex6.cpp client_ex6.cpp
	$(CXX) $(CXXFLAGS) server_ex6.cpp -o server_ex6
	$(CXX) $(CXXFLAGS) client_ex6.cpp -o client_ex6

# Exercise 7
ex7: server_ex7.cpp client_ex7.cpp
	$(CXX) $(CXXFLAGS) server_ex7.cpp -o server_ex7
	$(CXX) $(CXXFLAGS) client_ex7.cpp -o client_ex7

# Build all exercises
all: ex1 ex2 ex3 ex4 ex5 ex6 ex7

# Clean all compiled files
clean:
	rm -f server client server_cpp client_cpp
	rm -f server_ex3 client_ex3
	rm -f server_ex4 client_ex4
	rm -f server_ex5 client_ex5
	rm -f server_ex6 client_ex6
	rm -f server_ex7 client_ex7
	rm -f server_errors.log

# Clean shared memory
clean_shm:
	ipcrm -M 1234 2>/dev/null || true
	ipcrm -M 5678 2>/dev/null || true

.PHONY: all clean clean_shm ex1 ex2 ex3 ex4 ex5 ex6 ex7