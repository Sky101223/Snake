#ifndef FOOD_H
#define FOOD_H

#include "SnakeBody.h"
#include "common.h"

class Food : public Point {
public:
    Food(COLORREF color, unsigned int radius);
    void generate(const std::deque<SnakeBody>& snake);
    void draw() const override;

private:
    bool isOnSnake(const std::deque<SnakeBody>& snake) const;
};

#endif  // FOOD_H
