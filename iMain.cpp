#include "iGraphics.h"
#include <bits/stdc++.h>
#include <windows.h>
#include <SDL.h>
#include <SDL_mixer.h>
#include <cstdio>
#include <cstring>

int x = 200, y = 450;
int rects[9][4] = {
	{565, 170, 70, 18},
	{465, 240, 70, 18},                                                  
	{665, 240, 70, 18},
	{365, 310, 70, 18},
	{765, 310, 70, 18},
	{265, 380, 70, 18},
	{865, 380, 70, 18},
	{165, 450, 70, 18},
	{965, 450, 70, 18}
};

int rects2[9][4]={
    {165, 170, 70, 18},
    {965, 170, 70, 18},
    {865, 240, 70, 18},
    {265, 240, 70, 18},
    {765, 310, 70, 18},
    {356, 310, 70, 18},
    {665, 380, 70, 18},
    {465, 380, 70, 18},
    {565, 450, 70, 18}
};

int rects3[11][4]={
    {111, 230, 70, 18},
    {292, 240, 70, 18},
    {473, 230, 70, 18},
    {654, 240, 70, 18},
    {835, 230, 70, 18},
    {1016, 340, 70, 18},
    {835, 450, 70, 18},
    {654, 460, 70, 18},
    {473, 450, 70, 18},
    {292, 460, 70, 18},
    {111, 450, 70, 18}
};

bool level1loaded = false;
bool level2loaded = false;
bool level3loaded = false;

int NUM_MONSTERS = 25;
int remainingMonsters = NUM_MONSTERS;
int monsterX[25];
int monsterY[25];
int monsterDX[25];
int monsterDY[25];
int monsteractive[25];

int NUM_MONSTERS2 = 30;
int remainingMonsters2 = NUM_MONSTERS2;
int monster2X[30];
int monster2Y[30];
int monster2DX[30];
int monster2DY[30];
int monster2active[30];
int current_level=1;

int NUM_MONSTERS3 = 45;
int remainingMonsters3 = NUM_MONSTERS3;
int monster3X[45];
int monster3Y[45];
int monster3DX[45];
int monster3DY[45];
int monster3active[45];

int monsterWidth = 50;
int monsterHeight = 50;
int bulletWidth = 40;
int bulletHeight = 40;

Image backgroundImg;
Image monsterimg;
Image platformImages[4]; 
Image shopImages[6];

bool death = true;

int dead = 0;
int deadcounter=1;
int deadanimationfinished=0;

int gameactive=1;

int page = 2;

int easy=1;
int medium=0; 
int hard=0;

int life=5;

int characterWidth = 50;
int characterHeight = 50;

int timer1;
int timer2;
int timer3;
int timer4;
int timer5;

bool right=0;
bool left=1;

int idlestate=1;
bool idle=1;

int runstate=1;
bool run=0;

int jumpstate=1;
int jump=0;
int fall=0;

int gravity = -1;
int velocityY = 0;

int slide=0;
int slidestate=1;

int shoot=0;
int shootstate=1;

int maxbullets = 100;
int bulletcounter = 0;
int bulletx[100];
int bullety[100];
int bulletdx[100];
int bulletdy[100];
int bulletstate[100];
int bulletactive[100];
int musictimer;

int menuactive=1;

Mix_Music* musicTrack1 = nullptr; 
Mix_Chunk* musicTrack2 = nullptr;
Mix_Chunk* musicTrack3 = nullptr;
Mix_Chunk* musicTrack4 = nullptr;
Mix_Chunk* musicTrack5 = nullptr;
Mix_Chunk* musicTrack6 = nullptr;
Mix_Chunk* musicTrack7 = nullptr;

Mix_Chunk* gameTrack1= nullptr;
Mix_Chunk* gameTrack2= nullptr;
Mix_Chunk* gameTrack3= nullptr;
Mix_Chunk* gameTrack4= nullptr;
Mix_Chunk* gameTrack5= nullptr;
Mix_Chunk* gameTrack6= nullptr;
Mix_Chunk* gameTrack7= nullptr;
Mix_Chunk* gameTrack8= nullptr;
Mix_Chunk* gameTrack9= nullptr;
Mix_Chunk* gameTrack10= nullptr;
Mix_Chunk* gameTrack11= nullptr;

int jumponly=0;
int newMusicState = 0;
int musicState;
int storycleared=0;

void playBackgroundMusic(){
    Mix_PlayMusic(musicTrack1, -1);
}

void playMusic() {

    if(newMusicState != musicState){
        newMusicState = musicState;
        if(newMusicState == 2){
            Mix_PlayChannel(-1, musicTrack2, 0);
        } else if(newMusicState == 3){
            Mix_PlayChannel(-1, musicTrack3, 0);
        } else if(newMusicState == 4){
            Mix_PlayChannel(-1, musicTrack4, 0);
        } else if(newMusicState == 5){
            Mix_PlayChannel(-1, musicTrack5, 0);
        } else if(newMusicState == 6){
            Mix_PlayChannel(-1, musicTrack6, 0);
            if(!Mix_PlayingMusic()){
                storycleared = 1;
            }
        } else if(newMusicState == 7){
            Mix_PlayChannel(-1, musicTrack7, 0);
        }
    }
}

void initializeLevel1();
void initializeLevel2();
void initializeLevel3();
void initializeTutorialShooting();
void updatePosition();
void updateMonsters();
void updateMonstersLevel2();
void updateMonstersLevel3();
bool isColliding2(int xx, int yy, int rectx, int recty, int rectw, int recth);
void endGame();
void tensecondtimer();
void resetGame();

// menu items (case 2)
int menuidlestate=1;
bool menuidle=1;
int menutimer1;
int welcomestate=0;

char* welcome1="Welcome! Ready to start?";
int length = strlen(welcome1);
char* welcome = new char[length + 1];

int menutimer2;
int circle[3]={0, 0, 0};
int namestate=1;

int multipleFifty2=0;
void handleNameAnimation(){
    multipleFifty2++;
    if(multipleFifty2%4==0){
        multipleFifty2-=4;
        namestate++;
        if(namestate == 3){
            namestate = 1;
        }
    }
}

int multipleFifty=0;
void handlewelcomeanimation(){
    multipleFifty++;
    if(multipleFifty%2==0){
        multipleFifty-=2;
        welcomestate++;
        if (welcomestate == 1) {
            circle[0] = 1;
        } else if (welcomestate == 2) {
            circle[1] = 1;
        } else if (welcomestate == 3) {
            circle[2] = 1;
        } else if (welcomestate >= 4 && welcomestate < length + 4) {
            int idx = welcomestate - 4;
            if (idx < length) { 
                welcome[idx] = welcome1[idx];
                welcome[idx + 1] = '\0';
            }
        }
    }
}

void handleMenuIdleAnimation(){
    if(menuidle){
        menuidlestate++;
        if(menuidlestate>10){
            menuidlestate=1;
        }
    }
}

void menubarleftside(){
    // Left half:
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth *2/3, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    if(menuidle){
        char str[23];
        sprintf(str, "image\\right\\Idle__%d_.png", menuidlestate);
        iShowBMPResized(100, 100, str, 200, 200);
    }
    iSetColor(255, 255, 255);
    if(circle[0]){
        iShowCircle(260, 270, 5, 1);
    }
    if(circle[1]){
        iShowCircle(310, 300, 10, 2);
    }
    if(circle[2]){
        iShowCircle(340, 350, 15, 3);
    }
    ishowmanualtext(300, 400, welcome, 20);
}

int boldness=500;
int boldness2=500;
void menubarrightside(){
    // Right half:
    iSetColor(0, 9, 0);
    iFilledRectangle(iScreenWidth*2/3, 0, iScreenWidth / 3, iScreenHeight);
    for(int i=0; i<40; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3+i*10, 0, iScreenWidth*2/3+i*10, iScreenHeight);
    }
    for(int i=0; i<60; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3, i*10, iScreenWidth, i*10);
    }
    iSetColor(255, 255, 255); 
    iFilledRectangle(iScreenWidth / 2 + 310, iScreenHeight - 220, 150, 50);
    if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 220 && iMouseY<=iScreenHeight - 170){
        if(leftMouseButtonPressed){
            page=4;
            initializeTutorialShooting();
        }
        iFilledRectangle(iScreenWidth / 2 + 305, iScreenHeight - 225, 160, 60);
        boldness=700;
    }else{
        boldness=300;
    }
    
    iSetColor(0, 0, 0); 
    ishowheadingtext(iScreenWidth / 2 + 325, iScreenHeight - 205, "Instructions", 20, boldness);
    iSetColor(255, 255, 255);
    iFilledRectangle(iScreenWidth / 2 + 310, iScreenHeight - 290, 150, 50);
    if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 290 && iMouseY<=iScreenHeight - 240){
        iFilledRectangle(iScreenWidth / 2 + 305, iScreenHeight - 295, 160, 60);
        boldness2=700;
    }else{
        boldness2=300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(iScreenWidth / 2 + 323, iScreenHeight - 275, "Start Game", 20, boldness2);
    
    iSetColor(255, 255, 255);
    iFilledRectangle(iScreenWidth / 2 + 310, iScreenHeight - 360, 150, 50);
    if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 360 && iMouseY<=iScreenHeight - 310){
        iFilledRectangle(iScreenWidth / 2 + 305, iScreenHeight - 365, 160, 60);
        boldness2=700;
    }else{
        boldness2=300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(iScreenWidth / 2 + 323, iScreenHeight - 345, "Leaderboard", 20, boldness2);
}
// menu end..

