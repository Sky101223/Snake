#ifndef SNAKE_BODY_H
#define SNAKE_BODY_H

#include "common.h"

class SnakeBody : public Point {
public:
    SnakeBody(int x, int y, COLORREF color, unsigned int radius);
    void draw() const override;
};

#endif  // SNAKE_BODY_H
