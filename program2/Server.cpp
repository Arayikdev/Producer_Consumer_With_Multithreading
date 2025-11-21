#include "Server.hpp"

Server::Server(int port) {
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
}

Server::~Server() {
    if (listen_sock != -1) close(listen_sock);
    if (client_sock != -1) close(client_sock);    
    if (buffer) delete[] buffer;
}


int Server::connection() {
    while (true) {
        if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            std::cout << "Error creating socket! Trying again." << std::endl; //Log
            sleep(1);
            continue;
        }

        int opt = 1;
        setsockopt(listen_sock, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
        setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        
        if (bind(listen_sock, (sockaddr*)&addr, sizeof(addr)) == -1) {
            std::cout << "Socket file binding error! Trying again." << std::endl; //log
            close(listen_sock);
            sleep(1);
            continue;
        }

        if (listen(listen_sock, 1) == -1) {
            std::cout << "Socket listening error! Trying again." << std::endl; //log
            close(listen_sock);
            sleep(1);
            continue;
        }

        while ((client_sock = accept(listen_sock, nullptr, nullptr)) == -1) {
            std::cout << "Socket accep error! Trying again." << std::endl;
            close(listen_sock);
            sleep(1);
            continue;
        }
        std::cout << "Connection successful" << std::endl;
        return client_sock;
    }
}

bool Server::checkInput(const std::string& input) {
    long long num;
    try {
        num = std::stoll(input);
    }
    catch (std::invalid_argument& e) {
        return false;
    }
    return input.length() > 2 && (num % 32) == 0;
}

void Server::dataProcessing() {
    size_t data_size = 1000;
    buffer = new char[data_size];
    while (true) {
        int count{0};
        if ((count = recv(client_sock, buffer, data_size, 0)) <= 0) {
            std::cout << "Data receiving error or client disconnected!!!" << std::endl; //Log
            sleep(1);
            while ((client_sock = accept(listen_sock, nullptr, nullptr)) == -1) {
                sleep(1);
                std::cout << "Client disconnect, waiting for a new connection" << std::endl; //log
            }
            std::cout << "Connection successful" << std::endl;
        }
        std::string result(buffer, count);
        std::stringstream ss(result);
        std::string tmp;
        while (std::getline(ss, tmp)) {
            if (tmp.back() == '\n') tmp.pop_back();
            if (checkInput(tmp)) {
                std::cout << "Receiving data: " << tmp << std::endl;
            }
            else {
                std::cout << "Invalid data received!!!" << std::endl;
            }
        }
    }
};