// tutorial state(case 4)
int tutorialrunstate=1;
int tutorialidlestate=1;
int tutorialx=140, tutorialy=80;
int tutorialleft=0;
int tutorialright=1;
char* line1="Step 1: Checkpooint(Right flag)!! Press 'f' to move right.";
char* line2="Step 2: Checkpoint(Left flag)!! Press 's' to move left.";
char* line3="Step 3: Checkpoint(Platform flat)!! Press 'e' to jump.";
char* line4="Step 4: Now shoot at the left flag.. (Direction: Mouse)";
char* line5="Step 5: Congratulations! You have completed the tutorial.";
char* tutorialStep = new char[100];
int linestate=0;
int stepIndex = 1;
int tutorialMaxBullets = 100;
int tutorialBulletCounter = 0;
int* tutorialBulletX = nullptr;
int* tutorialBulletY = nullptr;
int* tutorialBulletDX = nullptr;
int* tutorialBulletDY = nullptr;
int* tutorialBulletState = nullptr;
int* tutorialBulletActive = nullptr;
int tutorialshoot = 0;
int tutorialshootstate = 1;

void handletutorialrunstate() {
    if(iIsKeyPressed('f')){
        tutorialright = 1;
        tutorialleft = 0;
        if(tutorialx < 640){
            tutorialx += 10;
        }
        tutorialidlestate=1;
    }else if(iIsKeyPressed('s')){
        tutorialleft = 1;
        tutorialright = 0;
        if(tutorialx > 110){
            tutorialx -= 10;
        }
        tutorialidlestate=1;
    }
    if(iIsKeyPressed('f') || iIsKeyPressed('s')){
        tutorialrunstate++;
        if(tutorialrunstate == 8){
            tutorialrunstate = 1;
        }
    }
}

void handletutorialidlestate() {
    tutorialidlestate++;
    if(tutorialidlestate == 9){
        tutorialidlestate = 1;
    }
}

int tutorialflagstate=1;
void handletutorialflaganimation(){
    tutorialflagstate++;
    if(tutorialflagstate == 10){
        tutorialflagstate = 1;
    }
}

int tutorialjump=0;
int tutorialjumpstate=1;

void handletutorialjumpstate() {
    velocityY += gravity;
    tutorialy += velocityY;

    if (iCheckCollisionRect(tutorialx, tutorialy, characterWidth, characterHeight, 250, 150, 60, 15)) {
        tutorialy = 165;
        velocityY = 0;
        tutorialjump = 0;
    }

    if (iCheckCollisionRect(tutorialx, tutorialy, characterWidth, characterHeight, 100, 0, 600, 80)) {
        tutorialy = 80;
        velocityY = 0;
        tutorialjump = 0;
    }

    if (tutorialy < 80) {
        tutorialy = 80;
        velocityY = 0;
        tutorialjump = 0;
    }

    if (tutorialjump) {
        tutorialjumpstate++;
        if (tutorialjumpstate > 10) {
            tutorialjumpstate = 1;
        }
    }
}

int tutorialpassedmusic[5]={0, 0, 0, 0, 0};
void handlestate() {
    if (stepIndex == 1 && tutorialx > 600) {
        stepIndex = 2;
        linestate = 0;
        delete[] tutorialStep;
        tutorialStep = new char[100];
    } else if (stepIndex == 2 && tutorialx < 140) {
        stepIndex = 3;
        linestate = 0;
        delete[] tutorialStep;
        tutorialStep = new char[100];
    } else if(stepIndex == 3 && tutorialy == 165 && tutorialx > 250 && tutorialx < 280){ 
        stepIndex = 4;
        linestate = 0;
        delete[] tutorialStep;
        tutorialStep = new char[100];
    }

    if (stepIndex == 1) {
        if(!tutorialpassedmusic[0]){
            Mix_PlayChannel(-1, gameTrack11, 0);
            tutorialpassedmusic[0]=1;
        }
        if (linestate < strlen(line1)) {
            tutorialStep[linestate] = line1[linestate];
            tutorialStep[linestate + 1] = '\0';
            linestate++;
        }
    } else if (stepIndex == 2) {
        if(!tutorialpassedmusic[1]){
            Mix_PlayChannel(-1, gameTrack11, 0);
            tutorialpassedmusic[1]=1;
        }
        if (linestate < strlen(line2)) {
            tutorialStep[linestate] = line2[linestate];
            tutorialStep[linestate + 1] = '\0';
            linestate++;
        }
    } else if (stepIndex == 3) {
        if(!tutorialpassedmusic[2]){
            Mix_PlayChannel(-1, gameTrack11, 0);
            tutorialpassedmusic[2]=1;
        }
        if (linestate < strlen(line3)) {
            tutorialStep[linestate] = line3[linestate];
            tutorialStep[linestate + 1] = '\0';
            linestate++;
        }
    } else if(stepIndex == 4){
        if(!tutorialpassedmusic[3]){
            Mix_PlayChannel(-1, gameTrack11, 0);
            tutorialpassedmusic[3]=1;
        }
        if(linestate < strlen(line4)){
            tutorialStep[linestate] = line4[linestate];
            tutorialStep[linestate + 1] = '\0';
            linestate++;
        }
    } else if (stepIndex == 5) {
        if(!tutorialpassedmusic[4]){
            Mix_PlayChannel(-1, gameTrack11, 0);
            tutorialpassedmusic[4]=1;
        }
        if (linestate < strlen(line5)) {
            tutorialStep[linestate] = line5[linestate];
            tutorialStep[linestate + 1] = '\0';
            linestate++;
        }else{
            page = 2;
            tutorialpassedmusic[0]=0;
            tutorialpassedmusic[1]=0;
            tutorialpassedmusic[2]=0;
            tutorialpassedmusic[3]=0;
            tutorialpassedmusic[4]=0;
        }
    }
}

void initializeTutorialShooting() {
    if(tutorialBulletX != nullptr) {
        delete[] tutorialBulletX;
    }
    if(tutorialBulletY != nullptr) {
        delete[] tutorialBulletY;
    }
    if(tutorialBulletDX != nullptr) {
        delete[] tutorialBulletDX;
    }
    if(tutorialBulletDY != nullptr) {
        delete[] tutorialBulletDY;
    }
    if(tutorialBulletState != nullptr) {
        delete[] tutorialBulletState;
    }
    if(tutorialBulletActive != nullptr) {
        delete[] tutorialBulletActive;
    }
    tutorialBulletX = new int[tutorialMaxBullets];
    tutorialBulletY = new int[tutorialMaxBullets];
    tutorialBulletDX = new int[tutorialMaxBullets];
    tutorialBulletDY = new int[tutorialMaxBullets];
    tutorialBulletState = new int[tutorialMaxBullets];
    tutorialBulletActive = new int[tutorialMaxBullets];

    for(int i = 0; i < tutorialMaxBullets; i++) {
        tutorialBulletX[i] = 0;
        tutorialBulletY[i] = 0;
        tutorialBulletDX[i] = 0;
        tutorialBulletDY[i] = 0;
        tutorialBulletState[i] = 1;
        tutorialBulletActive[i] = 0;
    }
}

void handletutorialshootstate() {
    if (isleftmousepressed()) {
        tutorialshoot = 1;
        tutorialshootstate++;
        if (tutorialshootstate > 4) {
            tutorialshootstate = 1;
        }
        if (tutorialBulletCounter < tutorialMaxBullets) {
            float dirX = iMouseX - (tutorialx + characterWidth / 2);
            float dirY = iMouseY - (tutorialy + characterHeight / 2);
            float length = sqrt(dirX * dirX + dirY * dirY);
            if (length != 0) {
                dirX /= length;
                dirY /= length;
            }
            float bulletSpeed = 20.0f;
            float offset = 30.0f;
            tutorialBulletX[tutorialBulletCounter] = tutorialx + characterWidth / 2 + dirX * offset;
            tutorialBulletY[tutorialBulletCounter] = tutorialy + characterHeight / 2 + dirY * offset;
            tutorialBulletDX[tutorialBulletCounter] = dirX * bulletSpeed;
            tutorialBulletDY[tutorialBulletCounter] = dirY * bulletSpeed;
            tutorialBulletState[tutorialBulletCounter] = 1;
            tutorialBulletActive[tutorialBulletCounter] = 1;
            tutorialBulletCounter++;
            Mix_PlayChannel(-1, gameTrack10, 0);
            if (tutorialBulletCounter >= tutorialMaxBullets) {
                tutorialBulletCounter = 0;
            }
            float angle1 = atan2(dirY, dirX);
            if (angle1 >= -M_PI / 2 && angle1 <= M_PI / 2) {
                tutorialleft = false;
                tutorialright = true;
            } else {
                tutorialleft = true;
                tutorialright = false;
            }
        }
    } else {
        tutorialshoot = 0;
        tutorialshootstate = 1;
    }

    for (int i = 0; i < tutorialMaxBullets; i++) {
        if (tutorialBulletActive[i]) {
            tutorialBulletX[i] += tutorialBulletDX[i];
            tutorialBulletY[i] += tutorialBulletDY[i];
            tutorialBulletState[i]++;
            if (tutorialBulletState[i] == 7) {
                tutorialBulletActive[i] = 0;
            }
            if (stepIndex == 4) {
                if (iCheckCollisionRect(
                        tutorialBulletX[i], tutorialBulletY[i], bulletWidth, bulletHeight,
                        130, 80, 50, 50)) { 
                    tutorialBulletActive[i] = 0;
                    stepIndex = 5; 
                    linestate = 0;
                    delete[] tutorialStep;
                    tutorialStep = new char[100];
                }
            }
        }
    }
}

void handletutorialanimation(){
    handletutorialjumpstate();
    handlestate();
    handletutorialflaganimation();
    handletutorialrunstate();
    handletutorialidlestate();
    handletutorialshootstate(); 
}

