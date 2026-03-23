#include <raylib.h>
#include<iostream>
#include <vector>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()

using namespace std;

// Function to generate random value
int get_random_position(int screenSize, int cellSize) {
    return (std::rand() % (screenSize / cellSize)) * cellSize;
}

class Food {
    public:
    int size = 10;
    int x = 400;
    int y = 400;

    void Draw() {
        DrawCircle(x, y, 10, RED);
    }

    void pickPos() {
        x = get_random_position(800, 20);
        y = get_random_position(800, 20);
    }
};

class Snake {
    public:

    float speed = 120;
    vector<pair<int, int>> pos;
    pair<int, int> direction = {20, 0};

    Snake() {
        pair<int, int> basePos = {600,700};
        pos.push_back(basePos);

        basePos = {580, 700};
        pos.push_back(basePos);

        basePos = {560, 700};
        pos.push_back(basePos);

    }
    void Draw() {
        int n = pos.size();
        for(int i = 0; i < n; i++) {
            DrawCircle(pos[i].first, pos[i].second, 10, WHITE);
        }
    }

    bool CheckColision() {
        int posX = pos[0].first;
        int posY = pos[0].second;
        int n = pos.size();

        if( posX >= 800 || posX <= 0) return true;
        if(posY >= 800 || posY <= 0) return true;

        for(int i = 1; i < n; i++) {
            if(posX == pos[i].first && posY == pos[i].second) return true;
        }

        return false;
    }

    bool SpawnCollision(Food &f) {
        for(int i = 0; i < (int)pos.size(); i++) {
            if(f.x == pos[i].first && f.y == pos[i].second) return true;
        }

        return false;
    }

    bool Ate(Food &f) {
        int posX = pos[0].first;
        int posY = pos[0].second;
        if(posX == f.x && posY == f.y) {

            while(SpawnCollision(f)) {
                f.pickPos();
            }
            return true;
        }
        return false;
    }

    void Update() {
        int n = pos.size()-1;
        pair<int, int> snakeTail = {pos[n].first, pos[n].second};

        pos.push_back(snakeTail);
    }

    void Move() {

        for(int i = pos.size()-1; i > 0; i--) {
            pos[i].first = pos[i-1].first;
            pos[i].second = pos[i-1].second;
        }

        pos[0].first += direction.first;
        pos[0].second += direction.second;
    }

};

int main() 
{
    const Color darkGreen = {20, 160, 133, 255};
    
    int screenWidth = 800;
    int screenHeight = 800;
    
    Snake snake;
    Food food;

    InitWindow(screenWidth, screenHeight, "Snake-Game!");
    SetTargetFPS(6);
    std::srand(std::time(0));
    
    while (!WindowShouldClose())
    {
        if(snake.CheckColision()) {
            BeginDrawing();
            DrawText("Game Over", 200, 400, 80, RED);
            EndDrawing();
            continue;
        }
        if(snake.Ate(food)) snake.Update();

        if(IsKeyDown(KEY_DOWN) && snake.direction.second != -20) {
            snake.direction.second = 20;
            snake.direction.first = 0;
        }
        else if(IsKeyDown(KEY_UP) && snake.direction.second != 20) {
            snake.direction.second = -20;
            snake.direction.first = 0;
        }
        else if(IsKeyDown(KEY_RIGHT) && snake.direction.first != -20) {
            snake.direction.first = 20;
            snake.direction.second = 0;
        }
        else if(IsKeyDown(KEY_LEFT) && snake.direction.first != 20) {
            snake.direction.first = -20;
            snake.direction.second = 0;
        }
        
        BeginDrawing();
            ClearBackground(darkGreen);
            snake.Draw();
            food.Draw();
            snake.Move();
        EndDrawing();
    }
    
    CloseWindow();
}