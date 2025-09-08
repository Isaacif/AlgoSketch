#include "../include/algosketch/algorithms.hpp"

namespace alg
{   
    std::mutex g_SortMutexc;
    int g_currentIteration = 0;
    SortState g_currentState = SortState::IDLE;
    
    std::stack<std::pair<int, int>> g_quickSortStack;
    
    void initSort()
    {
        g_currentIteration = 0;
        g_currentState = SortState::SORTING;
    }

    void selectionSort(std::vector<int>& unordered_elements)
    {
        LOG_INFO("selectionSort method: call");

        int toOrder = unordered_elements.size();
        int minIdx;
        if(g_currentIteration < toOrder - 1)
        {   
            minIdx = g_currentIteration;
            for(int index = minIdx + 1; index < toOrder; index++)
            {
                if(unordered_elements[index] < unordered_elements[minIdx])
                    minIdx = index;
            }
        
            std::swap(unordered_elements[g_currentIteration], 
                      unordered_elements[minIdx]);
        }
        else 
        {
            g_currentState = SortState::DONE;
        }
        g_currentIteration++;
    }
    
    void quickSort(std::vector<int>& unordered_elements)
    {
        LOG_INFO("quickSort method: call");

        if(unordered_elements.size() < 2)
            return;

        if(g_quickSortStack.empty())
            g_quickSortStack.push({0, static_cast<int>(unordered_elements.size()) - 1});

        else 
        {
            auto [low, high] = g_quickSortStack.top();
            g_quickSortStack.pop();

            if(low < high)
            {
                int pivot = unordered_elements[high];
                int indexLow = low;
                for(int index = low; index < high; index++)
                {
                    if(unordered_elements[index] <= pivot)
                    {
                        std::swap(unordered_elements[indexLow], unordered_elements[index]);
                        indexLow++;
                    }
                }
                std::swap(unordered_elements[indexLow], unordered_elements[high]);

                g_quickSortStack.push({low, indexLow - 1});
                g_quickSortStack.push({indexLow + 1, high});
            }
        }

        if(g_quickSortStack.empty())
            g_currentState = SortState::DONE;
    
        g_currentIteration++;
    }
}
