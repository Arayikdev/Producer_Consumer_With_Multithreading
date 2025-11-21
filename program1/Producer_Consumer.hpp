#include <iostream>
#include <thread>
#include <queue>
#include <memory>
#include <condition_variable>
#include <string>
#include <algorithm>
#include <mutex>
#include <csignal>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h> 

class Worker {
    protected:
        using buffer_t = std::shared_ptr<std::queue<std::string>>;
        using mutex_t = std::shared_ptr<std::mutex>;
        using cond_var_t = std::shared_ptr<std::condition_variable>;
    private:
        buffer_t buffer;
        mutex_t mtx;
        cond_var_t cv;
    public:
        Worker(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v);
        void writeToBuffer(const std::string& data);
        std::string readFromBuffer();
};

class Producer : public Worker {
    private:
        using Worker::buffer_t;
        using Worker::mutex_t;
        using Worker::cond_var_t;

        bool checkInput(std::string& input);
        void inputProcessing(std::string& input);
    public:
        Producer(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v);
        void operator()();
};

class Consumer : public Worker {
    private:
        using Worker::buffer_t;
        using Worker::mutex_t;
        using Worker::cond_var_t;

        int sock_fd;
        sockaddr_in addr;
    public:
        Consumer(buffer_t& buff, mutex_t& mutex, cond_var_t& cond_v, int port, const char* iPaddres);
        ~Consumer();
        void connection();
        void operator()();
};