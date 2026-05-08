// multiThreadPrinting.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <fstream>
#include <mutex>

void fileReader(std::vector<std::string>& data) {
    std::ifstream load("test.data");
    std::string temp;
    while (std::getline(load, temp)) {
        data.push_back(temp);
    }
    load.close();
}

void consoleWriter(int index, std::vector<std::string>& data, int maxNumberOfOperations, int threadsCount) {
    for (int i = index; i < data.size(); i += threadsCount) {
        std::cout << data[i] << std::endl;
    }
}

void testWrite() {
    std::ofstream save("test.data");
    for (int i = 0; i < 1000; i++) {
        save << "data" << i << std::endl;
    }
    save.close();
}

int main()
{
    std::cout << "Hello World!\n";
    std::cout << "Practuchna #1, reading from the file and after it write it to console by different threads" << std::endl;
    std::cout << "Made by Drochak Stanislave" << std::endl;

    int canBeUsedThreads; // Set maximum threads that can used in operations

    int availableThreads = std::thread::hardware_concurrency(); // Get the available threads in system

    std::vector<std::string> data;

    testWrite(); // Only for test to create the file named test.data

    std::thread fileReaderThread(fileReader, std::ref(data)); // Read data from file
    fileReaderThread.join();

    // Checking on is empty data from file or is file even exist
    if (data.empty()) {
        std::cerr << "Sorry, but your file is empty or not found" << std::endl;
        return 0;
    }

    // Set maximum working threads
    if (data.size() < availableThreads) {
        canBeUsedThreads = data.size();
    }
    else
    {
        canBeUsedThreads = availableThreads;
    }

    std::cout << "Start writing: " << std::endl;


    std::vector<std::thread*> consoleWriters;
    int operationsPerThread = data.size() / canBeUsedThreads;
    for (int i = 0; i < canBeUsedThreads; i++) {
        consoleWriters.push_back(new std::thread(consoleWriter, i, std::ref(data), operationsPerThread, canBeUsedThreads));
    }
    for (int i = 0; i < canBeUsedThreads; i++) {
        consoleWriters[i]->join(); // Waiting for all threads
    }

    std::cout << "End writing" << std::endl;
    system("pause");
    return 0;
}
