/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"
#include "player.h"
#include "car.h"
#include "train.h"
#include "collisions.h"
#include <math.h> 
#include <stdbool.h>
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include "pages.h"
#include "animation.h"


#define ROWS 6
#define COLS 10
#define MAX_CARS 10
#define MAX_TRAINS 10

	// 0 - grass
//{0,0,0,0,0,0,0,0,0,0},
	// 1 - road
//{1,1,1,1,1,1,1,1,1,1},
	// 2 - water
//{2,2,2,2,2,2,2,2,2,2},

	//0.1 - tree
	//0.2 - coin
	//0.3 - lilypad
	//0.4 - train

	double fullMap[15][10] = {
		{0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1},
		{1,1,1,1,1,1,1,1,1,1},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{1,1,1,1,1,1,1,1,1,1},
		{2,2,2,2,2,2.3,2,2,2,2},
		{2,2.3,2,2,2,2.3,2.3,2,2,2},
		{1,1,1,1,1,1,1,1,1,1},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{2,2,2,2.3,2,2,2,2.3,2,2},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{2,2,2,2.3,2,2,2,2.3,2,2},
		{0,0,0.2,0,0,0,0,0.2,0,0},
		{1,1,1,1,1,1,1,1,1,1},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{0,0.1,0.1,0.1,0,0.1,0.1,0.1,0.1,0.1}
	};

	double map[6][10] = {
		{2.3,2,2,2,2,2,2,2,2,2},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{2,2,2,2,2.3,2,2,2,2,2},
		{2,2,2,2,2.3,2,2,2,2,2},
		{1,1,1,1,1,1.2,1.2,1.2,1.2,1.2},
		{0.1,0.1,0.1,0.1,0,0.1,0.1,0.1,0.1,0.1}
	};

int score = 0;


double getID(int x, int y) {
	return map[y][x];
}

static int getSubType(double tile) {
    return (int)(llround(tile * 10.0) % 10);
}

bool isCarLane(int row)
{
    for (int i = 0; i < COLS; i++) {
        if ((int)map[row][i] != 1) {
            return false;
        }
    }

    return true;
}

bool isTrainLane(int row)
{
    for (int i = 0; i < COLS; i++) {
        if ((int)map[row][i] != 0 ||
            getSubType(map[row][i]) != 4) {
            return false;
        }
    }

    return true;
}

bool isTree(int x, int y) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        return true;
    }
    return getSubType(map[y][x]) == 1;
}

void checkCoins(Player *p) {
    int x = getX(p) / 100;
    int y = getY(p) / 100;

    if (fmod(map[y][x] * 10, 10) == 2) {
        map[y][x] -= 0.2;
		score++;
    }
}

static int nextFullRow = 14;

void resetMap(void) {
    static const double initialMap[ROWS][COLS] = {
		{2.3,2,2,2,2,2,2,2,2,2},
		{0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4,0.4},
		{2,2,2,2,2.3,2,2,2,2,2},
		{2,2,2,2,2.3,2,2,2,2,2},
		{1,1,1,1,1,1.2,1.2,1.2,1.2,1.2},
		{0.1,0.1,0.1,0.1,0,0.1,0.1,0.1,0.1,0.1}
	};

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            map[r][c] = initialMap[r][c];
        }
    }

    nextFullRow = 14;
}


void moveMap(void) {
    // static int nextFullRow = 14;

    /* Shift rows down from bottom to top (row 5 is overwritten and discarded) */
    for (int r = ROWS - 1; r > 0; r--) {
        for (int c = 0; c < COLS; c++) {
            map[r][c] = map[r - 1][c];
        }
    }

    /* Copy the current row from fullMap into the top row of map */
    for (int c = 0; c < COLS; c++) {
        map[0][c] = fullMap[nextFullRow][c];
    }

    /* Move up to the next row for the following call */
    if (nextFullRow > 0) {
        nextFullRow--;
    }
}

bool checkForWater(Player *p) {
    int x = getX(p) / 100;
    int y = getY(p) / 100;

    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        return false;
    }

    int baseType = (int)map[y][x];
    int subType = getSubType(map[y][x]);

    // Water is base type 2; lilypad is sub-type 3
    return (baseType == 2 && subType != 3);
}


