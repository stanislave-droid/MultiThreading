// MultiThreadingHelloWorld.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    std::cout << "Hello World!\n";
    std::cout << "Practuchna #1, printing hello world from the second thread" << std::endl;
    std::cout << "Made by Drochak Stanislve" << std::endl;

    

    std::thread secondThread([]() {
        std::cout << "I am thread! Hello!" << std::endl;
        std::cout << "Id: " << std::this_thread::get_id() << std::endl;
        auto currentTime = std::chrono::system_clock::now();
        std::cout << "Current time: " << currentTime << std::endl;
        using namespace std::chrono_literals;
        std::this_thread::sleep_for(20s);
        currentTime = std::chrono::system_clock::now();
        std::cout << "Current time: " << currentTime << std::endl;
        });
    secondThread.join();
    
    system("pause");
    return 0;
}
