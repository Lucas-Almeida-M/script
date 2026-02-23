#include "log.hpp"
#include <cstdarg>

Log::Log(Logger *logger_instance, const std::string& name, log_level level)
{
    this->logger_instance = logger_instance;
    this->name = name;
    this->level = level;
}

Log::~Log()
{
    
}

void Log::set_level(log_level new_level)
{
    this->level = new_level;
}

