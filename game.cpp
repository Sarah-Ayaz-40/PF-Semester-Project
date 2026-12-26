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
   // 1 =  bulding
   // 2 = taxi
   // 3 = persom
   // 4 = deliver location (not used)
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
    DrawRectangle(taxiX, taxiY + 18, 40, 9, colors[ORANGE]);
    DrawRectangle(taxiX + 8, taxiY + 9 + 17, 24, 5, colors[ORANGE]);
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
    int speed;
    int direction;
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
};

int numOfPeople;

bool personPresent = false;

person* people = NULL;


void growNumOfPeople()
{
    person* bigger = new person[numOfPeople + 1];   

    for (int i = 0; i < numOfPeople; i++)                     
        bigger[i] = people[i];

    delete[] people;                                          
    people = bigger;                                          
    bigger = NULL;
    numOfPeople++;

}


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

void spawnPerson(int personNo)
{
    canSpawn = false;
    while (canSpawn == false){
    assignCoords(people[personNo].X, people[personNo].Y);
    int position = positionOnBoard(people[personNo].X, people[personNo].Y);
    checkSpwanValidation(position);
    }
    person& per = people[personNo];
    spawnBoard[per.Y / widthOfUnit][per.X / widthOfUnit] = 3;
    personLocation(personNo);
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

bool nearPerson = false;

void pickPerson()
{
    nearPerson = false;
    int taxiPosition = positionOnBoard(taxiX, taxiY);
    if (positionOnBoard(taxiX + widthOfUnit, taxiY) == 3 || positionOnBoard(taxiX -widthOfUnit, taxiY) == 3
     || positionOnBoard(taxiX, taxiY + widthOfUnit) == 3 || positionOnBoard(taxiX, taxiY - widthOfUnit) == 3)
     nearPerson = true;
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

    // Draw Grid
    boardGrid();

    //draw the obstacle car
    
    if(nearPerson == true)
    drawSpaceMessage(taxiX, taxiY);

    // Draw the player's car
    drawTaxi();

    if (obstacleCarPresent == true)
    for (int i = 0; i < numOfObstacleCars; i++)
    drawObstacleCar(obstacleCars[i].X, obstacleCars[i].Y);      //draw obstacle cars


    for (int i = 0; i < numOfPeople; i++)
    drawPerson(people[i].X, people[i].Y);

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

    if (spawnBoard[nextRow][nextColumn] == 0){
        spawnBoard[row][column] = 0;
        taxiX = nextX;
        taxiY = nextY;
        spawnBoard[nextRow][nextColumn] = 2;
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
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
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
    for (int i = 0; i < numOfObstacleCars; i++)
        moveObstacleCar(obstacleCars[i].X, obstacleCars[i].Y, obstacleCars[i].direction);

    pickPerson();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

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

    spawnBoard[taxiY / widthOfUnit][taxiX / widthOfUnit] = 2;

    numOfPeople = GetRandInRange(3, 6);
    people = new person[numOfPeople];
    
    for (int i = 0; i < numOfPeople; i++)
    spawnPerson(i);

    spawnObstacleCar();
    spawnObstacleCar();
    spawnObstacleCar();
    spawnObstacleCar();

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