#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include <vector>
#include <utility>
#include <thread>
#include <chrono>
#include <mutex>
#include <stack>
#include <algorithm>
#include "../utils/logger.hpp"

namespace alg
{ 
    enum class SortState
    {
        IDLE,
        SORTING,
        DONE
    };
    
    extern int g_currentIteration;
    extern std::mutex g_SortMutexc;
    extern SortState g_currentState;
    
    void initSort();
    void selectionSort(std::vector<int>& unsorted_elements);
    void quickSort(std::vector<int>& unsorted_elements);
}

#endif 

