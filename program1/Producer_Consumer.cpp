#include "Producer_Consumer.hpp"

Worker::Worker(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v) : buffer(buff), mtx(mutex), cv(cond_v) {}

void Worker::writeToBuffer(const std::string& data) {
    std::unique_lock ulk(*mtx);
    buffer->push(data);
    ulk.unlock();
    cv->notify_one();
}

std::string Worker::readFromBuffer() {
    std::unique_lock ulk(*mtx);
    cv->wait(ulk, [this]{return !buffer->empty();});
    std::string ret{buffer->front()};
    buffer->pop();
    return ret;
}

Producer::Producer(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v) : Worker(buff, mutex, cond_v) {}

bool Producer::checkInput(std::string& input) {
    if (input.length() < 5) return false; /////////////////////////////// 64
    for (char ch : input) {
        if (!isdigit(ch)) return false;
    }
    return true;
} 

 void Producer::inputProcessing(std::string& input) {
    std::sort(input.begin(), input.end(), [](const char ch1, const char ch2) {
        return ch1 - '0' > ch2 - '0';
    });
    for (int i{}; i < input.length(); ++i) {
            if ((input[i] - '0') % 2 == 1) {
            input[i] = 'K';
            input.insert(++i, 1, 'B');
        }
    }
}

void Producer::operator()() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (checkInput(line)) {
            inputProcessing(line);
            writeToBuffer(line); 
        }
        else continue; // or log about invalid input
    }
}

Consumer::Consumer(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v, int port, const char* iPaddres) : Worker(buff, mutex, cond_v) {
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(iPaddres);
}

Consumer::~Consumer() {
    close(sock_fd);
}

void Consumer::connection() {
    while (true) {
        if ((sock_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            // std::cerr << "Error creating socket! Trying again!" << std::endl; //Log
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }
        if (connect(sock_fd, (sockaddr*)(&addr), sizeof(addr)) != 0) {
            // std::cerr << "Connection error! Trying again." << std::endl; //Log
            close(sock_fd);
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }
        // std::cout << "Connection successful" << std::endl; //log
        break;
    }
}

void Consumer::operator()() {
    while (true) {
        std::string data{readFromBuffer()};
        std::cout << data << std::endl;
        long long sum{};
        for (int i{}; i < data.length(); ) {
            if (isdigit(data[i])) {
                sum += data[i++] - '0';
            }
            else {
                i += 2; //skip "KB"
            }
        }
        std::string msg{std::to_string(sum)};
        msg.append("\n");
        while (send(sock_fd, msg.c_str(), msg.length(), 0) == -1) {
            // std::cout << "Sending error! Trying again to connect to server." << std::endl; //Log
            close(sock_fd);
            std::this_thread::sleep_for(std::chrono::seconds(1));
            connection();
            continue;
        };
    }
}