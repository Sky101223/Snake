#ifndef COMMON_H
#define COMMON_H

#include <deque>
#include <easyx.h>
#include <utility>
#include <vector>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 640
#define GRID_SIZE 16
#define HEAD_RADIUS 8
#define BODY_RADIUS 8
#define FOOD_RADIUS 7
#define GAME_SPEED 150

enum Direction { UP, DOWN, LEFT, RIGHT };

struct Gamestate {
    std::vector<std::pair<int, int>> snakeBody;
    Direction direction;
    std::pair<int, int> foodPos;
};

class Point {
public:
    Point(int t_X, int t_Y, COLORREF t_Color, unsigned int t_Radius);
    void drawBody() const;
    bool isCollision(const Point& other) const;
    virtual void draw() const = 0;

    inline int getX() const {
        return m_X;
    }
    inline int getY() const {
        return m_Y;
    }
    inline COLORREF getColor() const {
        return m_Color;
    }
    inline unsigned int getRadius() const {
        return m_Radius;
    }

public:
    int m_X;
    int m_Y;
    COLORREF m_Color;
    unsigned int m_Radius;
};

#endif  // COMMON_H
