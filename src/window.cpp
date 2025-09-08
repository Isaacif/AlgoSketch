#include "../include/algosketch/window.hpp"

Drawer Window::s_DrawManager = Drawer();

Window::Window(const int& screenWidth, const int& screenHeight, std::string screenTitle) 
        : m_ScreenWidth(screenWidth), m_ScreenHeight(screenHeight), m_ScreenTitle(screenTitle) 
{
    InitWindow(m_ScreenWidth, m_ScreenHeight, m_ScreenTitle.c_str());
    m_CurrentScreen = AppScreen::STATE;

    //    SetTargetFPS(60);
};

void Window::ScreenManagerUpdate() 
{
    while(!WindowShouldClose())
    {
    }

};

int Window::GetScreenWidth() const
{
    return m_ScreenWidth;
}

int Window::GetScreenHeight() const
{
    return m_ScreenHeight;
}