void tutorialstateleftmenu(){
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth *2/3, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    iSetColor(255, 255, 255);
    ishowmanualtext(100, 400, tutorialStep, 15); 
    iShowBMPResized(100, 50, "image\\tutorial_background.PNG", 600, 300);
    iShowBMPResized(250, 150, "image\\bottom.png", 60, 15);
    char flag[50];
    sprintf(flag, "image\\flag\\flag_%d.png", tutorialflagstate);
    iShowBMPResized(130, 80, flag, 50, 50);
    iShowBMPResized(620, 80, flag, 50, 50);
    char str[50]; 
    if(iIsKeyPressed('f')){
        sprintf(str, "image\\right\\Run__%d_.png", tutorialrunstate);
    } else if(iIsKeyPressed('s')){
        sprintf(str, "image\\left\\Run__%d_.png", tutorialrunstate);
    } else if(tutorialjump==1){
        if (tutorialleft == 1) {
            sprintf(str, "image\\left\\Jump__%d_.png", tutorialjumpstate);
        } else {
            sprintf(str, "image\\right\\Jump__%d_.png", tutorialjumpstate);
        }
    } else if (tutorialshoot == 1) {
        if (tutorialleft == 1) {
            sprintf(str, "image\\left\\Shoot__%d_.png", tutorialshootstate);
        } else {
            sprintf(str, "image\\right\\Shoot__%d_.png", tutorialshootstate);
        }
    } else {
        if(tutorialright){
            sprintf(str, "image\\right\\Idle__%d_.png", tutorialidlestate);
        } else{
            sprintf(str, "image\\left\\Idle__%d_.png", tutorialidlestate);
        }
    }
    iShowBMPResized(tutorialx, tutorialy, str, 55, 55);

    for (int i = 0; i < tutorialMaxBullets; i++) {
        if (tutorialBulletActive[i]) {
            float size = 30.0f;
            char bulletImage[50];
            sprintf(bulletImage, "image\\fire\\fire_%d.png", tutorialBulletState[i]);
            iShowBMPResized(tutorialBulletX[i], tutorialBulletY[i], bulletImage, size, size);
        }
    }
}
// tutorial state end..

// story line 1 (case 7)
int story1x=200, story1y=80;
int story2x=260, story2y=80;
int story3x=320, story3y=80;
int story4x=640, story4y=80;
int story1idlestate=1;
int storylineMonsterX = 120; 
int storylineMonsterY = 300;
int storylineMonsterSpeed = 5;
bool storylineMonsterActive = false;

int multipleHundred=0;
void handlestorystate(){
    if(storylineMonsterActive){
        if(multipleHundred % 10 == 0){
            int stateDivision = multipleHundred / 10;
            if(stateDivision < 3){
                musicState = 2;
            }
            else if(stateDivision >= 3 && stateDivision <= 4){
                musicState = 3;
            }
            else if(stateDivision > 4 && stateDivision <= 6){
                musicState = 4;
            }
            else if(stateDivision > 6 && stateDivision <= 9){
                musicState = 5;
            }
            else if(stateDivision > 9 && stateDivision <= 12){
                musicState = 6;
            }
            else if(stateDivision > 12 && stateDivision <= 16){
                musicState = 7;
            }
            else if(stateDivision > 16 && stateDivision <= 20){
                musicState = 8;
            }
            else if(stateDivision > 20 && stateDivision <= 22){
                musicState = 9;
                page = 3;
                storylineMonsterActive = false;
            }
            multipleHundred++;
        }
        else{
            multipleHundred++;
        }
    }    
}

void handlestory1idlestate(){
    story1idlestate++;
    if(story1idlestate>9){
        story1idlestate=1;
    }
}

int storyrunstate=1;
void handlestoryrunanimation(){
    if(musicState==4){
        storyrunstate++;
        if(storyrunstate>8){
            storyrunstate=1;
        }
        story1x+=8;
        story2x+=8;
        story3x+=8;
    }
}

bool notonstoryscreen(int storyx){
    if(storyx>650){
        return true;
    }
    return false;
}

void spawnStorylineMonster() {
    if (!storylineMonsterActive) {
        storylineMonsterX = 120;
        storylineMonsterY = 300; 
        storylineMonsterActive = true;
    }
    if (storylineMonsterActive && storylineMonsterY > 250) {
        storylineMonsterY -= storylineMonsterSpeed;
    }
}

char EdgeofExtinction[100]="Thus Humans being attacked by the monsters were on the";
char EdgeofExtinction2[100]="Edge of Extinction";

char* newdisplay1 = new char[100];
char* newdisplay2 = new char[100];

int edgeOfExtinctionIndex = 0;
int edgeOfExtinction2Index = 0;
char displayEdgeofExtinction[100] = "";
char displayEdgeofExtinction2[100] = "";

// Function to handle Edge of Extinction animation
void handleEdgeOfExtinctionAnimation(){
    if(musicState==7){
        if(edgeOfExtinctionIndex < strlen(EdgeofExtinction)){
            displayEdgeofExtinction[edgeOfExtinctionIndex] = EdgeofExtinction[edgeOfExtinctionIndex];
            displayEdgeofExtinction[edgeOfExtinctionIndex + 1] = '\0';
            edgeOfExtinctionIndex++;
        }
    }
    if(musicState==8){
        if(edgeOfExtinction2Index < strlen(EdgeofExtinction2)){
            displayEdgeofExtinction2[edgeOfExtinction2Index] = EdgeofExtinction2[edgeOfExtinction2Index];
            displayEdgeofExtinction2[edgeOfExtinction2Index + 1] = '\0';
            edgeOfExtinction2Index++;
        }
    }
}

void handlestoryline1animation(){
    handlestoryrunanimation();
    handlestory1idlestate();
    handleNameAnimation();
    spawnStorylineMonster();
    handleEdgeOfExtinctionAnimation();
}

void storyline2(){
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth *2/3, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    iSetColor(255, 255, 255);
    ishowheadingtext(100, 350, displayEdgeofExtinction, 18, 400);
    ishowheadingtext(250, 300, displayEdgeofExtinction2, 22, 400);
}

void storyline1(){
    if(musicState>=7){
        storyline2();
        return;
    }
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth *2/3, iScreenHeight);
    char name[50];

    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    iShowBMPResized(100, 50, "image\\tutorial_background.PNG", 600, 300);

    char char1[50];
    if(musicState==3){
        sprintf(char1, "image\\char1_left\\Idle_%d.png", story1idlestate);
        iShowBMPResized(story1x, story1y+65, "exclamation.PNG", 30, 30);
    } else if(musicState==4 ){
        sprintf(char1, "image\\char1\\Run_%d.png", storyrunstate);
        iShowBMPResized(story1x, story1y+65, "exclamation.PNG", 30, 30);
    }else{
        sprintf(char1, "image\\char1\\Idle_%d.png", story1idlestate);
    }
    iShowBMPResized(story1x, story1y, char1, 60, 60);

    char char2[50];
    if(musicState==3){
        sprintf(char2, "image\\char2_left\\Idle__%03d.png", story1idlestate);
    }else if(musicState==4){
        sprintf(char2, "image\\char2\\Run__%03d.png", storyrunstate);
    }else{
        sprintf(char2, "image\\char2\\Idle__%03d.png", story1idlestate);
    }
    iShowBMPResized(story2x, story2y, char2, 35, 60);

    char char3[50];
    if(musicState==3){
        sprintf(char3, "image\\char3_left\\Idle__%03d.png", story1idlestate);
    }else if(musicState==4){
        sprintf(char3, "image\\char3\\Run__%03d.png", storyrunstate);
    }else{
        sprintf(char3, "image\\char3\\Idle__%03d.png", story1idlestate);
    }
    iShowBMPResized(story3x, story3y, char3, 30, 60);

    char char4[50];
    sprintf(char4, "image\\left\\Idle__%d_.png", menuidlestate);
    if(musicState==6){
        iShowBMPResized(story4x, story4y+65, "exclamation.PNG", 30, 30);
    }
    iShowBMPResized(story4x, story4y, char4, 60, 60);

    if(storylineMonsterActive){
        iShowBMPResized(storylineMonsterX, storylineMonsterY, "image\\monster\\blink_1.png", 40, 40);
    }
}
// story line end..

// level options start (case 3)
int boxwidth = 140;
int boxheight = 60;
int spacing = (800 - 3 * boxwidth) / 4;

