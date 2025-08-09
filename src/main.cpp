#include "Food.h"
#include "Snake.h"
#include "SnakeBody.h"
#include "common.h"

#include <conio.h>
#include <fstream>
#include <windows.h>
#include <wingdi.h>

static void draw() {
    setbkcolor(RGB(16, 15, 16));
    cleardevice();
}

static void saveGameState(const Snake& snake, const Food& food) {
    Gamestate state;

    for (const SnakeBody& body : snake.getBody()) {
        state.snakeBody.emplace_back(body.getX(), body.getY());
    }

    state.direction = snake.getDirection();
    state.foodPos = { food.getX(), food.getY() };

    std::ofstream file("snake.dat", std::ios::binary);
    if (file.is_open()) {
        size_t bodySize = state.snakeBody.size();
        file.write(reinterpret_cast<const char*>(&bodySize), sizeof(bodySize));

        for (const auto& pos : state.snakeBody) {
            file.write(reinterpret_cast<const char*>(&pos.first), sizeof(pos.first));
            file.write(reinterpret_cast<const char*>(&pos.second), sizeof(pos.second));
        }

        file.write(reinterpret_cast<const char*>(&state.direction), sizeof(state.direction));
        file.write(reinterpret_cast<const char*>(&state.foodPos.first), sizeof(state.foodPos.first));
        file.write(reinterpret_cast<const char*>(&state.foodPos.second), sizeof(state.foodPos.second));

        file.close();
    }
}

static bool loadGameState(Snake& snake, Food& food) {
    std::ifstream file("snake.dat", std::ios::binary);
    if (!file.is_open())
        return false;

    Gamestate state;
    size_t bodySize;
    file.read(reinterpret_cast<char*>(&bodySize), sizeof(bodySize));

    state.snakeBody.reserve(bodySize);
    for (size_t i = 0; i < bodySize; ++i) {
        int x, y;
        file.read(reinterpret_cast<char*>(&x), sizeof(x));
        file.read(reinterpret_cast<char*>(&y), sizeof(y));
        state.snakeBody.emplace_back(x, y);
    }

    file.read(reinterpret_cast<char*>(&state.direction), sizeof(state.direction));
    file.read(reinterpret_cast<char*>(&state.foodPos.first), sizeof(state.foodPos.first));
    file.read(reinterpret_cast<char*>(&state.foodPos.second), sizeof(state.foodPos.second));

    file.close();

    snake.setBody(state.snakeBody);
    snake.setDirection(state.direction);
    food.m_X = state.foodPos.first;
    food.m_Y = state.foodPos.second;

    return true;
}

int main(void) {
    initgraph(SCREEN_WIDTH, SCREEN_HEIGHT);
    BeginBatchDraw();

    Snake snake;
    Food food(RGB(236, 191, 100), FOOD_RADIUS);
    bool gameRunning = true;

    bool loaded = loadGameState(snake, food);
    if (!loaded) {
        food.generate(snake.getBody());
    }

    while (gameRunning) {
        ExMessage msg;
        while (peekmessage(&msg)) {
            if (msg.message == WM_KEYDOWN) {
                switch (msg.vkcode) {
                case 'W':
                case VK_UP:
                    snake.changeDirection(UP);
                    break;
                case 'S':
                case VK_DOWN:
                    snake.changeDirection(DOWN);
                    break;
                case 'A':
                case VK_LEFT:
                    snake.changeDirection(LEFT);
                    break;
                case 'D':
                case VK_RIGHT:
                    snake.changeDirection(RIGHT);
                    break;
                case VK_ESCAPE:
                    saveGameState(snake, food);
                    gameRunning = false;
                    break;
                }
            }
        }

        snake.move();

        if (snake.isEating(food)) {
            snake.grow();
            food.generate(snake.getBody());
        }

        if (snake.isGameOver()) {
            remove("snake.dat");
            gameRunning = false;
        }

        draw();
        food.draw();
        snake.draw();

        if (snake.isGameOver()) {
            settextcolor(RED);
            settextstyle(48, 0, _T("Arial"));
            outtextxy(SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 24, _T("Game Over!"));
            FlushBatchDraw();
            Sleep(2000);
            gameRunning = false;
        }

        FlushBatchDraw();
        Sleep(GAME_SPEED);
    }

    EndBatchDraw();
    closegraph();
    return 0;
}
