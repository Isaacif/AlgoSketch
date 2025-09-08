#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "drawing.hpp"
#include <string>

enum class AppScreen
{
    LOGO,
    TITLE,
    STATE,
    END
};

class Window
{
public:
    static Drawer s_DrawManager;

    Window(const int& screenWidth, const int& screenHeight, std::string screenTitle);
    virtual void ScreenManagerUpdate();
    int GetScreenWidth() const;
    int GetScreenHeight() const;

private:
    int m_ScreenWidth, m_ScreenHeight;
    std::string m_ScreenTitle;
    AppScreen m_CurrentScreen;
};

#endif
