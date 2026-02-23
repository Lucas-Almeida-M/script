#include "log.hpp"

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

void Log::log_print(log_level level, const std::string& message)
{
   if ((this->logger_instance != nullptr) && (level >= this->level))
   {
        logger_instance->print("[" + name + "] " + message);
   }
}   
