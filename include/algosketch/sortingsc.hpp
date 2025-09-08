#ifndef SORTING_SC
#define SORTING_SC

#include "window.hpp"
#include "algorithms.hpp"
#include "../utils/logger.hpp"

class SortingScreen : public Window
{
public:
    RectangleD RecDrawManager;

    SortingScreen(const int& screenWidth, const int& screenHeight, std::string screenTitle);
    void InitSortingScreen() {};
    void ScreenManagerUpdate(int recWidth, std::vector<int>& unsorted_elements);
};

#endif

