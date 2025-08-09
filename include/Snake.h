#ifndef SNAKE_H
#define SNAKE_H

#include "Food.h"
#include "SnakeBody.h"
#include "common.h"

class Snake {
public:
    Snake();
    void changeDirection(Direction newDir);
    void move();
    void grow();
    void setBody(const std::vector<std::pair<int, int>>& bodyParts);
    inline void setDirection(Direction dir) {
        m_Direction = dir;
    }
    inline bool isEating(const Food& food) const {
        return m_Body.front().isCollision(food);
    }
    inline bool isGameOver() const {
        return m_GameOver;
    }
    inline const std::deque<SnakeBody>& getBody() const {
        return m_Body;
    }
    inline const Direction getDirection() const {
        return m_Direction;
    }
    void draw() const;

private:
    void checkCollision();
    std::deque<SnakeBody> m_Body;
    Direction m_Direction;
    bool m_GameOver;
};

#endif  // SNAKE_H
