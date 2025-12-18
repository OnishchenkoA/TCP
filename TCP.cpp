#include "stdafx.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#define _CRT_SECURE_NO_WARNINGS


int main() {
	const char* SERVER_IP = "127.0.0.1";
	const int   SERVER_PORT = 8080;
	const std::string TEST_MESSAGE = "Hello from TCP client";
	SOCKET sockfd;
	struct sockaddr_in server_addr;
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		std::cerr << "WSAStartup failed\n";
		return EXIT_FAILURE;
	}
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == INVALID_SOCKET) {
		std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
		WSACleanup();
		return EXIT_FAILURE;
	}
	std::cout << "Socket created (fd=" << sockfd << ")\n";
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);
	int result = InetPtonA(AF_INET, SERVER_IP, &server_addr.sin_addr);
	if (result != 1) {
		std::cerr << "Invalid IP address\n";
		closesocket(sockfd);
		WSACleanup();
		return EXIT_FAILURE;
	}
	if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
		std::cerr << "Connect failed: " << WSAGetLastError() << "\n";
		closesocket(sockfd);
		WSACleanup();
		return EXIT_FAILURE;
	}
	std::cout << "Connected to " << SERVER_IP << ":" << SERVER_PORT << "\n";
	if (send(sockfd, TEST_MESSAGE.c_str(), static_cast<int>(TEST_MESSAGE.length()), 0) == SOCKET_ERROR) {
		std::cerr << "Send failed: " << WSAGetLastError() << "\n";
		closesocket(sockfd);
		WSACleanup();
		return EXIT_FAILURE;
	}
	std::cout << "Sent: " << TEST_MESSAGE << "\n";
	char buffer[1024] = { 0 };
	int bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

	if (bytes_received > 0) {
		buffer[bytes_received] = '\0';
		std::cout << "Received: " << buffer << "\n";
	}
	else if (bytes_received == 0) {
		std::cout << "Server closed connection\n";
	}
	else {
		std::cerr << "Receive failed: " << WSAGetLastError() << "\n";
	}
	closesocket(sockfd);
	WSACleanup();
	std::cout << "Connection closed\n";
	return EXIT_SUCCESS;
}

