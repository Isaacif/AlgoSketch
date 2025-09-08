#include <iostream>

#include <thread>
#include <chrono>
#include "../include/algosketch/sortingsc.hpp"
#include "../include/algosketch/algorithms.hpp"
#include <mutex>
#include "../include/utils/logger.hpp"
#include <random>

std::random_device rd;  
std::mt19937 gen(rd());  
std::uniform_int_distribution<> g_dist(100, 200);
std::vector<int> g_ToSort(100);

constexpr int m_ScreenWidth = 1024;
constexpr int m_ScreenHeight = 720;

std::string m_ScreenTitle = "AlgoSketch";
//std::vector<int> g_ToSort = {100, 70, 60, 80, 90, 85, 95, 75, 150, 220, 100, 90, 250, 201, 180, 190, 74};

void screenThread()
{
    SortingScreen g_window = SortingScreen(m_ScreenWidth, m_ScreenHeight, m_ScreenTitle);
    while(!WindowShouldClose())
    { 
        if(alg::g_SortMutexc.try_lock())
        {
            // LOG_INFO("SCREEN THREAD: CALLED TO WORK");
            g_window.ScreenManagerUpdate(10, g_ToSort);
            alg::g_SortMutexc.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

void sortingThread()
{
    LOG_INFO("SORTING THREAD: CREATED");
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Give window time to initialize
    auto startTime = std::chrono::high_resolution_clock::now();
    while(alg::g_currentState != alg::SortState::DONE)
    {
        if(alg::g_SortMutexc.try_lock())
        {
            LOG_INFO("SORTING THREAD: WORKING");
            alg::quickSort(g_ToSort);
            alg::g_SortMutexc.unlock();
        }
        LOG_INFO("SORTING THREAD: ENDED");
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = endTime - startTime;
    LOG_INFO(std::format("Elapsed time: {}", duration));
}

void fillValues(std::vector<int>& targetVector)
{
    for(auto& values : targetVector)
        values = g_dist(gen);
}

int main()
{ 
    Logger::Instance().SetLevel(LogLevel::TRACE);
    LOG_INFO("MAIN: Starting application");
    fillValues(g_ToSort);

    alg::initSort();
    LOG_INFO("MAIN: Sort initialized");
    
    std::thread sortsc(screenThread);
    std::thread sortalg(sortingThread);
    LOG_INFO("MAIN: Threads created");

    sortsc.join();
    sortalg.join();
    std::cout << "Itr: " << alg::g_currentIteration << std::endl;
    LOG_INFO("MAIN: Application ended");
}
