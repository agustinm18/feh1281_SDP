/* Muscle Mania */
#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHImages.h"

// Define screen dimensions as consts
#define WIDTH 320
#define HEIGHT 240

// Player statistics (temporary starting values)
int gymLevel = 1;
int stamina = 100;
int money = 250;
int chestScore = 15;
int legScore = 20;
int backScore = 10;
int armScore = 25;
int cardioScore = 30;
int totalMuscle = 70;
int clicks = 150;

// Reusable button class
class Button {
private:
    int x, y;
    int width, height;
    const char* label;
    unsigned int backgroundColor;
    unsigned int textColor;
    bool held;

public:
    // Constructor to initialize all the values for this huge function <- might need to optimize
    Button(int xPos, int yPos, int w, int h, const char* text, unsigned int bg = BLACK, unsigned int fg = WHITE) {
        x = xPos;
        y = yPos;
        width = w;
        height = h;
        label = text;
        backgroundColor = bg;
        textColor = fg;
        held = false;
    }

    // Draw button
    void DrawButton() {
        // First make the rectangel at the requested location
        LCD.SetFontColor(backgroundColor);
        LCD.FillRectangle(x, y, width, height);

        LCD.SetFontColor(textColor);
        LCD.DrawRectangle(x, y, width, height);

        // Determine text length
        int length = strlen(label);

        // Make and center text
        LCD.SetFontScale(1);
        LCD.WriteAt(label, x + width/2 - length*6, y + height/2 - 8);
    }

    // Check if coordinates are inside button
    bool Contains(int touchX, int touchY) {
        return touchX >= x && touchX <= x + width && touchY >= y && touchY <= y + height;
    }

    // Detect a new button press
    bool Clicked(int touchX, int touchY, bool down) {
        bool clicked = down && !held && Contains(touchX, touchY);
        held = down;

        return clicked;
    }

    // Change background color
    void SetColor(unsigned int color) {
        backgroundColor = color;
    }

    // Change text color
    void SetTextColor(unsigned int color) {
        textColor = color;
    }
};

// function prototypes
void menuOpen();
void start();
void update();
void play();
void statistics();
void instructions();
void credits();
void backButton(int xpos, int ypos, int width, int height);
void waitForRelease();

//for now just this, starts off with the start screen and we instantly direct them to the menu
int main() {
    // Display start screen
    start();

    // Continuously return to main menu
    while (1) {
        menuOpen();
    }
}

//this funciton is purely dedicated to just the start screen with the title
// and the start button
// we should add a fire background later
void start() {
    // Clear screen
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    //Background image for start screen
    FEHImage startBG;
    startBG.Open("images/dumbellBG.png");
    startBG.Draw(0, 0);

    // Display title
    LCD.SetFontColor(BLACK);
    LCD.SetFontScale(1);
    LCD.WriteAt("Muscle Mania", WIDTH/2 - 70, 50);

    // Create Start button
    Button startButton(120, 170, 80, 40, "Start", WHITE, GRAY);
    startButton.DrawButton();

    update();

    // Wait for Start button to be clicked
    int x = 0, y = 0;

    while (true) {
        bool down = LCD.Touch(&x, &y);

        if (startButton.Clicked(x, y, down)) {
            waitForRelease();
            return;
        }

        update();
        Sleep(10);
    }
}

//less characters to type lol
void update() {
    LCD.Update();
}

//i think in the future we will have a menu button so i just made our thing a funtion
void menuOpen() {
    // Clear previous screen
    LCD.Clear();

    FEHImage menuBG1, menuBG2, menuBG3;
    menuBG1.Open("images/menuBG.1.png");
    menuBG1.Draw(0, 0);
    
    
    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Main Menu", 106, 15);

    // Create menu buttons
    Button playButton(WIDTH/2 - 77, 45, 155, 40, "Play");
    Button statsButton(WIDTH/2 - 75, 90, 150, 35, "Statistics");
    Button instructionsButton(WIDTH/2 - 75, 135, 150, 35, "Instructions");
    Button creditsButton(WIDTH/2 - 75, 180, 150, 35, "Credits");

    // Draw menu buttons
    playButton.DrawButton();
    statsButton.DrawButton();
    instructionsButton.DrawButton();
    creditsButton.DrawButton();

    //open menu animation <- there has to be a better way of doing this
    Sleep(100);
    menuBG2.Open("images/menuBG.2.png");
    menuBG2.Draw(0, 0);
    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Main Menu", 106, 15);
    playButton.DrawButton();
    statsButton.DrawButton();
    instructionsButton.DrawButton();
    creditsButton.DrawButton();
    Sleep(100);
    menuBG3.Open("images/menuBG.3.png");
    menuBG3.Draw(0, 0);
    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Main Menu", 106, 15);
    playButton.DrawButton();
    statsButton.DrawButton();
    instructionsButton.DrawButton();
    creditsButton.DrawButton();
    Sleep(100);
    menuBG2.Open("images/menuBG.2.png");
    menuBG2.Draw(0, 0);
    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Main Menu", 106, 15);
    playButton.DrawButton();
    statsButton.DrawButton();
    instructionsButton.DrawButton();
    creditsButton.DrawButton();
    Sleep(100);
    menuBG1.Open("images/menuBG.1.png");
    menuBG1.Draw(0, 0);
    LCD.SetFontColor(BLACK);
    LCD.WriteAt("Main Menu", 106, 15);
    playButton.DrawButton();
    statsButton.DrawButton();
    instructionsButton.DrawButton();
    creditsButton.DrawButton();
    Sleep(100);

    update();

    // Check for touchscreen input
    int x = 0, y = 0;

    // this is using the code that was shown in class but adapted
    while (true) {
        bool down = LCD.Touch(&x, &y); //see if the screen is touched and hold the coords

        //check through all the buttons to see if the click was on any
        //if it was then we wait for the button to be unclicked and we call the func
        if (playButton.Clicked(x, y, down)) {
            waitForRelease();
            play();
            return;
        }

        if (statsButton.Clicked(x, y, down)) {
            waitForRelease();
            statistics();
            return;
        }

        if (instructionsButton.Clicked(x, y, down)) {
            waitForRelease();
            instructions();
            return;
        }

        if (creditsButton.Clicked(x, y, down)) {
            waitForRelease();
            credits();
            return;
        }

        update();
        Sleep(10);
    }
}

