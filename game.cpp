//---------------------Rush Hour--------------------------
//Name: Sarah Ayaz       Reg No. 260201081      Section: CS 07-B
//Name: Aymen Qaiser     Reg No. 260201083      Section: CS 07-B


// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;

// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;


// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = false;
bool movingDown = false;

//the element of the game
int element = 0;     

bool canSpawn = false;

//each unit of the board is a sqaure of width 50 pixel (windowWidth/20)
int widthOfUnit = 40;

int numOfObstacleCars = 0;

bool carrying = false;

int carriedDropX;
int carriedDropY;

int peoplePicked = 0;  // to increase obstacle car speed
int peoplePicked2 = 0;  // to increase taxi speed

int ticksUntilSpawn = 0;

int gameStartTime = 0;

int lastDeductionTime = -1000;  //-100 so that the very first hit is allowed

bool allowScoreDeduction = true;

const int MENU = 1;
const int PLAYING = 2;
const int GAME_OVER = 3;
const int LEADERBOARD = 4;

int gameState = MENU; 

int lastMoveTime = 0;

bool isRedTaxi = false;

int carPenalty = 0;          // hitting another car
int obstaclePenalty = 0;     // hitting a tree or box
int personPenalty = 5;       // same for both taxis, so it can stay fixed
int moveDelay = 0;           // minimum ms between taxi moves (for the speed difference)

int carInterval = 250;      //for the obstacle cars
const int MIN_CAR_INTERVAL = 40;

int taxiRow;
int taxiColumn;


void applyTaxiColor()
{
    if (isRedTaxi)
    {
        carPenalty = 3;
        obstaclePenalty = 2;
        moveDelay = 130;     // slower
    }
    else   // yellow
    {
        carPenalty = 2;
        obstaclePenalty = 4;
        moveDelay = 80;     // faster
    }
}

int menuStep = 0;

string playerName;


