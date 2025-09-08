#include "../include/algosketch/drawing.hpp"

void Drawer::InitDraw()
{
    BeginDrawing();
}

void Drawer::SetPosition(int PosX, int PosY)
{
    this->m_Coordinates.push_back({PosX, PosY});
}

void TextD::WriteText(std::string&& text, int fontSize, Color textColor)
{
    m_Content.emplace_back(std::move(text));
    m_FontSize.push_back(fontSize); 
    m_TextColor.push_back(textColor);
    DrawText(m_Content.back().c_str(), m_Coordinates.back()[0], m_Coordinates.back()[1], m_FontSize.back(), m_TextColor.back());
}

void LineD::WriteLine(int endPosX, int endPosY, Color lineColor)
{
    m_EndCoord.push_back({endPosX, endPosY});
    m_LineColor.push_back(lineColor);

    DrawLine(m_Coordinates.back()[0], m_Coordinates.back()[1], m_EndCoord.back()[0], m_EndCoord.back()[1], lineColor); 
}

void RectangleD::WriteRectangle(int width, int height, Color rectColor)
{
    m_Params.push_back({width, height});
    m_RectColor.push_back(rectColor);

    DrawRectangle(this->m_Coordinates.back()[0], this->m_Coordinates.back()[1], m_Params.back()[0], m_Params.back()[1], rectColor); 
}

void CircleD::WriteCircle(float radius, Color circleColor)
{
    m_Radius.push_back(radius);
    m_CircleColor.push_back(circleColor);

    DrawCircle(m_Coordinates.back()[0], m_Coordinates.back()[1], m_Radius.back(), circleColor); 
}

void TriangleD::WriteTriangle(const std::array<Vector2, 3>& vertices, Color trianColor)
{
    m_Vectors.push_back(vertices);
    m_TrianColor.push_back(trianColor);

    DrawTriangle(m_Vectors.back()[0], m_Vectors.back()[1], m_Vectors.back()[2], trianColor); 
}
