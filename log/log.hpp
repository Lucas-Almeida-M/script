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

        template<typename... Args>
        void log_print(log_level level, const std::string& fmt, Args... args)
        {
            if ((this->logger_instance != nullptr) && (level >= this->level))
            {
                char buffer[1024];
                snprintf(buffer, sizeof(buffer), fmt.c_str(), args...);
                logger_instance->print("[" + name + "] " + std::string(buffer) + "\n");
            }
        }

        template<typename... Args>
        void log_print_noendl(log_level level, const std::string& fmt, Args... args)
        {
            if ((this->logger_instance != nullptr) && (level >= this->level))
            {
                char buffer[1024];
                snprintf(buffer, sizeof(buffer), fmt.c_str(), args...);
                logger_instance->print("[" + name + "] " + std::string(buffer));
            }
        }

};


#endif  /* LOG_HPP */