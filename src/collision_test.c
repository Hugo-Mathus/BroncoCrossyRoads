#include "raylib.h"
#include "player.h"
#include "tree.h"
#include "car.h"
#include "collisions.h"

int main(void){
    const int screenWidth = 800;
    const int screeHeight = 450;

    InitWindow(screenWidth, screeHeight, "Collision Test");

    //this is player
    Player player;
    createPlayer(&player);

    //tree
    Tree tree;
    createTree(&tree,300,300,32,32);

    //car
    Car car;
    createCar(&car, 0, 200, 80, 40, 200.0f, 1);

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Update
        int oldX = getX(&player);
        int oldY = getY(&player);
        movePlayer(&player);
        updateCar(&car, screenWidth);

        // Collision checks
        int hitTree = playerHitsTree(&player, &tree);
        if (playerHitsCar(&player,&car)){
            killPlayer(&player);
        }

        // Draw
        BeginDrawing();

        ClearBackground(RAYWHITE);

        drawTree(&tree);
        drawCar(&car);
        drawPlayer(&player);

        if (playerHitsTree(&player, &tree))
        {
            // Collision happened, so move player back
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