typedef enum {
    START,
    PLAYING,
    GAME_OVER
} GameState;

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(1000, 600, "Hello Raylib");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	// Load a texture from the resources directory
	Animation treeAnimation;
	loadAnimation(&treeAnimation, "../assets/SpriteSheets/AT_SpriteSheet.png", 1280, 1280, 5, 4.0f);
	SetTextureFilter(treeAnimation.texture, TEXTURE_FILTER_POINT);

	Animation billyAnimation;
	loadAnimation(&billyAnimation,"../assets/SpriteSheets/Billy_SpriteSheet.png",1280,1280,8,8.0f);
	SetTextureFilter(billyAnimation.texture, TEXTURE_FILTER_POINT);

	Image coinImage = LoadImage("bc_coin.PNG");
	ImageResize(&coinImage, 100, 100);
	Texture coin = LoadTextureFromImage(coinImage);
	UnloadImage(coinImage);

	Image roadImage = LoadImage("bc_road.PNG");
	ImageResize(&roadImage, 100, 100);
	Texture road = LoadTextureFromImage(roadImage);
	UnloadImage(roadImage);

	Image grassImage = LoadImage("bc_grass.PNG");
	ImageResize(&grassImage, 100, 100);
	Texture grass = LoadTextureFromImage(grassImage);
	UnloadImage(grassImage);

	Image waterImage = LoadImage("bc_water.PNG");
	ImageResize(&waterImage, 100, 100);
	Texture water = LoadTextureFromImage(waterImage);
	UnloadImage(waterImage);

	Animation carAnimation;
	loadAnimation(&carAnimation,"../assets/SpriteSheets/Cow_SpriteSheet.png",2560,1680,7,8.0f);
	SetTextureFilter(carAnimation.texture, TEXTURE_FILTER_POINT);

	Animation sheepAnimation;
	loadAnimation(&sheepAnimation,"../assets/SpriteSheets/ShTrain1_SpriteSheet.png",1280,1280,5,8.0f);
	SetTextureFilter(sheepAnimation.texture, TEXTURE_FILTER_POINT);

	Image lilyPadImage = LoadImage("Lilypad.PNG");
	ImageResize(&lilyPadImage, 100, 100);
	Texture lily = LoadTextureFromImage(lilyPadImage);
	UnloadImage(lilyPadImage);

	Image startImage = LoadImage("../misc_assets/startScreen.png");
	ImageResize(&startImage, 1000, 600);
	Texture startTexture = LoadTextureFromImage(startImage);
	UnloadImage(startImage);

	Image endImage = LoadImage("../misc_assets/game over card.PNG");
	ImageResize(&endImage, 1000, 600);
	Texture endTexture = LoadTextureFromImage(endImage);
	UnloadImage(endImage);
	int height = 6;
	int width = 10;

	Player player;
	createPlayer(&player);

	int x = 0;
	int y = 0;

	Car cars[MAX_CARS];
	Train trains[MAX_TRAINS];

	int carCount = 0;
	int trainCount = 0;

	for (int row = 0; row < ROWS; row++) {
		if (isCarLane(row)) {
			spawnCar(cars, &carCount, MAX_CARS,
					row * 100, GetScreenWidth());
		}
		if (isTrainLane(row)) {
			spawnTrain(trains, &trainCount, MAX_TRAINS,
					row * 100, GetScreenWidth());
		}
	}


	GameState state = START;
	bool exitGame = false;
	// game loop
	while (!WindowShouldClose() && !exitGame)		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);

	switch(state){
		case START:
			drawStartPage(startTexture);
			if(isStartClicked()){
				state = PLAYING;
			}
			break;
		case PLAYING:{


			// ========== UPDATE LOGIC ==========

			x = getX(&player) / 100;
			y = getY(&player) / 100;

			if (isPlayerAlive(&player)) {

				bool pressedUp = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP);
				bool alreadyAtTargetRow = (y == 3);
				bool treeAhead = isTree(x, y - 1);

				// Player movement
				movePlayer(&player, treeAhead, isTree(x, y + 1), isTree(x - 1, y), isTree(x + 1, y));

				// Map scrolling
				if (pressedUp && alreadyAtTargetRow && !treeAhead) {

					moveMap();

					// Scroll existing cars
					for (int i = 0; i < carCount; i++) {
						scrollCar(&cars[i], 100);
					}

					// Scroll existing trains
					for (int i = 0; i < trainCount; i++) {
						scrollTrain(&trains[i], 100);
					}

					// Remove off-screen obstacles
					removeOffScreenCars(cars, &carCount, GetScreenHeight());
					removeOffScreenTrains(trains, &trainCount, GetScreenHeight());

					// Spawn new obstacles
					if (isCarLane(0)) {
						spawnCar(cars, &carCount, MAX_CARS,
								0, GetScreenWidth());
					}

					if (isTrainLane(0)) {
						spawnTrain(trains, &trainCount, MAX_TRAINS,
								0, GetScreenWidth());
					}
				}

				// Horizontal obstacle movement
				for (int i = 0; i < carCount; i++) {
					updateCar(&cars[i], 1000);
				}

				for (int i = 0; i < trainCount; i++) {
					updateTrain(&trains[i], 1000);
				}
				updateAnimation(&sheepAnimation);
				updateAnimation(&carAnimation);
				updateAnimation(&billyAnimation);
				updateAnimation(&treeAnimation);

				// Collision detection
				if (playerHitsAnyCar(&player, cars, carCount) || playerHitsAnyTrain(&player, trains, trainCount) ||checkForWater(&player)) {
					killPlayer(&player);
				}

				// Coin collection
				if (isPlayerAlive(&player)) {
					checkCoins(&player);
				}
			}

			// ========== DRAWING LOGIC ==========

			// Draw terrain
			for (int i = 0; i < width; i++) {
				for (int j = 0; j < height; j++) {

					if ((int)map[j][i] == 1) {
						DrawTexture(road, i * 100, j * 100, WHITE);
					}
					else if ((int)map[j][i] == 2) {
						DrawTexture(water, i * 100, j * 100, WHITE);
					}
					else {
						DrawTexture(grass, i * 100, j * 100, WHITE);
					}
				}
			}

			// Draw trees, coins and lily pads
			Rectangle treeSource = getAnimationSource(&treeAnimation);

			for (int i = 0; i < width; i++) {
				for (int j = 0; j < height; j++) {
					if (isTree(i, j)) {
						Rectangle destination = {i * 100, j * 100, 100,100};
						DrawTexturePro(treeAnimation.texture, treeSource, destination, (Vector2){0, 0}, 0.0f, WHITE);
					}
					else if (getSubType(map[j][i]) == 2) {
						DrawTexture(coin, i * 100, j * 100, WHITE);
					}
					else if (getSubType(map[j][i]) == 3) {
						DrawTexture(lily, i * 100, j * 100, WHITE);
					}
				}
			}

			// Draw all trains
			Rectangle sheepSource = getAnimationSource(&sheepAnimation);
			for (int i = 0; i < trainCount; i++) {
				drawTrain(&trains[i], sheepAnimation.texture, sheepSource);
				// DrawRectangleLinesEx(trains[i].rectangle, 2, RED); This are the hitboxes
			}

			// Draw all animated cars
			Rectangle carSource = getAnimationSource(&carAnimation);
			for (int i = 0; i < carCount; i++) {
				drawCar(&cars[i],carAnimation.texture,carSource);
				//DrawRectangleLinesEx(cars[i].rectangle, 2, RED); This are the hitboxes
			}

			// Draw animated player
			Rectangle billySource = getAnimationSource(&billyAnimation);
			Rectangle billyDestination = {getX(&player),getY(&player),100,100};
			DrawTexturePro(billyAnimation.texture,billySource,billyDestination,(Vector2){0, 0},0.0f,WHITE);
			//DrawRectangleLinesEx(getPlayerRectangle(&player), 2, RED); This are the hitboxes

			// Draw score
			DrawText(TextFormat("Score: %d", score), 0, 0, 20, WHITE);
			DrawText(TextFormat("Cars: %d", carCount),0, 25, 20, WHITE);
			DrawText(TextFormat("Trains: %d", trainCount),0, 50, 20, WHITE);

			// Game over
			if (!isPlayerAlive(&player)) {
				setHiScore(score);
				state = GAME_OVER;
			}

			break;
		}
		case GAME_OVER:
			drawEndPage(score, endTexture);
			if (isYesClicked()) {
				resetMap();
				score = 0;
				createPlayer(&player);

				carCount = 0;
				trainCount = 0;
				// nextFullRow = 14;
				for (int row = 0; row < ROWS; row++) {
					if (isCarLane(row)) {
						spawnCar(cars, &carCount, MAX_CARS, row * 100, GetScreenWidth());
					}
					if (isTrainLane(row)) {
						spawnTrain(trains, &trainCount, MAX_TRAINS, row * 100, GetScreenWidth());
					}
				}

				state = PLAYING;
			}
			else if (isNoClicked()) {
				exitGame = true;
			}
			break;
	}
			EndDrawing();
	}
	// Cleanup textures
	UnloadTexture(coin);
	UnloadTexture(road);
	UnloadTexture(grass);
	UnloadTexture(water);
	UnloadTexture(lily);
	UnloadTexture(startTexture);
	UnloadTexture(endTexture);
	// Unload all animations
	unloadAnimation(&billyAnimation);
	unloadAnimation(&carAnimation);
	unloadAnimation(&sheepAnimation);
	unloadAnimation(&treeAnimation);

	// Close the window
	CloseWindow();

	return 0;
}