#include "Producer_Consumer.hpp"

int main(int argc, const char* argv[]) {
    if (argc < 3) {
        std::cout << "Error! Please enter the port number and server IP addres" << std::endl;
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
    signal(SIGPIPE, SIG_IGN);
    std::shared_ptr<std::queue<std::string>> buffer{std::make_shared<std::queue<std::string>>()};
    std::shared_ptr<std::mutex> mtx{std::make_shared<std::mutex>()};
    std::shared_ptr<std::condition_variable> cv{std::make_shared<std::condition_variable>()};
    Producer prod(buffer, mtx, cv);
    Consumer cons(buffer, mtx, cv, port, argv[2]);
    cons.connection();
    std::thread prod_th(std::ref(prod));
    std::thread cons_th(std::ref(cons));

    prod_th.join();
    cons_th.join();
}