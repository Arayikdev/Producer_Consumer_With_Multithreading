#ifndef SERVER_HEADER
#define SERVER_HEADER
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sstream>
#include <unistd.h> 

class Server {
    private:
        int listen_sock{-1};
        int client_sock{-1};
        sockaddr_in addr;
        char* buffer{nullptr};
        
        bool checkInput(const std::string& input);
    public:
        Server(int port);
        ~Server();
        int connection();
        void dataProcessing();
};
#endif