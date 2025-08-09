#include "Snake.h"

Snake::Snake()
    : m_Direction(RIGHT)
    , m_GameOver(false) {
    m_Body.push_back(SnakeBody((SCREEN_WIDTH / GRID_SIZE / 2) * GRID_SIZE + GRID_SIZE / 2, (SCREEN_HEIGHT / GRID_SIZE / 2) * GRID_SIZE + GRID_SIZE / 2, RGB(41, 246, 246), HEAD_RADIUS));
}

void Snake::changeDirection(Direction newDir) {
    if ((m_Direction == UP && newDir != DOWN) || (m_Direction == DOWN && newDir != UP) || (m_Direction == LEFT && newDir != RIGHT) || (m_Direction == RIGHT && newDir != LEFT)) {
        m_Direction = newDir;
    }
}

void Snake::move() {
    if (m_GameOver)
        return;

    SnakeBody tail = m_Body.back();

    for (size_t index = m_Body.size() - 1; index > 0; index--) {
        m_Body[index] = m_Body[index - 1];
        m_Body[index].m_Color = RGB(37, 231, 86);
        m_Body[index].m_Radius = BODY_RADIUS;
    }

    switch (m_Direction) {
    case UP:
        m_Body.front().m_Y -= GRID_SIZE;
        break;
    case DOWN:
        m_Body.front().m_Y += GRID_SIZE;
        break;
    case RIGHT:
        m_Body.front().m_X += GRID_SIZE;
        break;
    case LEFT:
        m_Body.front().m_X -= GRID_SIZE;
        break;
    }

    checkCollision();
}

void Snake::grow() {
    SnakeBody& tail = m_Body.back();
    m_Body.push_back(SnakeBody(tail.getX(), tail.getY(), RGB(37, 231, 86), BODY_RADIUS));
}

void Snake::setBody(const std::vector<std::pair<int, int>>& bodyParts) {
    m_Body.clear();
    for (size_t i = 0; i < bodyParts.size(); ++i) {
        auto [x, y] = bodyParts[i];
        if (i == 0) {
            m_Body.emplace_back(x, y, RGB(41, 246, 246), HEAD_RADIUS);
        }
        else {
            m_Body.emplace_back(x, y, RGB(37, 231, 86), BODY_RADIUS);
        }
    }
}

void Snake::draw() const {
    for (const SnakeBody& body : m_Body)
        body.draw();
}

void Snake::checkCollision() {
    int headX = m_Body.front().getX();
    int headY = m_Body.front().getY();
    int radius = m_Body.front().getRadius();

    if (headX /* - radius*/ < 0 || headX /* + radius*/ >= SCREEN_WIDTH || headY /* - radius*/ < 0 || headY /* + radius*/ >= SCREEN_HEIGHT) {
        m_GameOver = true;
        return;
    }

    for (size_t index = 1; index < m_Body.size(); index++) {
        if (m_Body.front().isCollision(m_Body[index])) {
            m_GameOver = true;
            return;
        }
    }
}