void drawLeftLevelOptions(){
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth *2/3, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    // level 1
    iSetColor(255, 255, 255);
    iFilledRectangle(spacing, 330, boxwidth, boxheight);
    if (current_level==1 && iMouseX >= spacing && iMouseX <= spacing + boxwidth && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
        iFilledRectangle(spacing - 5, 325, boxwidth + 10, boxheight + 10);
        boldness = 700;
    } else {
        boldness = 300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(spacing + boxwidth / 2 - 40, 350, "Level 1", 20, boldness);
    // level 2
    iSetColor(255, 255, 255);
    iFilledRectangle(spacing + boxwidth + spacing, 330, boxwidth, boxheight);
    if (current_level==2 && iMouseX >= spacing + boxwidth + spacing && iMouseX <= spacing + 2 * boxwidth + spacing && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
        iFilledRectangle(spacing + boxwidth + spacing - 5, 325, boxwidth + 10, boxheight + 10);
        boldness = 700;
    } else {
        boldness = 300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(spacing + boxwidth + spacing + boxwidth / 2 - 40, 350, "Level 2", 20, boldness);
    // level 3
    iSetColor(255, 255, 255);
    iFilledRectangle(spacing + 2 * (boxwidth + spacing), 330, boxwidth, boxheight);
    if (current_level==3 && iMouseX >= spacing + 2 * (boxwidth + spacing) && iMouseX <= spacing + 3 * boxwidth + 2 * spacing && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
        iFilledRectangle(spacing + 2 * (boxwidth + spacing) - 5, 325, boxwidth + 10, boxheight + 10);
        boldness = 700;
    } else {
        boldness = 300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(spacing + 2 * (boxwidth + spacing) + boxwidth / 2 - 40, 350, "Level 3", 20, boldness);
    iSetColor(255, 255, 255);
    int monster_remaining=remainingMonsters + remainingMonsters2 + remainingMonsters3;
    char monsterkilled[50];
    sprintf(monsterkilled, "Monsters killed: %03d/100", 100 - monster_remaining);
    ishowheadingtext(100, 50, monsterkilled, 20, 400);
    char monsterremaining[50];
    sprintf(monsterremaining, "Monsters remaining: %03d/100", monster_remaining);
    ishowheadingtext(100, 100, monsterremaining, 20, 400);
    char bulletused[50];
    sprintf(bulletused, "Bullets used: %03d/200", bulletcounter);
    ishowheadingtext(100, 150, bulletused, 20, 400);
    char liferemaining[50];
    sprintf(liferemaining, "Life remaining: %02d/5", life);
    ishowheadingtext(100, 200, liferemaining, 20, 400);
    char currentlevel[50];
    sprintf(currentlevel, "Current level: %02d/3", current_level);
    ishowheadingtext(100, 250, currentlevel, 20, 400);
}
// level options end

// game over state (case 5)

char gameovermessage[100]="Sorry to disappoint you! Next time we beat them for sure!";
int length2 = strlen(gameovermessage);
char* displaymessage = new char[100];
int boldness3;
int gameoverstate=0;
void handleGameOverAnimation(){
    if(gameoverstate<length2){
        displaymessage[gameoverstate] = gameovermessage[gameoverstate];
        displaymessage[gameoverstate+1] = '\0';
        gameoverstate++;
    }
}

void Gameoverpage(){
    iClear();
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    if(menuidle){
        char str[23];
        sprintf(str, "image\\right\\Idle__%d_.png", menuidlestate);
        iShowBMPResized(100, 100, str, 200, 200);
    }
    iSetColor(255, 255, 255); 
    ishowheadingtext(100, 350, displaymessage, 20, 300);
    // right part
    iSetColor(0, 9, 0);
    iFilledRectangle(iScreenWidth*2/3, 0, iScreenWidth / 3, iScreenHeight);
    for(int i=0; i<40; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3+i*10, 0, iScreenWidth*2/3+i*10, iScreenHeight);
    }
    for(int i=0; i<60; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3, i*10, iScreenWidth, i*10);
    }
    iSetColor(255, 255, 255);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 100, "Performance:", 20, 400);
    int monster_remaining=remainingMonsters + remainingMonsters2 + remainingMonsters3;
    char monsterkilled[50];
    sprintf(monsterkilled, "Monsters killed: %03d/100", 100 - monster_remaining);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 150, monsterkilled, 20, 400);
    char monsterremaining[50];
    sprintf(monsterremaining, "Monsters remaining: %03d/100", monster_remaining);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 200, monsterremaining, 20, 400);
    char bulletused[50];
    sprintf(bulletused, "Bullets used: %03d/200", bulletcounter);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 250, bulletused, 20, 400);
    char liferemaining[50];
    sprintf(liferemaining, "Life remaining: %02d/5", life);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 300, liferemaining, 20, 400);
    char currentlevel[50];
    sprintf(currentlevel, "Current level: %02d/3", current_level);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 350, currentlevel, 20, 400);
    iSetColor(255, 255, 255);
    iFilledRectangle(iScreenWidth / 2 + 310, iScreenHeight - 450, 150, 50);
    if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 450 && iMouseY<=iScreenHeight - 400){
        iFilledRectangle(iScreenWidth / 2 + 305, iScreenHeight - 455, 160, 60);
        boldness3=700;
        if(leftMouseButtonPressed){
            resetGame();
        }
    }else{
        boldness3=300;
    }
    iSetColor(0, 0, 0);
    ishowheadingtext(iScreenWidth / 2 + 323, iScreenHeight - 435, "Try Again", 20, boldness3);
}

// game over end

// game finished state (case 6)
char gamesuccessmessage[100]="Congratulations! You have saved everyone from those monsters!";
int length3 = strlen(gamesuccessmessage);
char* displaymessage2 = new char[100];
int boldness4=400;
int gamesuccessstate=0;
void handleGameSuccessAnimation(){
    if(gamesuccessstate<length3){
        displaymessage2[gamesuccessstate] = gamesuccessmessage[gamesuccessstate];
        displaymessage2[gamesuccessstate+1] = '\0';
        gamesuccessstate++;
    }
}

char enter_name[100]="";
int name_index_counter=0;
char* final_name = new char[100];
int takenameinput=0;
int inputfinished=0;

void StoreData() {
    int monster_remaining = remainingMonsters + remainingMonsters2 + remainingMonsters3;
    int score = 200-bulletcounter-monster_remaining*2+life*100;
    if(score<0){
        score=0;
    }
    if(life<=0){
        life=0;
    }
    FILE* file1 = fopen("game_data.txt", "a"); 
    fprintf(file1, "Name: %s\n", final_name);
    fprintf(file1, "Bullets Used: %d\n", bulletcounter);
    fprintf(file1, "Monsters Killed: %d\n", 100 - monster_remaining);
    fprintf(file1, "Life Remaining: %d\n", life);
    fprintf(file1, "Score: %d\n", score);
    fprintf(file1, "------------------------\n");
    fclose(file1);
}

void Congratulationspage(){
    iClear();
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth, iScreenHeight);
    char name[50];
    sprintf(name, "image\\name\\name_%d.png", namestate);
    iShowBMPResized(50, iScreenHeight-150, name, 612, 90);
    if(menuidle){
        char str[23];
        sprintf(str, "image\\right\\Idle__%d_.png", menuidlestate);
        iShowBMPResized(100, 100, str, 200, 200);
    }
    iSetColor(255, 255, 255); 
    ishowheadingtext(50, 350, displaymessage2, 20, 300);
    // right part
    iSetColor(0, 9, 0);
    iFilledRectangle(iScreenWidth*2/3, 0, iScreenWidth / 3, iScreenHeight);
    for(int i=0; i<40; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3+i*10, 0, iScreenWidth*2/3+i*10, iScreenHeight);
    }
    for(int i=0; i<60; i++){
        iSetColor(24, 24, 24); 
        iLine(iScreenWidth*2/3, i*10, iScreenWidth, i*10);
    }
    iSetColor(255, 255, 255);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 100, "Performance:", 20, 400);
    int monster_remaining=remainingMonsters + remainingMonsters2 + remainingMonsters3;
    char monsterkilled[50];
    sprintf(monsterkilled, "Monsters killed: %03d/100", 100 - monster_remaining);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 150, monsterkilled, 20, 400);
    char monsterremaining[50];
    sprintf(monsterremaining, "Monsters remaining: %03d/100", monster_remaining);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 200, monsterremaining, 20, 400);
    char bulletused[50];
    sprintf(bulletused, "Bullets used: %03d/200", bulletcounter);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 250, bulletused, 20, 400);
    char liferemaining[50];
    sprintf(liferemaining, "Life remaining: %02d/5", life);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 300, liferemaining, 20, 400);
    char currentlevel[50];
    sprintf(currentlevel, "Current level: %02d/3", current_level);
    ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 350, currentlevel, 20, 400);
    iSetColor(255, 255, 255);
    iFilledRectangle(iScreenWidth / 2 + 250, iScreenHeight - 450, 270, 50);
    if(iMouseX>=iScreenWidth / 2 + 250 && iMouseX<=iScreenWidth / 2 + 520 && iMouseY>=iScreenHeight - 450 && iMouseY<=iScreenHeight - 400){
        if(leftMouseButtonPressed){
            takenameinput=1;
        }
    }
    if(takenameinput==1){
        iFilledRectangle(iScreenWidth / 2 + 245, iScreenHeight - 455, 280, 60);
        iSetColor(0, 0, 0);
        ishowheadingtext(iScreenWidth / 2 + 255, iScreenHeight - 435, enter_name, 20, boldness4);
    }
        ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 500, "Enter you name above", 12, 400);
        ishowheadingtext(iScreenWidth / 2 + 250, iScreenHeight - 530, "And press enter to continue", 12, 400);
}
// game finished end

// leaderboard page started
#define MAX_PLAYERS 100

struct PlayerData {
    char name[100];
    int bulletUsed;
    int monsterKilled;
    int lifeRemaining;
    int score;
};

PlayerData leaderboard[MAX_PLAYERS];
int playerCount = 0;

void sortLeaderboard() {
    for (int i = 0; i < playerCount; i++) {
        for (int j = i + 1; j < playerCount; j++) {
            if (leaderboard[i].score < leaderboard[j].score) {
                PlayerData temp = leaderboard[i];
                leaderboard[i] = leaderboard[j];
                leaderboard[j] = temp;
            }
        }
    }
}

void showData() {
    FILE* file2 = fopen("game_data.txt", "r");
    playerCount = 0;
    char line[256];
    while (fgets(line, sizeof(line), file2)) {
        if (strncmp(line, "Name:", 5) == 0 && playerCount < MAX_PLAYERS) {
            strcpy(leaderboard[playerCount].name, line + 6);
            leaderboard[playerCount].name[strcspn(leaderboard[playerCount].name, "\n")] = '\0';
            fgets(line, sizeof(line), file2);
            sscanf(line, "Bullets Used: %d", &leaderboard[playerCount].bulletUsed);
            fgets(line, sizeof(line), file2);
            sscanf(line, "Monsters Killed: %d", &leaderboard[playerCount].monsterKilled);
            fgets(line, sizeof(line), file2);
            sscanf(line, "Life Remaining: %d", &leaderboard[playerCount].lifeRemaining);
            fgets(line, sizeof(line), file2);
            sscanf(line, "Score: %d", &leaderboard[playerCount].score);
            fgets(line, sizeof(line), file2);
            playerCount++;
        }
    }
    fclose(file2);
    sortLeaderboard();
}

void leaderboardPage(){
    iClear();
    iSetColor(0, 10, 0);
    iFilledRectangle(0, 0, iScreenWidth*2/3, iScreenHeight);
    menubarrightside();
    int startY = iScreenHeight - 100;
    iSetColor(255, 255, 255);
    showData();
    
    // Column names
    ishowheadingtext(50, startY, "Name", 18, 400);
    ishowheadingtext(180, startY, "Used Bullets", 18, 400);
    ishowheadingtext(330, startY, "Killed Monsters", 18, 400);
    ishowheadingtext(500, startY, "Remaining Life", 18, 400);
    ishowheadingtext(670, startY, "Score", 18, 400);

    // show data
    for (int i = 0; i < playerCount; i++) {
        int rowY = startY - (i + 1) * 30;
        ishowheadingtext(50, rowY, leaderboard[i].name, 18, 400);

        char displayStr[256];
        sprintf(displayStr, "%03d", leaderboard[i].bulletUsed);
        ishowheadingtext(180+40, rowY, displayStr, 18, 400);

        sprintf(displayStr, "%03d", leaderboard[i].monsterKilled);
        ishowheadingtext(330+40, rowY, displayStr, 18, 400);

        sprintf(displayStr, "%03d", leaderboard[i].lifeRemaining);
        ishowheadingtext(500+40, rowY, displayStr, 18, 400);

        sprintf(displayStr, "%03d", leaderboard[i].score);
        ishowheadingtext(670+10, rowY, displayStr, 18, 400);
    }
}