// we don't need to do anything jsut yet, but here is where gameplay goes
void play() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);

    LCD.WriteAt("Muscle Mania", 88, 20);

    // Insert game code here
    LCD.WriteAt("Play game here", 70, 100);

    backButton(270, 0, 50, 25);
}

// Display player statistics based on our global scope variables
void statistics() {
    // Clear previous screen
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1);

    // Display title
    LCD.WriteAt("Statistics", 100, 8);
    LCD.DrawLine(20, 30, 300, 30);

    // Calculate total muscle
    totalMuscle = chestScore + legScore + backScore + armScore;

    // Display statistic labels
    LCD.SetFontColor(WHITE);

    LCD.WriteAt("Gym Level:", 25, 35);
    LCD.WriteAt("Stamina:", 25, 50);
    LCD.WriteAt("Money:", 25, 65);
    LCD.WriteAt("Chest Score:", 25, 80);
    LCD.WriteAt("Leg Score:", 25, 95);
    LCD.WriteAt("Back Score:", 25, 110);
    LCD.WriteAt("Arm Score:", 25, 125);
    LCD.WriteAt("Cardio Score:", 25, 140);
    LCD.WriteAt("Total Muscle:", 25, 155);
    LCD.WriteAt("Clicks:", 25, 170);

    // Display statistic values in green
    LCD.SetFontColor(GREEN);

    LCD.WriteAt(gymLevel, 235, 35);
    LCD.WriteAt(stamina, 235, 50);

    LCD.WriteAt("$", 223, 65);
    LCD.WriteAt(money, 235, 65);

    LCD.WriteAt(chestScore, 235, 80);
    LCD.WriteAt(legScore, 235, 95);
    LCD.WriteAt(backScore, 235, 110);
    LCD.WriteAt(armScore, 235, 125);
    LCD.WriteAt(cardioScore, 235, 140);
    LCD.WriteAt(totalMuscle, 235, 155);
    LCD.WriteAt(clicks, 235, 170);

    // Display back button and wait for input
    backButton(110, 190, 100, 35);
}

// this function literally just shows all the info for the game that you game me
// i tried to condense your bullets and fit it on one page
// if this isn't enough we can make another page
void instructions() {
    LCD.Clear();
    LCD.SetFontScale(1);
    LCD.SetFontColor(WHITE);

    FEHImage instrucBG;
    instrucBG.Open("images/instrucBG.png");
    instrucBG.Draw(0, 0);

    /*
    // Display title
    LCD.WriteAt("Instructions", 88, 5);
    LCD.DrawLine(10, 25, 310, 25);

    LCD.SetFontColor(GREEN);
    LCD.WriteAt("1. Train & Grow", 10, 30);

    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Time lifts in green zone.", 10, 45);
    LCD.WriteAt("Aim for 6-10 reps.", 10, 60);
    LCD.WriteAt("Beat records for growth.", 10, 75);

    LCD.SetFontColor(GREEN);
    LCD.WriteAt("2. Manage Resources", 10, 90);

    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Run. Buy enhancers.", 10, 105);
    LCD.WriteAt("At zero stamina, win the", 10, 120);
    LCD.WriteAt("recharge or GAME OVER.", 10, 135);

    LCD.SetFontColor(GREEN);
    LCD.WriteAt("3. Become a Champion", 10, 150);

    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Beat bosses. No recent", 10, 165);
    LCD.WriteAt("Juice. Win at Olympia.", 10, 180);
    LCD.WriteAt("Buy the Golden Dumbbell.", 10, 195);
*/
    backButton(270, 215, 50, 25);
    update();

        update();
        Sleep(10);

}

void credits() {
    LCD.Clear();
    LCD.SetFontColor(BLACK);

    FEHImage creditsBG;
    creditsBG.Open("images/creditsBG.png");
    creditsBG.Draw(0, 0);

    //credits <- does this look good
    LCD.SetFontScale(1);
    LCD.WriteAt("Credits", 118, 20);
    LCD.WriteAt("Muscle Mania", 88, 70);
    LCD.WriteAt("Developed by:", 82, 100);
    LCD.WriteAt("Agustin + Mughil", WIDTH/2 - 100, 130);

    backButton(110, 190, 100, 35);
}

void backButton(int xpos, int ypos, int width, int height) {
    // Create Back button
    Button back(xpos, ypos, width, height, "Menu");

    back.DrawButton();

    update();

    int x = 0, y = 0;

    while (true) {
        bool down = LCD.Touch(&x, &y);

        if (back.Clicked(x, y, down)) {
            waitForRelease();
            return;
        }

        update();
        Sleep(10);
    }
}

// Prevent touches from carrying over between screens
void waitForRelease() {
    int x = 0, y = 0;

    while (LCD.Touch(&x, &y)) {
        update();
        Sleep(10);
    }
}
