#include "Server.hpp"

int main(int argc, const char* argv[]) {
    if (argc < 2) {
        std::cout << "Error! Please enter the port number" << std::endl;
        return 1;
    }
    int port{};
    try {
        port = std::stoi(argv[1]);
    }
    catch (std::invalid_argument& e) {
        std::cout << "Invalid port number" << std::endl;
        return 1;
    }
    Server obj(port);
    obj.connection();
    obj.dataProcessing();
}