// leaderboard page end

// game state started

bool onPlatform2(){
    if(page==1){
        for (int i = 0; i < 9; i++) {
            if ((x + characterWidth > rects[i][0]) && (x < rects[i][0] + rects[i][2]) &&(y <= rects[i][1] + rects[i][3]) &&(y >= rects[i][1])){
                return true;
            }
        }
        return false;
    }else if(page == 8){
        for (int i = 0; i < 9; i++) {
            if ((x + characterWidth > rects2[i][0]) && (x < rects2[i][0] + rects2[i][2]) &&(y <= rects2[i][1] + rects2[i][3]) &&(y >= rects2[i][1])){
                return true;
            }
        }
        return false;
    }else if(page == 9){
        for (int i = 0; i < 11; i++) {
            if ((x + characterWidth > rects3[i][0]) && (x < rects3[i][0] + rects3[i][2]) &&(y <= rects3[i][1] + rects3[i][3]) &&(y >= rects3[i][1])){
                return true;
            }
        }
        return false;
    }
}

bool onScreen(){
    if (y <= 0 || y >= iScreenHeight || x <= 0 || x >= iScreenWidth) {
        return false;
    }
    return true;
}

void handledead(){
    if(dead){
        deadcounter++;
        if(deadcounter>10){
            deadcounter=1;
            life--;
            Mix_PlayChannel(-1, gameTrack7, 0);
            dead = 0;
            deadanimationfinished=1;
        }
    }
    if(deadanimationfinished && onPlatform2() || deadanimationfinished && !onScreen()){
        gameactive=0;
        if(life>0){
            page=3;
        }else{
            page=5;
            Mix_PlayChannel(-1, gameTrack3, 0);
        }
        endGame();
        menuactive = 1;
    }
}

int shopcounter=1;
void handleshop(){
    shopcounter++;
    if(shopcounter > 6){
        shopcounter = 1;
    }
}

void handleidlestate() {
    if (idle || menuidle) {
        idlestate++;
        if (idlestate > 10) {
            idlestate = 1;
        }
    }
}

void handlerunstate() {
    if (run == 1) {
        runstate++;
        if (runstate > 8) {
            runstate = 1;
        }
    }
}

void handlejumpstate() {
    if (jump == 1) {
        jumpstate++;
        if (jumpstate > 10) {
            jumpstate = 1;
        }
    }
}

void handleslidestate(){
    if(slide==1){
        slidestate++;
        if(slidestate>10){
            slidestate=1;
        }
    }
}

void handleshootstate(){
    shoot = isleftmousepressed();
    if(shoot && (page==1 || page==8 || page==9)){
        shootstate++;
        if(shootstate > 4){
            shootstate = 1;
        }
        if(bulletcounter < maxbullets){
            float dirX = iMouseX - (x + characterWidth / 2);
            float dirY = iMouseY - (y + characterHeight / 2);
            float length = sqrt(dirX * dirX + dirY * dirY);
            if(length != 0){
                dirX /= length;
                dirY /= length;
            }
            float bulletSpeed = 20.0f; 
            float offset = 30.0f;
            bulletx[bulletcounter] = x + characterWidth / 2 + dirX * offset;
            bullety[bulletcounter] = y + characterHeight / 2 + dirY * offset;
            bulletdx[bulletcounter] = dirX * bulletSpeed;
            bulletdy[bulletcounter] = dirY * bulletSpeed;
            bulletstate[bulletcounter] = 1;
            bulletactive[bulletcounter] = 1;
            bulletcounter++;
            Mix_PlayChannel(-1, gameTrack10, 0);
            if(bulletcounter >= maxbullets){
                bulletcounter = 0; 
            }
            float angle1 = atan2(dirY, dirX); 
            if(angle1 >= -M_PI/2 && angle1 <= M_PI/2){
                left = false;
                right = true;
            }
            else{
                left = true;
                right = false;
            }
        }
    }
}

void updatebullet(){
    if(page==1){
        for(int i = 0; i < maxbullets; i++){
        if(bulletactive[i]){
            bulletx[i] += bulletdx[i];
            bullety[i] += bulletdy[i];
            bulletstate[i]++;

            if(bulletstate[i] == 7){
                bulletactive[i] = 0;
            }
            
            for(int j = 0; j < NUM_MONSTERS; j++){
                if(monsteractive[j] && bulletactive[i]){
                    if(iCheckCollisionRect(
                        bulletx[i], bullety[i], bulletWidth, bulletHeight,
                        monsterX[j], monsterY[j], monsterWidth, monsterHeight)){
                        monsteractive[j] = 0;   
                        monsterDX[j] = 0;
                        monsterDY[j] = 0;
                        monsterX[j] = 0;
                        monsterY[j] = 0;  
                        remainingMonsters--;
                        Mix_PlayChannel(-1, gameTrack8, 0);
                        break; 
                    }
                }
            }
        }
    }
    }
}

void updatebulletlevel2(){
    if(page==8){
            for(int i = 0; i < maxbullets; i++){
        if(bulletactive[i]){
            bulletx[i] += bulletdx[i];
            bullety[i] += bulletdy[i];
            bulletstate[i]++;

            if(bulletstate[i] == 7){
                bulletactive[i] = 0;
            }
            
            for(int j = 0; j < NUM_MONSTERS2; j++){
                if(monster2active[j] && bulletactive[i]){
                    if(iCheckCollisionRect(
                        bulletx[i], bullety[i], bulletWidth, bulletHeight,
                        monster2X[j], monster2Y[j], monsterWidth, monsterHeight)){
                        monster2active[j] = 0;   
                        monster2DX[j] = 0;
                        monster2DY[j] = 0;
                        monster2X[j] = 0;
                        monster2Y[j] = 0;  
                        remainingMonsters2--;
                        Mix_PlayChannel(-1, gameTrack8, 0);
                        break; 
                    }
                }
            }
        }
    }
    }
}

void updatebulletlevel3(){
    if(page==9){
            for(int i = 0; i < maxbullets; i++){
        if(bulletactive[i]){
            bulletx[i] += bulletdx[i];
            bullety[i] += bulletdy[i];
            bulletstate[i]++;

            if(bulletstate[i] == 7){
                bulletactive[i] = 0;
            }
            
            for(int j = 0; j < NUM_MONSTERS3; j++){
                if(monster3active[j] && bulletactive[i]){
                    if(iCheckCollisionRect(
                        bulletx[i], bullety[i], bulletWidth, bulletHeight,
                        monster3X[j], monster3Y[j], monsterWidth, monsterHeight)){
                        monster3active[j] = 0;   
                        monster3DX[j] = 0;
                        monster3DY[j] = 0;
                        monster3X[j] = 0;
                        monster3Y[j] = 0;  
                        remainingMonsters3--;
                        Mix_PlayChannel(-1, gameTrack8, 0);
                        break; 
                    }
                }
            }
        }
    }
    }
}

void bulletfunctions(){
    if(page==1){
        updatebullet();
    }else if(page==8){
        updatebulletlevel2();
    }else if(page==9){
        updatebulletlevel3();
    }
}

int platformcounter=1;
void handleplatform(){
    platformcounter++;
    if(platformcounter==5){
        platformcounter=1;
    }
}

void tensecondtimer(){
    handledead();
    if(death){
        handleshop();
        handleidlestate();
        handlerunstate();
        handlejumpstate();
        handleslidestate();
        handleshootstate();
        if(page==1){
            updateMonsters();
        }else if(page == 8){
            updateMonstersLevel2();
        }else if(page == 9){
            updateMonstersLevel3();
        }
    }
}

void drawline() {
    float arrowAngle = atan2(iMouseY - (y + 25), iMouseX - (x + 25));
    float arrowStartX = x + 25 + cos(arrowAngle) * 40.0;
    float arrowStartY = y + 25 + sin(arrowAngle) * 40.0;
    float arrowX = arrowStartX + cos(arrowAngle) * 30.0;
    float arrowY = arrowStartY + sin(arrowAngle) * 30.0;
    iSetColor(255, 255, 255);
    iLine(arrowStartX, arrowStartY, arrowX, arrowY);
    float arrowHeadAngle = M_PI / 6; 
    float arrowLeftX = arrowX - 10 * cos(arrowAngle - arrowHeadAngle);
    float arrowLeftY = arrowY - 10 * sin(arrowAngle - arrowHeadAngle);
    float arrowRightX = arrowX - 10 * cos(arrowAngle + arrowHeadAngle);
    float arrowRightY = arrowY - 10 * sin(arrowAngle + arrowHeadAngle);
    iLine(arrowX, arrowY, arrowLeftX, arrowLeftY);
    iLine(arrowX, arrowY, arrowRightX, arrowRightY);
}

void drawplatform(int cx, int cy, int platform) {
    iShowImage(cx, cy, &platformImages[platform-1]);
}

