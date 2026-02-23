#include <iostream>
#include "../log/log.hpp"
#include "../log/logger.hpp"
#include <boost/thread.hpp>

class Test
{
    public:
        boost::thread thread;

        Test(Logger *logger_instance) : log(logger_instance, "Test", INFO)
        {
            this->thread = boost::thread(&Test::run, this);
        }
        void run()
        {
            int cont = 0;
            for (;;)
            {
                this->log.log_print(INFO, "Test message " + std::to_string(cont++));
                boost::this_thread::sleep_for(boost::chrono::milliseconds(100));
            }
        }
    private:
        Log log;
};

int main(void)
{
    Logger logger_instance;

    Test test(&logger_instance);

    test.thread.join();

    return 0; 
}