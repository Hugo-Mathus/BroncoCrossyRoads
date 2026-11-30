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


#define ROWS 6
#define COLS 10

	// 0 - grass
//{0,0,0,0,0,0,0,0,0,0},
	// 1 - road
//{1,1,1,1,1,1,1,1,1,1},
	// 2 - water
//{2,2,2,2,2,2,2,2,2,2},

	//0.1 - tree
	//0.2 - coin
	//0.3 - lilypad

	double fullMap[15][10] = {
		{0,0,2,0,0,0,0,0,0,0},
		{1,1,1,1,1,1,1,1,1,1},
		{0,0,0,0,0,0,0,0,0,0},
		{1,1,1,1,1,1,1,1,1,1},
		{2,2,2,2,2,2.3,2,2,2,2},
		{2,2.3,2,2,2,2.3,2.3,2,2,2},
		{1,1,1,1,1,1,1,1,1,1},
		{0,0,0,0,0,0,0,0,0,0},
		{2,2,2,2.3,2,2,2,2.3,2,2},
		{0,0,0,0,0,0,0,0,0,0},
		{2,2,2,2.3,2,2,2,2.3,2,2},
		{0,0,0.2,0,0,0,0,0.2,0,0},
		{1,1,1,1,1,1,1,1,1,1},
		{0,0,0,0,0,0,0,0,0,0},
		{0,0.1,0.1,0.1,0,0.1,0.1,0.1,0.1,0.1}
	};

	double map[6][10] = {
		{2.3,2,2,2,2,2,2,2,2,2},
		{0,0,0,0,0,0,0,0,0,0},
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

void moveMap(void) {
    static int nextFullRow = 14;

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
	Image treeImage = LoadImage("Anim_AppleTree.png");
	ImageResize(&treeImage, 100, 100);
	Texture tree = LoadTextureFromImage(treeImage);
	UnloadImage(treeImage);

	Image billyImage = LoadImage("Billy_PC.png");
	ImageResize(&billyImage, 100, 100);
	Texture billy = LoadTextureFromImage(billyImage);
	UnloadImage(billyImage);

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

	Image carImage = LoadImage("Cow.PNG");
	ImageResize(&carImage, 180, 90);
	Texture carTexture = LoadTextureFromImage(carImage);
	UnloadImage(carImage);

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

	Car car;
	createCar(&car, 1000, 400, 140, 90, 200.0f, -1);

	Train train;
	createTrain(&train, 1000, 100, 400, 100, 350.0f, -1);
	Texture trainImage = {0};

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

			for(int i = 0; i < width; i++) {
				for(int j = 0; j < height; j++) {
					
					if((int)map[j][i] == 1) {
						DrawTexture(road, (i*100), (j*100), WHITE);
						// DrawRectangle(i*100, j*100, 100, 100, GRAY);
					} else if((int)map[j][i] == 2) {
						DrawTexture(water, (i*100), (j*100), WHITE);
					} else {
						DrawTexture(grass, (i*100), (j*100), WHITE);

					}

				}
			}


			for(int i = 0; i < width; i++) {
				for(int j = 0; j < height; j++) {
					if(isTree(i, j)) {
						DrawTexture(tree, (i*100), (j*100), WHITE);
						// DrawRectangle((i*100) + 25, (j*100) + 25, 50, 50, DARKGREEN);
					} else if(fmod(map[j][i]*10,10) == 2) {
						DrawTexture(coin, (i*100), (j*100), WHITE);
						// DrawRectangle((i*100) + 25, (j*100) + 25, 50, 50, YELLOW);
					}else if(fmod(map[j][i]*10,10) == 3) {
						DrawTexture(lily, (i*100), (j*100), WHITE);
					}

				}

			}

			updateCar(&car, 1000);
			drawCar(&car, carTexture);
			DrawRectangleLinesEx(car.rectangle, 2, RED); //hitbox

			updateTrain(&train, 1000);
			drawTrain(&train, trainImage);
			DrawRectangleLinesEx(train.rectangle, 2, RED);

			
			x = getX(&player)/100;
			y = getY(&player)/100;

			// Player movement
			if (isPlayerAlive(&player)){
				movePlayer(&player, isTree(x, y-1),
									isTree(x, y+1),
									isTree(x-1, y),
									isTree(x+1, y));

				bool pressedUp = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP);
				bool alreadyAtTargetRow = (y == 3); // use `y == 2` if three tiles up from row 5
				bool treeAhead = isTree(x, y - 1);
				
				if (pressedUp && alreadyAtTargetRow && !treeAhead) {

					moveMap();
					scrollCar(&car, 100);
    				scrollTrain(&train, 100);
				}

				// Car or train collision
				if (playerHitsCar(&player, &car) || playerHitsTrain(&player, &train)){
					killPlayer(&player);
				}

				if(checkForWater(&player)) {
					killPlayer(&player);
					state = GAME_OVER;
				}
				
				checkCoins(&player);

			}

			// Draw player
			DrawTexture(billy, getX(&player), getY(&player), WHITE);
			DrawRectangleLinesEx(getPlayerRectangle(&player), 2, RED); //hitbox


			// draw some text using the default font
			DrawText(TextFormat("Score: %d", score), 0,0,20,WHITE);

			
			// end the frame and get ready for the next one  (display frame, poll input, etc...)
			if (!isPlayerAlive(&player)){
				setHiScore(score);
				state = GAME_OVER; //we will show the game over image instead of print a game over sign
			}
			break;
		}

		case GAME_OVER:
			drawEndPage(score, endTexture);
			//see if yes or no clicked and decide to reoad the game or exit the game
			if(isYesClicked()){
				//reset the map
			}
			else if(isNoClicked()){
				exitGame = true;
			}
			break;
	}
			EndDrawing();
	}
	// cleanup
	// unload our texture so it can be cleaned up
	UnloadTexture(tree);
	UnloadTexture(startTexture);
	UnloadTexture(endTexture);
	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	
	return 0;
}