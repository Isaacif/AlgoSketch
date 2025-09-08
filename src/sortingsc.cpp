#include "../include/algosketch/sortingsc.hpp"

SortingScreen::SortingScreen(const int& screenWidth, const int& screenHeight, std::string screenTitle)
    : Window(screenWidth, screenHeight, std::move(screenTitle))
{
    RecDrawManager = RectangleD();
}



void SortingScreen::ScreenManagerUpdate(int recWidth, std::vector<int>& unsorted_elements)
{
    //LOG_INFO("ScreenUpdate call");

    BeginDrawing();
    ClearBackground(LIGHTGRAY);

    const int leftMargin = 10;
    const int bottomMargin = 10;
    int startx = leftMargin;
    const int baselineY = GetScreenHeight() - bottomMargin;

    for(auto& element : unsorted_elements)
    {
        const int topY = baselineY - element;
        RecDrawManager.SetPosition(startx, topY);
        RecDrawManager.WriteRectangle(recWidth, element, RED);
        startx += recWidth;
    }

    EndDrawing();
}

