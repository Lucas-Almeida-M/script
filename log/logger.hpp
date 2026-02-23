#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>
#include <queue>
#include <atomic>
#include <boost/thread.hpp>
#include <boost/thread/mutex.hpp>

#define QUEUE_MAX_ELEMENTS 1000

class Logger
{
    public:
        Logger();
        ~Logger();

        // Delete copy constructor and assignment operator for thread safety
        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;

        void print(const std::string& message);
    private: 
        void run(void);
        
        std::queue<std::string> log_queue;
        boost::mutex mtx;
        boost::thread worker_thread;
        bool exit_flag;

    

};

#endif  /* LOGGER_HPP */