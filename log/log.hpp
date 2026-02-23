#ifndef LOG_HPP
#define LOG_HPP

#include <string>
#include "logger.hpp"

typedef enum log_level
{
    TRACE,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL
} log_level;

class Log
{
    private:
        std::string name;
        log_level level;
        Logger *logger_instance;
    public:
        Log(Logger *logger_instance, const std::string& name, log_level level);
        ~Log();
        void set_level(log_level new_level);
        void log_print(log_level level, const std::string& message);

};


#endif  /* LOG_HPP */