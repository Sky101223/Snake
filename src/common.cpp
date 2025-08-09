#include "common.h"

Point::Point(int t_X, int t_Y, COLORREF t_Color, unsigned int t_Radius)
    : m_X(t_X)
    , m_Y(t_Y)
    , m_Color(t_Color)
    , m_Radius(t_Radius) {}

void Point::drawBody() const {
    setfillcolor(m_Color);
    setlinecolor(m_Color);
    fillcircle(m_X, m_Y, m_Radius);
}

bool Point::isCollision(const Point& other) const {
    int dx = m_X - other.m_X;
    int dy = m_Y - other.m_Y;
    int distance = dx * dx + dy * dy;
    int minDistance = (m_Radius + other.m_Radius) * (m_Radius + other.m_Radius);
    return distance < minDistance;
}
