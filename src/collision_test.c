#include "raylib.h"
#include "player.h"
#include "tree.h"
#include "car.h"
#include "collisions.h"
#include "train.h"

int main(void){
    const int screenWidth = 800;
    const int screeHeight = 450;

    InitWindow(screenWidth, screeHeight, "Collision Test");

    //this is player
    Player player;
    createPlayer(&player);

    //tree
    const int treeCount = 5;
    Tree trees[5];

    createTree(&trees[0], 128, 300, 32, 32);
    createTree(&trees[1], 256, 300, 32, 32);
    createTree(&trees[2], 384, 300, 32, 32);
    createTree(&trees[3], 512, 300, 32, 32);
    createTree(&trees[4], 640, 300, 32, 32);

    //car
    const int carCount = 3;
    Car cars[3];

    createCar(&cars[0], 0, 100, 80, 40, 200.0f, 1);
    createCar(&cars[1], 400, 150, 80, 40, 150.0f, -1);
    createCar(&cars[2], 200, 200, 80, 40, 250.0f, 1);

    SetTargetFPS(60);

    //train
    Train train;

    createTrain(&train, 0, 32, 320, 64, 350.0f, 1);
    Texture trainImage = {0};


    while (!WindowShouldClose())
    {
        // Update
        int oldX = getX(&player);
        int oldY = getY(&player);
        movePlayer(&player);
        for (int i = 0; i < carCount; i++)
        {
            updateCar(&cars[i], screenWidth);
        }

        // Collision checks
        if (playerHitsAnyCar(&player, cars, carCount))
        {
            killPlayer(&player);
        }

        updateTrain(&train, screenWidth);

        if (playerHitsTrain(&player, &train)){
            killPlayer(&player);
        
        }
        // Draw
        BeginDrawing();

        ClearBackground(RAYWHITE);
        drawTrain(&train, trainImage);
        for (int i = 0; i < treeCount; i++)
        {
            drawTree(&trees[i]);
        }
        for (int i = 0; i < carCount; i++)
        {
            drawCar(&cars[i]);
        }
        drawPlayer(&player);

        if (playerHitsAnyTree(&player, trees, treeCount)){
            player.x = oldX;
            player.y = oldY;
        }

        if (!isPlayerAlive(&player))
        {
            DrawText("GAME OVER!", 300, 100, 30, RED);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
