#ifndef DRAWING_HPP
#define DRAWING_HPP

#include <memory>
#include <raylib.h>
#include <string>
#include <array>
#include <vector>

enum class ObjectDraw
{
    TEXT,
    PIXEL,
    CIRCLE,
    RECTANGLE,
    TRIANGULE,
    POLY
};

class Drawer
{
public:
    std::vector<std::array<int, 2>> m_Coordinates;    

    Drawer() {};
    
    void InitDraw(); 
    void SetPosition(int PosX, int PosY);
};

class TextD : public Drawer
{
public:
    void WriteText(std::string&& text, int fontSize, Color textColor);

private:
    std::vector<std::string> m_Content;
    std::vector<int> m_FontSize;
    std::vector<Color> m_TextColor;
};

class LineD : public Drawer
{
public:
    void WriteLine(int endPosX, int endPosY, Color lineColor);

private:
    std::vector<std::array<int, 2>> m_EndCoord;
    std::vector<Color> m_LineColor;
};

class RectangleD : public Drawer
{
public:
    void WriteRectangle(int width, int height, Color rectColor);
    
private:
    std::vector<std::array<int, 2>> m_Params;
    std::vector<Color> m_RectColor;
};

class CircleD : public Drawer
{
public:
    void WriteCircle(float radius, Color circleColor);

private:
    std::vector<float> m_Radius;
    std::vector<Color> m_CircleColor;
};

class TriangleD : public Drawer
{
public:
    void WriteTriangle(const std::array<Vector2, 3>& vertices, Color trianColor);

private:
    std::vector<std::array<Vector2, 3>> m_Vectors;
    std::vector<Color> m_TrianColor;
};

#endif 
