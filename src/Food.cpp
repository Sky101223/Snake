#include "Food.h"

#include <algorithm>
#include <random>

Food::Food(COLORREF color, unsigned int radius)
    : Point(0, 0, color, radius) {}

void Food::generate(const std::deque<SnakeBody>& snake) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, (SCREEN_WIDTH / GRID_SIZE) - 2);

    do {
        m_X = dist(gen) * GRID_SIZE + GRID_SIZE / 2;
        m_Y = dist(gen) * GRID_SIZE + GRID_SIZE / 2;
    } while (isOnSnake(snake));
}

void Food::draw() const {
    setfillcolor(m_Color);
    setlinecolor(m_Color);
    fillcircle(m_X, m_Y, m_Radius);
}

bool Food::isOnSnake(const std::deque<SnakeBody>& snake) const {
    return std::any_of(snake.begin(), snake.end(), [this](const SnakeBody& body) { return abs(m_X - body.getX()) < GRID_SIZE && abs(m_Y - body.getY()) < GRID_SIZE; });
}