int spawnBoard[20][20]

    {{0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
     {0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0},
     {0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
     {0, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
     {0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};


//legend for elements:
   // 0 = blank
   // 1 = bulding
   // 2 = taxi
   // 3 = person
   // 4 = obstacles
   // 5 = obstacle car

void drawELement(int position, int row, int column)
{
    int x = widthOfUnit * column + 1;
    int y = widthOfUnit * row + 1;
    int size = widthOfUnit - 2;

    if (spawnBoard[row][column] == 1)
    DrawSquare(x, y, size, colors[SANDY_BROWN]);
    else
    DrawSquare(x, y, size, colors[SNOW]);
}

void drawScoreBoard()
{
    int x = 680;
    int y = 770;
    DrawString(x,y, "Score: " + Num2Str(score), colors[RED]);

}

int secondsLeft()
{
    int elapsed = (glutGet(GLUT_ELAPSED_TIME)-gameStartTime)/1000;      //seconds passed since the game statred
                                                                        //it doesnt count seconds, it measures start and end time and we calculate seconds from that. /1000 to convert ms to sec
    int left = 180 - elapsed;       //total time = 180sec (3 * 60)
    if (left < 0) left = 0;
    return left;
}

void drawTimer()
{
    int mins = secondsLeft()/60;
    int secs = secondsLeft() % 60;      //after converting to minutes, the remainder is the amount of d=seconds left
    string text = Num2Str(mins) + ":" + (secs < 10 ? "0" : "") + Num2Str(secs);
    DrawString(680, 740, "Time: " + text, colors[RED]);
}


void checkSpwanValidation(int position)
{
    if (position == 0)
    canSpawn = true;
    else
    canSpawn = false;
} 

void boardGrid()
{
    for(int row = 0; row < 20; row++)
    {
        for(int column = 0; column < 20; column++)
        {
          drawELement(spawnBoard[row][column], row, column );
        }
    }
}




// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


int taxiX = 0;
int taxiY = widthOfUnit * 19;

void drawTaxi() {
    DrawRectangle(taxiX-1, taxiY + 18 -1, 40 + 2, 9 +2, colors[BLACK]);
    DrawRectangle(taxiX + 8 - 1, taxiY + 9 + 17 - 1, 24 + 2, 5 + 2, colors[BLACK]);
    if (!isRedTaxi){
    DrawRectangle(taxiX, taxiY + 18, 40, 9, colors[ORANGE]);
    DrawRectangle(taxiX + 8, taxiY + 9 + 17, 24, 5, colors[ORANGE]);
    }
    else{
    DrawRectangle(taxiX, taxiY + 18, 40, 9, colors[RED]);
    DrawRectangle(taxiX + 8, taxiY + 9 + 17, 24, 5, colors[RED]);
    }
    DrawCircle(taxiX + 11, taxiY + 18, 4, colors[BLACK]);
    DrawCircle(taxiX + 28, taxiY + 18, 4, colors[BLACK]);
}


int positionOnBoard(int X, int Y)
{
    int Column = X / widthOfUnit;
    int Row = Y / widthOfUnit;

    return spawnBoard[Row][Column];
}
//Position of obstacle cars

struct obstacleCar{
    int X;
    int Y;
    int direction;
    int carRow;
    int carColumn;
};

obstacleCar* obstacleCars = new obstacleCar[numOfObstacleCars];

void growObstacleCars()
{
    obstacleCar* bigger = new obstacleCar[numOfObstacleCars + 1];   

    for (int i = 0; i < numOfObstacleCars; i++)                     
        bigger[i] = obstacleCars[i];

    delete[] obstacleCars;                                          
    obstacleCars = bigger;                                          
    bigger = NULL;
    numOfObstacleCars++;                                           
}


void assignCoords(int &X, int &Y)
{
    {
        X = GetRandInRange(0, 20) * widthOfUnit;      
        Y = GetRandInRange(0, 20) * widthOfUnit;
    }
}
struct person{

    int X;
    int Y;
    int dropLocationX;
    int dropLocationY;
    bool active = false;
};

const int numOfPeople = 5;


person* people = new person[numOfPeople]; 




void drawPerson(int personX, int personY)
{
    DrawCircle(personX + 19, personY + 33, 6, colors[BLACK]);
    DrawCircle(personX + 19, personY + 33, 4, colors[WHITE]);
    DrawLine(personX + 10, personY + 17, personX + 18, personY + 24, 2, colors[BLACK]);
    DrawLine(personX + 28, personY + 17, personX + 20, personY + 24, 2, colors[BLACK]);
    DrawLine(personX + 19, personY + 27, personX + 19, personY + 10, 2, colors[BLACK]);
    DrawLine(personX + 11, personY + 2, personX + 18, personY + 10, 2, colors[BLACK]);
    DrawLine(personX + 27, personY + 2, personX + 20, personY + 10, 2, colors[BLACK]);
}

void personLocation(int personNum)
{
    canSpawn = false;
    while (canSpawn == false){
    assignCoords(people[personNum].dropLocationX, people[personNum].dropLocationY);
    int position = positionOnBoard(people[personNum].dropLocationX, people[personNum].dropLocationY);
    checkSpwanValidation(position);
    }

}
bool isReservedDropCell(int x, int y)
{
    if (carrying && x == carriedDropX && y == carriedDropY)
        return true;                                  // the passenger in the taxi

    for (int i = 0; i < numOfPeople; i++)             // waiting people's destinations
        if (people[i].active &&
            people[i].dropLocationX == x && people[i].dropLocationY == y)
            return true;

    return false;
}

void spawnPerson(int personNo)
{
    canSpawn = false;
    while (canSpawn == false) {
    assignCoords(people[personNo].X, people[personNo].Y);
    int position = positionOnBoard(people[personNo].X, people[personNo].Y);
    checkSpwanValidation(position);
    if (isReservedDropCell(people[personNo].X, people[personNo].Y))
        canSpawn = false;
    }
    people[personNo].active = true;
    person& per = people[personNo];
    spawnBoard[per.Y / widthOfUnit][per.X / widthOfUnit] = 3;
    personLocation(personNo);
}

int countActivePeople()
{
    int count = 0;
    for ( int i = 0; i < numOfPeople; i++)
    {
        if (people[i].active)
        count++;
    }
    return count;
}

int findInactiveSlot()
{
    for (int i = 0; i < numOfPeople; i++)
    {
        if(!people[i].active)
        return i;
    }
    return -1;
}

int assignDirectionToObstacleCar()
{
    return GetRandInRange(1, 5);
};


void drawObstacleCar(int obstacleCarX, int obstacleCarY){
    DrawRectangle(obstacleCarX -1, obstacleCarY + 18 -1, 40 + 2, 9 +2, colors[BLACK]);
    DrawRectangle(obstacleCarX + 8 - 1, obstacleCarY + 9 + 17 - 1, 24 + 2, 5 + 2, colors[BLACK]);
    DrawRectangle(obstacleCarX, obstacleCarY + 18, 40, 9, colors[TEAL]);
    DrawRectangle(obstacleCarX + 8, obstacleCarY + 9 + 17, 24, 5, colors[TEAL]);
    DrawCircle(obstacleCarX + 11, obstacleCarY + 18, 4, colors[BLACK]);
    DrawCircle(obstacleCarX + 28, obstacleCarY + 18, 4, colors[BLACK]);
}

bool obstacleCarPresent = false;

void spawnObstacleCar()
{
    canSpawn = false;
    growObstacleCars();
    while (canSpawn == false){
    assignCoords(obstacleCars[numOfObstacleCars-1].X, obstacleCars[numOfObstacleCars-1].Y);
    int position = positionOnBoard(obstacleCars[numOfObstacleCars-1].X, obstacleCars[numOfObstacleCars-1].Y);
    checkSpwanValidation(position);
    }
    obstacleCars[numOfObstacleCars-1].direction = assignDirectionToObstacleCar();
    obstacleCarPresent = true;
    obstacleCar& car = obstacleCars[numOfObstacleCars-1];
    spawnBoard[car.Y / widthOfUnit][car.X / widthOfUnit] = 5;       //marks the position of the car in the spawn board
}


    //this logic is for obstacle cars, not the taxi
void moveObstacleCar(int &X, int &Y, int &direction) {

    int nextX = X;
    int nextY = Y;
    int column = X / widthOfUnit;
    int row = Y / widthOfUnit;
    int nextColumn;
    int nextRow;
        if (direction == 1) {
        if (nextX >= widthOfUnit)
            nextX -= widthOfUnit;
    }

    else if (direction == 2) {
        if (nextX < 800 - widthOfUnit)
            nextX += widthOfUnit;
    }

    else if (direction == 3) {
        if (nextY < 800 - widthOfUnit)
            nextY += widthOfUnit;
    }

    else if (direction == 4) {
        if (nextY >= widthOfUnit)
            nextY -= widthOfUnit;
    }
    nextColumn = nextX / widthOfUnit;
    nextRow = nextY / widthOfUnit;
    if ((nextX == X && nextY == Y) || spawnBoard[nextRow][nextColumn] != 0)
    {
        
        direction = assignDirectionToObstacleCar();
    }
    else {
        spawnBoard[row][column]=0;
        X = nextX;
        Y = nextY;
        spawnBoard[nextRow][nextColumn]=5;
    }
    
}

void drawSpaceMessage(int X, int Y)
{
    DrawString(X - 5, Y + 40, "Space", colors[BLACK] );
}


int findAdjacentPerson()        // index of the adjacent person, or -1
{
    int taxiCol = taxiX / widthOfUnit;
    int taxiRow = taxiY / widthOfUnit;

    for (int i = 0; i < numOfPeople; i++)
    {
        if (!people[i].active) continue;

        int dCol = abs(people[i].X / widthOfUnit - taxiCol);        //difference in columns (between person and taxi)
        int dRow = abs(people[i].Y / widthOfUnit - taxiRow);        //difference in rows

        if (dCol + dRow == 1)
            return i;
    }
    return -1;
}

void drawDropLocation(int X, int Y)
{
    int size = widthOfUnit - 2;
    DrawSquare(X + 1, Y + 1, size, colors[LIME]);
}

void pickup(int index)
{
    people[index].active = false;
    spawnBoard[people[index].Y / widthOfUnit][people[index].X / widthOfUnit] = 0;
    carrying = true;
    carriedDropX = people[index].dropLocationX;
    carriedDropY = people[index].dropLocationY;
    if (countActivePeople() < 3)
    {
        int slot = findInactiveSlot();
        if (slot != -1)
        spawnPerson(slot);
    }
}

void dropPerson()
{
    if (carrying == true )
    {
        if (taxiX == carriedDropX && taxiY == carriedDropY)
        {
            carrying = false;
            score = score + 10;
            peoplePicked++;
            if (peoplePicked == 2)
            {
                spawnObstacleCar();
                if (carInterval > MIN_CAR_INTERVAL)
                carInterval -= 10;      //makes the cars faster
                peoplePicked = 0;
            }
            if(peoplePicked2 == 5)
            {
                if (moveDelay > MIN_CAR_INTERVAL)
                moveDelay -= 15;
            }
        }
    }
}

// checks if there's a person nearby
bool isNearPerson(int x, int y)
{
    int candidateRow = y / widthOfUnit;
    int candidateColumn = x / widthOfUnit;

    for (int i = 0; i < numOfPeople; i++)
    {

        if (people[i].active == false &&
            people[i].dropLocationX == 0 &&
            people[i].dropLocationY == 0)
        {
            continue;
        }

        if (people[i].active == true)
        {
            int personRow = people[i].Y / widthOfUnit;
            int personColumn = people[i].X / widthOfUnit;

            if (abs(candidateRow - personRow) <= 1 &&
                abs(candidateColumn - personColumn) <= 1)
            {
                return true;
            }
        }

        if (people[i].dropLocationX != 0 ||
            people[i].dropLocationY != 0)
        {
            int dropRow = people[i].dropLocationY / widthOfUnit;
            int dropColumn = people[i].dropLocationX / widthOfUnit;

            if (abs(candidateRow - dropRow) <= 1 &&
                abs(candidateColumn - dropColumn) <= 1)
            {
                return true;
            }
        }
    }

    return false;
}


//tress and trashcans static obstacles hain
struct staticObstacle
{
    int X;
    int Y;
    int type;
};

int numOfStaticObstacles = 0;
staticObstacle* staticObstacles = new staticObstacle[numOfStaticObstacles];

void drawTree(int X, int Y)
{

    DrawRectangle(X + 16, Y + 4, 8, 16, colors[BROWN]);

    DrawCircle(X + 20, Y + 25, 12, colors[GREEN]);
    DrawCircle(X + 13, Y + 21, 8, colors[DARK_GREEN]);
    DrawCircle(X + 27, Y + 21, 8, colors[DARK_GREEN]);
}

void drawTrashCan(int X, int Y)
{
    DrawRectangle(X + 10, Y + 13, 20, 22, colors[GRAY]);

    DrawRectangle(X + 8, Y + 9, 24, 4, colors[DARK_GRAY]);

    DrawRectangle(X + 15, Y + 17, 2, 14, colors[DARK_GRAY]);
    DrawRectangle(X + 23, Y + 17, 2, 14, colors[DARK_GRAY]);
}

void growStaticObstacles()
{
    staticObstacle* bigger = new staticObstacle[numOfStaticObstacles + 1];

    for (int i = 0; i < numOfStaticObstacles; i++)
    {
        bigger[i] = staticObstacles[i];
    }

    delete[] staticObstacles;
    staticObstacles = bigger;
    numOfStaticObstacles++;
}

void spawnStaticObstacle()
{
    int X, Y;
    bool validPosition = false;

    for (int attempt = 0; attempt < 100; attempt++)
    {
        X = GetRandInRange(0, 19) * widthOfUnit;
        Y = GetRandInRange(0, 19) * widthOfUnit;

        if (positionOnBoard(X, Y) == 0 &&
            !isNearPerson(X, Y))
        {
            validPosition = true;
            break;
        }
    }

    if (!validPosition)
        return;

    growStaticObstacles();

    staticObstacles[numOfStaticObstacles - 1].X = X;
    staticObstacles[numOfStaticObstacles - 1].Y = Y;

    // tree = 1 ; trash can = 2
    staticObstacles[numOfStaticObstacles - 1].type =
        GetRandInRange(1, 3);

    // Mark cell taken
    spawnBoard[Y / widthOfUnit][X / widthOfUnit] = 4;
}


bool canDeduct()
{
    return glutGet(GLUT_ELAPSED_TIME) - lastDeductionTime >= 350;
}

void deductScore(int points)
{
    if(canDeduct())
    {
        score -= points;
        lastDeductionTime = glutGet(GLUT_ELAPSED_TIME);
    }
    
}

void drawLeaderboard()
{
    DrawSquare(0,0, 810, colors[BLACK]); 
    DrawString(360,460,"No Entries", colors[WHITE]);
    int x = 40, y = 40;
    DrawString(x,y,"Press Esc to quit", colors[WHITE]);
    DrawString(x,y+25,"Press 1 to go back to Menu", colors[WHITE]);
    
}

void drawMenu()
{
    DrawSquare(0,0, 810, colors[BLACK]);
    DrawString(300, 500, "RUSH HOUR", colors[RED]);

    if (menuStep == 0)
    {
        DrawString(250, 440, "1 - Play game", colors[WHITE]);
        DrawString(250, 410, "2 - View leaderboard", colors[WHITE]);
    }
    else if (menuStep == 1)
    {
        DrawString(250, 440, "Choose your taxi:", colors[WHITE]);
        DrawString(250, 410, "1 - Red   2 - Yellow   3 - Random", colors[WHITE]);
    }
    else if (menuStep == 2)
    {
        DrawString(250, 440, "Enter your name:", colors[WHITE]);
        int boxX = 250, boxY = 390, boxW = 260, boxH = 40;
        DrawRectangle(boxX - 2, boxY - 2, boxW + 4, boxH + 4, colors[BLACK]);   // border
        DrawRectangle(boxX, boxY, boxW, boxH, colors[WHITE]);
        DrawString(boxX + 8, boxY + 10, playerName, colors[BLACK]);
        DrawString(250, 360, "Press Enter to start", colors[WHITE]);
    }
}

void drawGame()
{
    boardGrid();

    // Draw static obstacles
    for (int i = 0; i < numOfStaticObstacles; i++)
    {
        if (staticObstacles[i].type == 1)
        {
            drawTree(staticObstacles[i].X, staticObstacles[i].Y);
        }
        else if (staticObstacles[i].type == 2)
        {
            drawTrashCan(staticObstacles[i].X, staticObstacles[i].Y);
        }
    }
    
    drawTimer();
    
    if (carrying == true)
    drawDropLocation(carriedDropX, carriedDropY);

    //draw the obstacle car
    
    if((findAdjacentPerson() != -1 && carrying == false)||(carrying == true && taxiX == carriedDropX && taxiY == carriedDropY) )
    drawSpaceMessage(taxiX, taxiY);


    if (obstacleCarPresent == true)
    for (int i = 0; i < numOfObstacleCars; i++)
    drawObstacleCar(obstacleCars[i].X, obstacleCars[i].Y);      //draw obstacle cars


    for (int i = 0; i < numOfPeople; i++)
    {
        if (people[i].active == true)
    drawPerson(people[i].X, people[i].Y);
    }

   
   drawTaxi();

   drawScoreBoard();
}

void drawGameOver()
{
    DrawSquare(0,0,810,colors[BLACK]);
    int X = 320;
    int Y = 450;
    if (score < 100)
    DrawString (X,Y,"GAME OVER", colors[RED]);
    else
    DrawString (X + 20,Y,"YOU WIN", colors[GREEN]);
    DrawString (X+20, Y- 25, "Score: " + Num2Str(score), colors[WHITE]);
    DrawString(X - 60, Y - 70, "Press Z to play again", colors[WHITE]);
    DrawString(X - 60, Y - 95, "Press X to see leaderboard", colors[WHITE]);
    DrawString(X - 60, Y - 120, "Press Esc to quit", colors[WHITE]);
}

void startNewGame()
{
    menuStep = 0;
    applyTaxiColor();
    for (int r = 0; r < 20; r++)
    for (int c = 0; c < 20; c++)
        if (spawnBoard[r][c] != 1)
            spawnBoard[r][c] = 0;

    taxiX = 0;
    taxiY = widthOfUnit * 19;
    spawnBoard[taxiY / widthOfUnit][taxiX / widthOfUnit] = 2;

    carInterval = 250;

    delete[] staticObstacles;
    staticObstacles = new staticObstacle[0];
    numOfStaticObstacles = 0;
    for (int i = 0; i < 8; i++)        
        spawnStaticObstacle();

    // numbers and flags
    score = 0;
    carrying = false;
    peoplePicked = 0;
    lastDeductionTime = -1000;
    ticksUntilSpawn = GetRandInRange(50, 201);

    // people: all slots empty, then spawn 5
    for (int i = 0; i < numOfPeople; i++)
        people[i].active = false;
    for (int i = 0; i < numOfPeople; i++)
        spawnPerson(i);

    // cars: throw the old array away and start from zero
    delete[] obstacleCars;
    obstacleCars = new obstacleCar[0];
    numOfObstacleCars = 0;
    spawnObstacleCar();

    // clock and state
    gameStartTime = glutGet(GLUT_ELAPSED_TIME);
    gameState = PLAYING;
}

// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.662745098039216, 0.662745098039216, 0.662745098039216, 1);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

    if (gameState == MENU)
    drawMenu();

    if (gameState == LEADERBOARD)
    drawLeaderboard();

    if (gameState == PLAYING)
    drawGame();
    else if (gameState == GAME_OVER)
    drawGameOver();

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}


// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================

//this logic is for the player taxi
void NonPrintableKeys(int key, int x, int y) {

    if (gameState != PLAYING) return;       //if game is not running these commands dont play
    if (glutGet(GLUT_ELAPSED_TIME) - lastMoveTime < moveDelay) return;
    int nextX = taxiX;
    int nextY = taxiY;
    
    int column = taxiX/widthOfUnit;
    int row = taxiY/widthOfUnit;


    if (key == GLUT_KEY_LEFT) {
        if (nextX >= widthOfUnit)
            nextX -= widthOfUnit;
    }

    else if (key == GLUT_KEY_RIGHT) {
        if (nextX < 800 - widthOfUnit)
            nextX += widthOfUnit;
    }

    else if (key == GLUT_KEY_UP) {
        if (nextY < 800 - widthOfUnit)
            nextY += widthOfUnit;
    }

    else if (key == GLUT_KEY_DOWN) {
        if (nextY >= widthOfUnit)
            nextY -= widthOfUnit;
    }

    int nextColumn = nextX / widthOfUnit;
    int nextRow = nextY / widthOfUnit;

    int target = spawnBoard[nextRow][nextColumn];

    if (target == 0)
    {
        taxiX = nextX;
        taxiY = nextY;
        spawnBoard[nextRow][nextColumn] = 2;
        spawnBoard[row][column] = 0;
        lastMoveTime = glutGet(GLUT_ELAPSED_TIME);
    }
    else if (target == 3)       //hits a person
    {
        deductScore(personPenalty);

    }
    else if (target == 5)       //hits a car
    {
        deductScore(carPenalty);  //for yellow taxi
    }
    else if (target == 4 )   //hits object obstacle (tree or trash can)
    {
        deductScore(obstaclePenalty);      // for yellow taxi
    }
    glutPostRedisplay();
}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        delete[] people;
        people = NULL;
        delete[] obstacleCars;
        obstacleCars = NULL;
        exit(0);
    }

    if(gameState == MENU)
    {
        if (menuStep == 0)
        {
            if(key == '1')
            menuStep = 1;
            else if (key == '2')
            gameState = LEADERBOARD;
        }
        else if (menuStep == 1)
        {
            if (key == '1')
            isRedTaxi = true;
            else if (key == '2')
            isRedTaxi = false;
            else if (key == '3')
            {
                int temp = GetRandInRange(1,3);
                if (temp == 1)
                isRedTaxi = false;
                else
                isRedTaxi = true;
            }
            if (key =='1' || key == '2' || key == '3')
            menuStep = 2;
        }
        else if (menuStep == 2 ){
            if(key == 13){
                if (playerName.size() > 0){
                gameState = PLAYING;
                 startNewGame();
                }
            }
            else if (key == 8 || key == 127)                 // Backspace & delete
            {
                if (playerName.size() > 0){
                playerName.erase(playerName.size() - 1);
                }
            }
            else if (key > 32 && key <= 126 && playerName.size() < 12){   // range of alphabets
                
                playerName += (char)key;                     // (char) converts ascii value to the actual character
                }
            }
    }

    if (key == ' ')
    {
        if (gameState != PLAYING) return;
        int index = findAdjacentPerson();
        if (index != -1 && carrying == false)
        {
            pickup(index);
        }

        else if (carrying == true && taxiX == carriedDropX && taxiY == carriedDropY)
        {
            dropPerson();
        }
    }
    if (gameState == GAME_OVER)
{
    if (key == 'z' || key == 'Z') startNewGame();
    else if (key == 'x' || key == 'X') gameState = LEADERBOARD;
}
    if (gameState == LEADERBOARD)
    {
        if (key == '1')
        gameState == MENU;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move obstacle cars
    if (gameState == PLAYING){
    for (int i = 0; i < numOfObstacleCars; i++)
        moveObstacleCar(obstacleCars[i].X, obstacleCars[i].Y, obstacleCars[i].direction);


    ticksUntilSpawn--;
    if (ticksUntilSpawn <= 0)
    {
        if(countActivePeople() < 5)
        {
            int slot = findInactiveSlot();
            if (slot!= -1)
            spawnPerson(slot);
        }
        ticksUntilSpawn = GetRandInRange(50, 201);
    }

    if (secondsLeft() == 0)
    {
        gameState = GAME_OVER;
    }
    }
    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(carInterval, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}

// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 800;
    int windowHeight = 800;

    InitRandomizer();   // seed the random number generator


    

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system


    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}