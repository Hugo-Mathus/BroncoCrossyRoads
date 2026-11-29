#include "raylib.h"
#include "player.h"
#include "car.h"
#include "train.h"
#include "collisions.h"

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Collision Test");
    SetTargetFPS(60);

    // Create player
    Player player;
    createPlayer(&player);

    // Create cars
    const int carCount = 3;
    Car cars[3];

    createCar(&cars[0], 0, 400, 180, 90, 200.0f, 1);
    createCar(&cars[1], 500, 400, 180, 90, 150.0f, -1);
    createCar(&cars[2], 200, 400, 180, 90, 250.0f, 1);

    // Create train
    Train train;

    createTrain(&train, 0, 300, 400, 100, 350.0f, 1);

    Texture trainImage = {0};

    // Game loop
    while (!WindowShouldClose())
    {
        // UPDATE

        movePlayer(&player, false, false, false, false);

        // Update cars
        for (int i = 0; i < carCount; i++)
        {
            updateCar(&cars[i], screenWidth);
        }

        // Update train
        updateTrain(&train, screenWidth);

        // Car collisions
        if (playerHitsAnyCar(&player, cars, carCount))
        {
            killPlayer(&player);
        }

        // Train collision
        if (playerHitsTrain(&player, &train))
        {
            killPlayer(&player);
        }

        // DRAW

        BeginDrawing();

        ClearBackground(RAYWHITE);

        // Draw cars
        for (int i = 0; i < carCount; i++)
        {
            DrawRectangleRec(cars[i].rectangle, BLUE);
        }

        // Draw train
        drawTrain(&train, trainImage);

        // Draw player
        DrawRectangle(getX(&player), getY(&player),
                      100, 100, GREEN);

        // Game over
        if (!isPlayerAlive(&player))
        {
            DrawText("GAME OVER!", 350, 100, 40, RED);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}