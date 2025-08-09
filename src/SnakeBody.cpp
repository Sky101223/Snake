#include "SnakeBody.h"

// 实现构造函数
SnakeBody::SnakeBody(int x, int y, COLORREF color, unsigned int radius)
    : Point(x, y, color, radius) {  // 调用父类 Point 的构造函数
}

// 实现 draw 方法
void SnakeBody::draw() const {
    setfillcolor(m_Color);
    setlinecolor(m_Color);
    fillcircle(m_X, m_Y, m_Radius);
}