void iDraw() {
    iClear();
    switch(page){
        case 10: { // leaderboard...
            iClear();
            leaderboardPage();
            break;
        }
        case 7: { // storyline
            storyline1();
            menubarrightside();
            break;
        } // congratulations
        case 6: {
            Congratulationspage();
            break;
        } // game over
        case 5: {
            iClear();
            Gameoverpage();
            break;
        }
        case 4: { // tutorial state
            iClear();
            tutorialstateleftmenu();
            menubarrightside();
            break;
        }  
        case 3: { // level options
            iClear();
            drawLeftLevelOptions();
            menubarrightside();
            break;
        }
        case 2: { // menu
            iClear();
            menubarleftside();
            menubarrightside();
            break;
        }
        case 1: { // level 1
            iClear();
            
            iShowImage(0, 0, &backgroundImg);
            iShowImage(iScreenWidth - 190, 75, &shopImages[shopcounter - 1]);
            //draw platform
            for(int i=0; i<9; i++){
                drawplatform(rects[i][0], rects[i][1], platformcounter);
            }

            // "Life remaining: "
            int textX = iScreenWidth - 200;
            int textY = iScreenHeight - 20;
            iText(textX, textY-7, "Life remaining:");

            // Draw life
            int rectWidth = 10;
            int rectHeight = 20;
            int rectX = textX + 120;
            int rectY = textY - 10;

            for (int i = 0; i < life; i++) {
                iFilledRectangle(rectX + i * (rectWidth + 5), rectY, rectWidth, rectHeight);
            }

            // Draw monsters
            for (int i = 0; i < NUM_MONSTERS; i++) {
                if (monsteractive[i]) {
                    iShowImage(monsterX[i], monsterY[i], &monsterimg);
                }
            }

            if (death) {
                if (idle == 1) {
                    char str[23];
                    if(left==1 && shoot==0){
                        sprintf(str, "image\\left\\Idle__%d_.png", idlestate);
                    }else if(right==1 && shoot==0){
                        sprintf(str, "image\\right\\Idle__%d_.png", idlestate);
                    }else if(left==1 && shoot==1){
                        sprintf(str, "image\\left\\Shoot__%d_.png", shootstate);
                    }else if(right==1 && shoot==1){
                        sprintf(str, "image\\right\\Shoot__%d_.png", shootstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (run == 1) {
                    char str[30];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Run__%d_.png", runstate);
                    } else {
                        sprintf(str, "image\\right\\Run__%d_.png", runstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (jump == 1) {
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Jump__%d_.png", jumpstate);
                    } else {
                        sprintf(str, "image\\right\\Jump__%d_.png", jumpstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if(slide==1){
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Slide__%d_.png", slidestate);
                    } else {
                        sprintf(str, "image\\right\\Slide__%d_.png", slidestate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                }
            }
            
            if(dead==1){
                char str[23];
                if(left==1){
                    sprintf(str, "image\\left\\Dead__%d_.png", deadcounter);
                }else{
                    sprintf(str, "image\\right\\Dead__%d_.png", deadcounter);
                }
                iShowBMPResized(x, y, str, characterWidth, characterHeight);
            }
            if(deadanimationfinished==1 && !onPlatform2()){
                if(left==1){
                    iShowBMPResized(x, y, "image\\left\\Dead__10_.png", characterWidth, characterHeight);
                }else{
                    iShowBMPResized(x, y, "image\\right\\Dead__10_.png", characterWidth, characterHeight);
                }
            }

            for(int i = 0; i < maxbullets; i++){ 
                if(bulletactive[i]){
                    float angle = atan2(bulletdy[i], bulletdx[i]) * (180.0 / M_PI);
                    float pivotX = bulletx[i] + 10/2;
                    float pivotY = bullety[i] + 10/2; 
                    float size = 30.0f; 
                    char str2[23];
                    sprintf(str2, "image\\fire\\fire_%d.png", bulletstate[i]);
                    iShowBMPResized(bulletx[i], bullety[i], str2, size, size);
                }
            }
            drawline();
    
            
            break;
        }
        case 8: { // level 2
            iClear();
            iShowImage(0, 0, &backgroundImg);
            iShowImage(iScreenWidth - 190, 75, &shopImages[shopcounter - 1]);
            //draw platform
            for(int i=0; i<9; i++){
                drawplatform(rects2[i][0], rects2[i][1], platformcounter);
            }

            // "Life remaining: "
            int textX = iScreenWidth - 200;
            int textY = iScreenHeight - 20;
            iText(textX, textY-7, "Life remaining:");

            // Draw life
            int rectWidth = 10;
            int rectHeight = 20;
            int rectX = textX + 120;
            int rectY = textY - 10;
            for (int i = 0; i < life; i++) {
                iFilledRectangle(rectX + i * (rectWidth + 5), rectY, rectWidth, rectHeight);
            }

            // Draw monsters
            for (int i = 0; i < NUM_MONSTERS2; i++) {
                if (monster2active[i]) {
                    iShowImage(monster2X[i], monster2Y[i], &monsterimg);
                }
            }

            if (death) {
                if (idle == 1) {
                    char str[23];
                    if(left==1 && shoot==0){
                        sprintf(str, "image\\left\\Idle__%d_.png", idlestate);
                    }else if(right==1 && shoot==0){
                        sprintf(str, "image\\right\\Idle__%d_.png", idlestate);
                    }else if(left==1 && shoot==1){
                        sprintf(str, "image\\left\\Shoot__%d_.png", shootstate);
                    }else if(right==1 && shoot==1){
                        sprintf(str, "image\\right\\Shoot__%d_.png", shootstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (run == 1) {
                    char str[30];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Run__%d_.png", runstate);
                    } else {
                        sprintf(str, "image\\right\\Run__%d_.png", runstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (jump == 1) {
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Jump__%d_.png", jumpstate);
                    } else {
                        sprintf(str, "image\\right\\Jump__%d_.png", jumpstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if(slide==1){
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Slide__%d_.png", slidestate);
                    } else {
                        sprintf(str, "image\\right\\Slide__%d_.png", slidestate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                }
            }
            
            if(dead==1){
                char str[23];
                if(left==1){
                    sprintf(str, "image\\left\\Dead__%d_.png", deadcounter);
                }else{
                    sprintf(str, "image\\right\\Dead__%d_.png", deadcounter);
                }
                iShowBMPResized(x, y, str, characterWidth, characterHeight);
            }
            if(deadanimationfinished==1 && !onPlatform2()){
                if(left==1){
                    iShowBMPResized(x, y, "image\\left\\Dead__10_.png", characterWidth, characterHeight);
                }else{
                    iShowBMPResized(x, y, "image\\right\\Dead__10_.png", characterWidth, characterHeight);
                }
            }

            for(int i = 0; i < maxbullets; i++){ 
                if(bulletactive[i]){
                    float angle = atan2(bulletdy[i], bulletdx[i]) * (180.0 / M_PI);
                    float pivotX = bulletx[i] + 10/2;
                    float pivotY = bullety[i] + 10/2; 
                    float size = 30.0f; 
                    char str2[23];
                    sprintf(str2, "image\\fire\\fire_%d.png", bulletstate[i]);
                    iShowBMPResized(bulletx[i], bullety[i], str2, size, size);
                }
            }
            drawline();
            break;
        }
        case 9: {// level 3
            iClear();
            iShowImage(0, 0, &backgroundImg);
            iShowImage(iScreenWidth - 190, 75, &shopImages[shopcounter - 1]);
            //draw platform
            for(int i=0; i<11; i++){
                drawplatform(rects3[i][0], rects3[i][1], platformcounter);
            }
            // "Life remaining: "
            int textX = iScreenWidth - 200;
            int textY = iScreenHeight - 20;
            iText(textX, textY-7, "Life remaining:");

            // Draw life
            int rectWidth = 10;
            int rectHeight = 20;
            int rectX = textX + 120;
            int rectY = textY - 10;
            for (int i = 0; i < life; i++) {
                iFilledRectangle(rectX + i * (rectWidth + 5), rectY, rectWidth, rectHeight);
            }

            // Draw monsters
            for (int i = 0; i < NUM_MONSTERS3; i++) {
                if (monster3active[i]) {
                    iShowImage(monster3X[i], monster3Y[i], &monsterimg);
                }
            }

            if (death) {
                if (idle == 1) {
                    char str[23];
                    if(left==1 && shoot==0){
                        sprintf(str, "image\\left\\Idle__%d_.png", idlestate);
                    }else if(right==1 && shoot==0){
                        sprintf(str, "image\\right\\Idle__%d_.png", idlestate);
                    }else if(left==1 && shoot==1){
                        sprintf(str, "image\\left\\Shoot__%d_.png", shootstate);
                    }else if(right==1 && shoot==1){
                        sprintf(str, "image\\right\\Shoot__%d_.png", shootstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (run == 1) {
                    char str[30];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Run__%d_.png", runstate);
                    } else {
                        sprintf(str, "image\\right\\Run__%d_.png", runstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if (jump == 1) {
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Jump__%d_.png", jumpstate);
                    } else {
                        sprintf(str, "image\\right\\Jump__%d_.png", jumpstate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                } else if(slide==1){
                    char str[23];
                    if (left == 1) {
                        sprintf(str, "image\\left\\Slide__%d_.png", slidestate);
                    } else {
                        sprintf(str, "image\\right\\Slide__%d_.png", slidestate);
                    }
                    iShowBMPResized(x, y, str, characterWidth, characterHeight);
                }
            }
            
            if(dead==1){
                char str[23];
                if(left==1){
                    sprintf(str, "image\\left\\Dead__%d_.png", deadcounter);
                }else{
                    sprintf(str, "image\\right\\Dead__%d_.png", deadcounter);
                }
                iShowBMPResized(x, y, str, characterWidth, characterHeight);
            }
            if(deadanimationfinished==1 && !onPlatform2()){
                if(left==1){
                    iShowBMPResized(x, y, "image\\left\\Dead__10_.png", characterWidth, characterHeight);
                }else{
                    iShowBMPResized(x, y, "image\\right\\Dead__10_.png", characterWidth, characterHeight);
                }
            }

            for(int i = 0; i < maxbullets; i++){ 
                if(bulletactive[i]){
                    float angle = atan2(bulletdy[i], bulletdx[i]) * (180.0 / M_PI);
                    float pivotX = bulletx[i] + 10/2;
                    float pivotY = bullety[i] + 10/2; 
                    float size = 30.0f; 
                    char str2[23];
                    sprintf(str2, "image\\fire\\fire_%d.png", bulletstate[i]);
                    iShowBMPResized(bulletx[i], bullety[i], str2, size, size);
                }
            }
            drawline();
            break;
        }
    }
}

void iMouseMove(int mx, int my) {
}

void iMouse(int button, int state, int mx, int my) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            leftMouseButtonPressed = true;
        } else if (state == GLUT_UP) {
            leftMouseButtonPressed = false;
        }
    } else if (button == GLUT_RIGHT_BUTTON) {
        if (state == GLUT_DOWN) {
            rightMouseButtonPressed = true;
        } else if (state == GLUT_UP) {
            rightMouseButtonPressed = false;
        }
    }
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if(menuactive==1){
            if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 220 && iMouseY<=iScreenHeight - 170){
                page = 4;
                initializeTutorialShooting();
                Mix_PlayChannel(-1, gameTrack1, 0);
            }
            if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 360 && iMouseY<=iScreenHeight - 310){
                page = 10;
                Mix_PlayChannel(-1, gameTrack1, 0);
            }
            if (page == 3 && iMouseX >= spacing && iMouseX <= spacing + boxwidth && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
                if(current_level==1){
                    initializeLevel1();
                    page = 1; 
                }
            }
            if (page == 3 && iMouseX >= spacing + boxwidth + spacing && iMouseX <= spacing + 2 * boxwidth + spacing && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
                if(current_level==2){
                    page =8;
                    initializeLevel2();
                }
            }
            if (page == 3 && iMouseX >= spacing + 2 * (boxwidth + spacing) && iMouseX <= spacing + 3 * boxwidth + 2 * spacing && iMouseY >= 330 && iMouseY <= 330 + boxheight) {
                if(current_level==3){
                    page = 9;
                    initializeLevel3();
                }
            } 
            if(iMouseX>=iScreenWidth / 2 + 310 && iMouseX<=iScreenWidth / 2 + 460 && iMouseY>=iScreenHeight - 290 && iMouseY<=iScreenHeight - 240){
                if(storycleared==0){
                    Mix_PlayChannel(-1, gameTrack1, 0);
                    page = 7;
                    storylineMonsterActive = 1;
                    menuactive=1;
                    endGame();
                }else{
                    Mix_PlayChannel(-1, gameTrack1, 0);
                    page =3;
                    menuactive=1;
                    endGame();
                }
            }
        }
    }
}

bool isColliding2(int charX, int charY, int charW, int charH, int rectx, int recty, int rectw, int recth) {
    return iCheckCollisionRect(charX, charY, charW, charH, rectx, recty, rectw, recth);
}

bool level1Passed(){
    if(remainingMonsters==0){
        current_level=2;
        page = 3;
        endGame();
        menuactive=1;
        Mix_PlayChannel(-1, gameTrack11, 0);
        return true;
    }
    return false;
}

bool level2Passed(){
    if(remainingMonsters2==0){
        current_level=3;
        page =3;
        endGame();
        Mix_PlayChannel(-1, gameTrack11, 0);
        menuactive=1;
        return true;
    }
    return false;
}

bool level3Passed(){
    if(remainingMonsters3==0){
        current_level=3;
        page = 6;
        endGame();
        Mix_PlayChannel(-1, gameTrack2, 0);
        storycleared=0;
        return true;
    }
    return false;
}

void updatePosition() {
    if(page==1){
        level1Passed();
    }else if(page==8){
        level2Passed();
    }else if(page==9){
        level3Passed();
    }
    if(!onScreen()){
        if(page==1 || page==8 || page==9){
            life--;
            Mix_PlayChannel(-1, gameTrack7, 0);
        }
        gameactive=0;
        if(life>0){
            page=3;
        }else{
            Mix_PlayChannel(-1, gameTrack5, 0);
            page=5;
        }
        endGame();
        menuactive=1;
    }

    if(iIsKeyPressed(' ')) {
        if(idle){
            shoot=1;
        }
    }

    if (iIsKeyPressed('d')) {
        slide = 1;
        run = 0;
    } else {
        slide = 0;
    }

    bool leftPressed = iIsKeyPressed('s'); 
    bool rightPressed = iIsKeyPressed('f');  

    if (leftPressed) {
        x -= 4;
        left = 1;
        right = 0;
        if(slide){
            run = 0;
        } else{
            run = 1;
        }
        idle = 0;
    } 

    if (rightPressed) {
        x += 4;
        right = 1;
        left = 0;
        if(slide){
            run = 0;
        } else{
            run = 1;
        }
        idle = 0;
    }

    if (!leftPressed && !rightPressed) {
        run = 0;
        idle = 1;
    }

    velocityY += gravity;
    y += velocityY;

    static bool jumpSoundPlayed = false;
    if(velocityY>0){
        jumpSoundPlayed=true;
    }
    if(onPlatform2()){
        jumpSoundPlayed = false;
    }
    static bool fallSoundPlayed = false;

    if(velocityY < 0 && !onPlatform2() && !fallSoundPlayed & !jumpSoundPlayed){
        fall = 1;
        Mix_PlayChannel(-1, gameTrack6, 0);
        fallSoundPlayed = true;
    } else if (velocityY >= 0 || onPlatform2()) {
        fall = 0;
        fallSoundPlayed = false;
    }

    if(page == 1){
        for(int i = 0; i < 9; i++){
            if(isColliding2(x, y, characterWidth, characterHeight, rects[i][0], rects[i][1], rects[i][2], rects[i][3])){
                y = rects[i][1] + rects[i][3];
                velocityY = 0;
            }
        }
    }else if(page == 8){
        for(int i = 0; i < 9; i++){
            if(isColliding2(x, y, characterWidth, characterHeight, rects2[i][0], rects2[i][1], rects2[i][2], rects2[i][3])){
                y = rects2[i][1] + rects2[i][3];
                velocityY = 0;
            }
        }
    }else if(page == 9){
        for(int i = 0; i < 11; i++){
            if(isColliding2(x, y, characterWidth, characterHeight, rects3[i][0], rects3[i][1], rects3[i][2], rects3[i][3])){
                y = rects3[i][1] + rects3[i][3];
                velocityY = 0;
            }
        }
    }

    if (death) {
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (isColliding2(x, y, characterWidth, characterHeight,
                             monsterX[i], monsterY[i], monsterWidth, monsterHeight)) {
                dead = 1;
                death = false;
                break;
            }
        }
    }
    if (death) {
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (isColliding2(x, y, characterWidth, characterHeight,
                             monster2X[i], monster2Y[i], monsterWidth, monsterHeight)) {
                dead = 1;
                death = false;
                break;
            }
        }
    }
    if (death) {
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (isColliding2(x, y, characterWidth, characterHeight,
                             monster3X[i], monster3Y[i], monsterWidth, monsterHeight)) {
                dead = 1;
                death = false;
                break;
            }
        }
    }
    if (dead == 1 && deadcounter > 10) {
        if (life == 0) {
            page = 5;
            menuactive = 1;
            endGame();
        } else {
            dead = 0;
            death = true;
        }
    }
}

void updateMonsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if(monsteractive[i]){
            monsterX[i] += monsterDX[i];
            monsterY[i] += monsterDY[i];

            if (monsterX[i] <= 0 || monsterX[i] + monsterWidth >= iScreenWidth) {
                monsterDX[i] = -monsterDX[i];
            }
            if (monsterY[i] <= 0 || monsterY[i] + monsterHeight >= iScreenHeight) {
                monsterDY[i] = -monsterDY[i];
            }
        }
    }
}

void updateMonstersLevel2(){
    for(int i = 0; i < NUM_MONSTERS2; i++){
        if(monster2active[i]){
            monster2X[i] += monster2DX[i];
            monster2Y[i] += monster2DY[i];

            if(monster2X[i] <= 0 || monster2X[i] + monsterWidth >= iScreenWidth){
                monster2DX[i] = -monster2DX[i];
            }
            if(monster2Y[i] <= 0 || monster2Y[i] + monsterHeight >= iScreenHeight){
                monster2DY[i] = -monster2DY[i];
            }
        }
    }
}

void updateMonstersLevel3() {
    for(int i = 0; i < NUM_MONSTERS3; i++){
        if(monster3active[i]){
            monster3X[i] += monster3DX[i];
            monster3Y[i] += monster3DY[i];

            if(monster3X[i] <= 0 || monster3X[i] + monsterWidth >= iScreenWidth){
                monster3DX[i] = -monster3DX[i];
            }
            if(monster3Y[i] <= 0 || monster3Y[i] + monsterHeight >= iScreenHeight){
                monster3DY[i] = -monster3DY[i];
            }
        }
    }
}

void LoadResizedImage(){
    iLoadImage(&monsterimg, "image\\monster\\blink_1.png");
    iResizeImage(&monsterimg, bulletWidth, bulletHeight);
    iLoadImage(&backgroundImg, "image\\background.PNG");
    iResizeImage(&backgroundImg, iScreenWidth, iScreenHeight);

    char platformFiles[50];
    for(int i = 0; i < 4; i++){
        sprintf(platformFiles, "image\\platform\\platform_%d.PNG", i + 1);
        iLoadImage(&platformImages[i], platformFiles);
        iResizeImage(&platformImages[i], 70, 18);
    }

    char shopFiles[50];
    for(int i = 0; i < 6; i++){
        sprintf(shopFiles, "image\\shop\\Shop_%d.png", i + 1);
        iLoadImage(&shopImages[i], shopFiles);
        iResizeImage(&shopImages[i], 180, 230);
    }
}

void FreeImage(){
    iFreeImage(&backgroundImg);
    for(int i = 0; i < 6; i++){
        iFreeImage(&shopImages[i]);
    }
}

void endGame() {
    iPauseTimer(timer1);
    iPauseTimer(timer2);
    iPauseTimer(timer3);
    iPauseTimer(timer4);
}

void iLoadAudio() {
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    musicTrack1 = Mix_LoadMUS("sound\\background.wav");
    musicTrack2 = Mix_LoadWAV("sound\\story\\monster_roar.mp3");
    musicTrack3 = Mix_LoadWAV("sound\\story\\wait_who_is_that.mp3");
    musicTrack4 = Mix_LoadWAV("sound\\story\\monster_its_a_monster.mp3");
    musicTrack5 = Mix_LoadWAV("sound\\story\\chief_monster_are_attacking_us.mp3");
    musicTrack6 = Mix_LoadWAV("sound\\story\\what_they_better_pay_for_this.mp3");
    musicTrack7 = Mix_LoadWAV("sound\\story\\thus_human_being_attacked.mp3");
    musicState = 1;
    gameTrack1 = Mix_LoadWAV("sound\\click.mp3");
    gameTrack2 = Mix_LoadWAV("sound\\congratulations_sound.mp3");
    gameTrack3 = Mix_LoadWAV("sound\\game_over.mp3");
    gameTrack4 = Mix_LoadWAV("sound\\game_start.mp3");
    gameTrack5 = Mix_LoadWAV("sound\\jump.mp3");
    gameTrack6 = Mix_LoadWAV("sound\\fall.mp3");
    gameTrack7 = Mix_LoadWAV("sound\\lost_a_life.mp3");
    gameTrack8 = Mix_LoadWAV("sound\\monster_kill.mp3");
    gameTrack9 = Mix_LoadWAV("sound\\run.mp3");
    gameTrack10 = Mix_LoadWAV("sound\\shoot.mp3");
    gameTrack11 = Mix_LoadWAV("sound\\level_finished.mp3");
}

void iFreeAudio() {
    Mix_FreeMusic(musicTrack1);
    Mix_FreeChunk(musicTrack2);
    Mix_FreeChunk(musicTrack3);
    Mix_FreeChunk(musicTrack4);
    Mix_FreeChunk(musicTrack5);
    Mix_FreeChunk(musicTrack6);
    Mix_CloseAudio();
}

void initializeLevel1() {
    Mix_PlayChannel(-1, gameTrack4, 0);
    current_level = 1;
    menuactive=0;
    if(life == 0){
        page = 3;
        menuactive = 1;
        endGame();
    }
    if(!level1loaded){
        for(int i = 0; i < maxbullets; i++) {
            bulletx[i] = 0;
            bullety[i] = 0;
            bulletdx[i] = 0;
            bulletdy[i] = 0;
            bulletstate[i] = 0;
            bulletactive[i] = 0;
        }
        bulletcounter=0;
    }
    if(!level1loaded){
        LoadResizedImage();
    }
    iResumeTimer(timer1);
    iResumeTimer(timer2);
    iResumeTimer(timer3);
    iResumeTimer(timer4);
    if(!level1loaded){
        for(int i=0; i<NUM_MONSTERS; i++){
            monsteractive[i] = 1;
        }
    }
    for(int i = 0; i < NUM_MONSTERS; i++){
        if(monsteractive[i]){
            if(i<NUM_MONSTERS/4){
                monsterX[i] = rand() % (iScreenWidth-20);
                monsterY[i] = 8;
            }else if(i<NUM_MONSTERS/2 && i>=NUM_MONSTERS/4){
                monsterX[i] = rand() % (iScreenWidth-20);
                monsterY[i] = iScreenHeight-65;
            }else if(i<NUM_MONSTERS*3/4 && i>=NUM_MONSTERS/2){
                monsterX[i] = 8;
                monsterY[i] = rand() % (iScreenHeight-20);
            }else{
                monsterX[i] = iScreenWidth-65;
                monsterY[i] = rand() % (iScreenHeight-20);
            }
            monsterDX[i] = rand()%2+1;
            monsterDY[i] = rand()%2+1;
        }
    }
    x = 200; 
    y = 450; 
    dead = 0;
    velocityY = 0;
    death = true;
    idle = 1;
    run = 0;
    jump = 0;
    idlestate = 1;
    runstate = 1;
    jumpstate = 1;
    deadanimationfinished=0;
    gameactive=1;
    level1loaded = true;
}

void initializeLevel2() {
    Mix_PlayChannel(-1, gameTrack4, 0);
    current_level = 2;
    menuactive=0;
    if(life == 0){
        page = 5;
        menuactive = 1;
        endGame();
    } 
    if(!level2loaded){
        for(int i=0; i<NUM_MONSTERS2; i++){
            monster2active[i] = 1;
        }
    }
    for(int i = 0; i < NUM_MONSTERS2; i++){
        if(monster2active[i]){
            if(i<NUM_MONSTERS2/4){
                monster2X[i] = rand() % (iScreenWidth-20);
                monster2Y[i] = 8;
            }else if(i<NUM_MONSTERS2/2 && i>=NUM_MONSTERS2/4){
                monster2X[i] = rand() % (iScreenWidth-20);
                monster2Y[i] = iScreenHeight-65;
            }else if(i<NUM_MONSTERS2*3/4 && i>=NUM_MONSTERS2/2){
                monster2X[i] = 8;
                monster2Y[i] = rand() % iScreenHeight;
            }else{
                monster2X[i] = iScreenWidth-65;
                monster2Y[i] = rand() % iScreenHeight;
            }
            monster2DX[i] = rand()%2+1;
            monster2DY[i] = rand()%2+1;
        }
    }
    iResumeTimer(timer1);
    iResumeTimer(timer2);
    iResumeTimer(timer3);
    iResumeTimer(timer4);
    x = 200; 
    y = 170; 
    dead = 0;
    velocityY = 0;
    death = true;
    idle = 1;
    run = 0;
    jump = 0;
    idlestate = 1;
    runstate = 1;
    jumpstate = 1;
    deadanimationfinished=0;
    level2loaded = true;
    gameactive=1;
}

void initializeLevel3() {
    Mix_PlayChannel(-1, gameTrack4, 0);
    current_level = 3;
    menuactive=0;
    if(life == 0){
        page = 5;
        menuactive = 1;
        endGame();
    }
    iResumeTimer(timer1);
    iResumeTimer(timer2);
    iResumeTimer(timer3);
    iResumeTimer(timer4);
    if(!level3loaded){
        for(int i=0; i<NUM_MONSTERS3; i++){
            monster3active[i] = 1;
        }
    }
    for(int i = 0; i < NUM_MONSTERS3; i++){
        if(monster3active[i]){
            if(i<NUM_MONSTERS3/4){
                monster3X[i] = rand() % (iScreenWidth-20);
                monster3Y[i] = 8;
            }else if(i<NUM_MONSTERS3/2 && i>=NUM_MONSTERS3/4){
                monster3X[i] = rand() % (iScreenWidth-20);
                monster3Y[i] = iScreenHeight-65;
            }else if(i<NUM_MONSTERS3*3/4 && i>=NUM_MONSTERS/2){
                monster3X[i] = 8;
                monster3Y[i] = rand() % (iScreenHeight-20);
            }else{
                monster3X[i] = iScreenWidth-65;
                monster3Y[i] = rand() % (iScreenHeight-20);
            }
            monster3DX[i] = rand()%2+1;
            monster3DY[i] = rand()%2+1;
        }
    }
    x = 130; 
    y = 230; 
    dead = 0;
    velocityY = 0;
    death = true;
    idle = 1;
    run = 0;
    jump = 0;
    idlestate = 1;
    runstate = 1;
    jumpstate = 1;
    deadanimationfinished=0;
    level3loaded = true;
    gameactive=1;
}

void resetGame(){
    page = 2;
    current_level = 1;
    life = 5;
    remainingMonsters = 25;
    remainingMonsters2 = 30;
    remainingMonsters3 = 45;
    bulletcounter = 0;
    musicState = 1;
    gameoverstate=0;
    level1loaded=false;
    level2loaded=false;
    level3loaded=false;
    delete[] displaymessage;
    displaymessage = new char[100];
    menuactive=1;
}

void iKeyboard(unsigned char key) {
    if (key == 'q') {
        endGame();
        exit(0);
        iFreeAudio();
    }
    
    if(key == 'm'){
        page = 2;
    }

    if(key == 'e'){
        if (onPlatform2()) {
            velocityY = 15;
            idle = 0;        
            run = 0;           
            jump = 1;
            jumponly=1;
            Mix_PlayChannel(-1, gameTrack5, 0);
        }
        if(page==4){
            tutorialjump=1;
            velocityY=15;
        }
    }
    if(page == 6 && takenameinput == 1){
        if(key == '\r'){ 
            takenameinput = 0;
            inputfinished = 1;
            final_name = enter_name;
            StoreData();
            resetGame();
        }else if(key == '\b' && name_index_counter > 0){ 
            name_index_counter--;
            enter_name[name_index_counter] = '\0';
        }
        else{
            enter_name[name_index_counter] = key;
            name_index_counter++; 
            enter_name[name_index_counter] = '\0';
        }
    }
}

void iSpecialKeyboard(unsigned char key) {
}

void iPassiveMouseMove(int mx, int my) {
    iMouseX = mx;
    iMouseY = my;
}

void allMenuAnimation(){
    handleNameAnimation();
    if(page==2){
        handlewelcomeanimation();
        handleMenuIdleAnimation();
    }else if(page == 7){
        handlestoryline1animation();
    }else if(page==4){
        handletutorialanimation();
    }else if(page==5){
        handleGameOverAnimation();
    }else if(page==6){
        handleGameSuccessAnimation();
    }
}

int main(int argc, char **argv) {
    srand(time(NULL)); 
    iScreenWidth = 1200;
    iScreenHeight = 600;
    iLoadAudio();
    playMusic(); 
    timer1 = iSetTimer(5, updatePosition);
    timer2 = iSetTimer(30, tensecondtimer);
    timer3 = iSetTimer(150, handleplatform);
    timer4 = iSetTimer(80, bulletfunctions);
    musictimer= iSetTimer(10, playMusic);
    iSetTimer(100, handlestorystate);
    iSetTimer(50, allMenuAnimation);
    iPauseTimer(timer1);
    iPauseTimer(timer2);
    iPauseTimer(timer3);
    iPauseTimer(timer4);
    playBackgroundMusic();
    iInitialize(iScreenWidth, iScreenHeight, "Save the ball..");
    return 0;
}