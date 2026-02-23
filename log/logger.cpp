#include "logger.hpp"

Logger::Logger() : exit_flag(false)
{
    worker_thread = boost::thread(&Logger::run, this);
}

Logger::~Logger()
{
    exit_flag = true;
    worker_thread.join();
}

void Logger::print(const std::string& message)
{
    if (log_queue.size() >= QUEUE_MAX_ELEMENTS)
    {
        std::cerr << "Log queue is full. Dropping log message: " << message << std::endl;
        return;
    }
    boost::lock_guard<boost::mutex> lock(mtx);
    log_queue.push(message);
}

void Logger::run()
{
    while (!exit_flag)
    {
        std::string message;
        {
            boost::lock_guard<boost::mutex> lock(mtx);
            if (!log_queue.empty())
            {
                message = log_queue.front();
                log_queue.pop();
            }
        }
        if (!message.empty())
            std::cout << message << std::flush; 

        boost::this_thread::sleep_for(boost::chrono::milliseconds(50)); 
    }
}


