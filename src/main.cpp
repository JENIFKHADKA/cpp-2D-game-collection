#include <graphics.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include<math.h>
void bouncyGame();
void shooter();
char *games[]={
    "Bouncy Ball",
    "Shooting Game",
    "Exit"
};
int num_games=3;
int selected_game=0;
void drawMenu() {
    cleardevice();
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 2);
    for (int i=0; i<num_games; i++) {
        if (i==selected_game) {
            setcolor(RED);
            rectangle(150, 100+i*50, 450, 140+i*50);
            setcolor(YELLOW);
        } else {
            setcolor(WHITE);
        }
        outtextxy(200, 110+i*50, games[i]);
    }
}
void gameSelection() {
    char key;
    while (1) {
        drawMenu();
        key=getch();
        if (key=='w' || key=='W') {
            selected_game=(selected_game - 1+num_games)%num_games;
        } else if (key=='s' || key=='S') {
            selected_game=(selected_game+1)%num_games;
        } else if (key=='\r') {
            break;
        }
        delay(100);
    }
}
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define BALL_RADIUS 10
#define OBSTACLE_WIDTH 40
#define OBSTACLE_GAP 100
int ball_x=100, ball_y=SCREEN_HEIGHT/2;
int ball_velocity=0;
int gravity=1;
int jump_strength=-12;
int score=0;
struct Obstacle {
    int x, height;
};
struct Obstacle obstacles[3];
int obstacle_speed=5;

void initializeObstacles() {
    srand(time(0));
    for (int i=0; i<3; i++) {
        obstacles[i].x=SCREEN_WIDTH+i*200;
        obstacles[i].height=rand()%(SCREEN_HEIGHT - OBSTACLE_GAP - 50)+50;
    }
}

void drawBall() {
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(ball_x, ball_y, BALL_RADIUS, BALL_RADIUS);
}

void drawObstacles() {
    for (int i=0; i<3; i++) {
        setcolor(RED);
        setfillstyle(SOLID_FILL, RED);
        bar(obstacles[i].x, 0, obstacles[i].x+OBSTACLE_WIDTH, obstacles[i].height);
        bar(obstacles[i].x, obstacles[i].height+OBSTACLE_GAP, obstacles[i].x+OBSTACLE_WIDTH, SCREEN_HEIGHT);
    }
}

void updateObstacles() {
    for (int i=0; i<3; i++) {
        obstacles[i].x -= obstacle_speed;
        if (obstacles[i].x+OBSTACLE_WIDTH<0) {
            obstacles[i].x=SCREEN_WIDTH;
            obstacles[i].height=rand()%(SCREEN_HEIGHT - OBSTACLE_GAP - 50)+50;
            score++;
        }
    }
}
void displayScore() {
    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 2);
    outtextxy(10, 10, scoreText);
}
bool checkCollision() {
    if (ball_y - BALL_RADIUS<0 || ball_y+BALL_RADIUS > SCREEN_HEIGHT) {
        return true;
    }
    for (int i=0; i<3; i++) {
        if (ball_x+BALL_RADIUS > obstacles[i].x &&
            ball_x - BALL_RADIUS<obstacles[i].x+OBSTACLE_WIDTH &&
            (ball_y - BALL_RADIUS<obstacles[i].height ||
             ball_y+BALL_RADIUS > obstacles[i].height+OBSTACLE_GAP)) {
            return true;
        }
    }
    return false;
}
void gameOver() {
    cleardevice();
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 4);
    outtextxy(SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 20, "GAME OVER");
    char scoreText[20];
    sprintf(scoreText, "Final Score: %d", score);
    outtextxy(SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2+40, scoreText);
    getch();
    exit(0);
}
void bouncyGame() {
    int gd=DETECT, gm;
    initgraph(&gd, &gm, NULL);
    initializeObstacles();
    while (true) {
        cleardevice();
        drawBall();
        drawObstacles();
        displayScore();
        if (kbhit()) {
            char ch=getch();
            if (ch==' ') { 
                ball_velocity=jump_strength;
            }
        }
        ball_velocity+=gravity;
        ball_y+=ball_velocity;
        updateObstacles();
        if (checkCollision()) {
            gameOver();
        }
        delay(20);
    }
    closegraph();
}


//#define SCREEN_WIDTH 800
//#define SCREEN_HEIGHT 600
#define PLAYER_SIZE 30
#define ENEMY_SIZE 20
#define BULLET_SPEED 10
#define MAX_HEALTH 5
#define PLAYER_SPEED 5
struct Game {
    int playerX, playerY;
    int health;
    int score;
    bool gameOver;
};
struct Bullet {
    int x, y;
    float dx, dy;
    bool active;
};
struct Enemy {
    int x, y;
    bool active;
};
struct Game game;
struct Bullet bullets[50];
struct Enemy enemies[20];
void initializeGame() {
    game.playerX=SCREEN_WIDTH/2;
    game.playerY=SCREEN_HEIGHT/2;
    game.health=MAX_HEALTH;
    game.score=0;
    game.gameOver=false;
    for (int i=0; i<50; i++) bullets[i].active=false;
    for (int i=0; i<20; i++) enemies[i].active=false;
}
void drawPlayer() {
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    fillellipse(game.playerX, game.playerY, PLAYER_SIZE, PLAYER_SIZE);
}
void shootBullet(float dx, float dy) {
    for (int i=0; i<50; i++) {
        if (!bullets[i].active) {
            bullets[i].x=game.playerX;
            bullets[i].y=game.playerY;
            bullets[i].dx=dx*BULLET_SPEED;
            bullets[i].dy=dy*BULLET_SPEED;
            bullets[i].active=true;
            break;
        }
    }
}
void updateBullets() {
    for (int i=0; i<50; i++) {
        if (bullets[i].active) {
            setcolor(YELLOW);
            line(bullets[i].x, bullets[i].y,
                 bullets[i].x+bullets[i].dx*2,
                 bullets[i].y+bullets[i].dy*2);
            bullets[i].x+=bullets[i].dx;
            bullets[i].y+=bullets[i].dy;
            if (bullets[i].x<0 || bullets[i].x > SCREEN_WIDTH ||
                bullets[i].y<0 || bullets[i].y > SCREEN_HEIGHT) {
                bullets[i].active=false;
            }
        }
    }
}
void spawnEnemy() {
    for (int i=0; i<20; i++) {
        if (!enemies[i].active) {
            int side=rand()%4;
            switch (side) {
                case 0:
                    enemies[i].x=rand()%SCREEN_WIDTH;
                    enemies[i].y=0;
                    break;
                case 1:
                    enemies[i].x=rand()%SCREEN_WIDTH;
                    enemies[i].y=SCREEN_HEIGHT;
                    break;
                case 2:
                    enemies[i].x=0;
                    enemies[i].y=rand()%SCREEN_HEIGHT;
                    break;
                case 3:
                    enemies[i].x=SCREEN_WIDTH;
                    enemies[i].y=rand()%SCREEN_HEIGHT;
                    break;
            }
            enemies[i].active=true;
            break;
        }
    }
}
void updateEnemies() {
    for (int i=0; i<20; i++) {
        if (enemies[i].active) {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            fillellipse(enemies[i].x, enemies[i].y, ENEMY_SIZE, ENEMY_SIZE);
            float angle=atan2(game.playerY - enemies[i].y,
                                game.playerX - enemies[i].x);
            enemies[i].x+=cos(angle)*2;
            enemies[i].y+=sin(angle)*2;
            float dist=sqrt(pow(game.playerX - enemies[i].x, 2) +
                              pow(game.playerY - enemies[i].y, 2));
            if (dist<PLAYER_SIZE+ENEMY_SIZE) {
                game.health--;
                enemies[i].active=false;
                if (game.health <= 0) game.gameOver=true;
            }
            for (int j=0; j<50; j++) {
                if (bullets[j].active) {
                    float bdist=sqrt(pow(bullets[j].x - enemies[i].x, 2) +
                                       pow(bullets[j].y - enemies[i].y, 2));
                    if (bdist<ENEMY_SIZE) {
                        enemies[i].active=false;
                        bullets[j].active=false;
                        game.score++;
                    }
                }
            }
        }
    }
}
void drawHUD() {
    char scoreText[50];
    sprintf(scoreText, "Score: %d", game.score);
    outtextxy(10, 10, scoreText);

    char healthText[50];
    sprintf(healthText, "Health: %d", game.health);
    outtextxy(10, 30, healthText);
}

void handleInput() {
    if (kbhit()) {
        char key=getch();
        switch (key) {
            case 'w':
                game.playerY -= PLAYER_SPEED;
                shootBullet(0, -1); 
                break;
            case 's':
                game.playerY+=PLAYER_SPEED;
                shootBullet(0, 1);
                break;
            case 'a': 
                game.playerX -= PLAYER_SPEED;
                shootBullet(-1, 0);
                break;
            case 'd': 
                game.playerX+=PLAYER_SPEED;
                shootBullet(1, 0); 
                break;
        }
    }
}

void shooter() {
    srand(time(0));

    initializeGame();

    while (!game.gameOver) {
        cleardevice();
        handleInput();
        updateBullets();
        updateEnemies();
        if (rand()%100<3) spawnEnemy();
        drawPlayer();
        drawHUD();
        delay(30);
    }
    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 20, (char*)"GAME OVER");
    char finalScore[50];
    sprintf(finalScore, "Final Score: %d", game.score);
    outtextxy(SCREEN_WIDTH/2 - 120, SCREEN_HEIGHT/2+30, finalScore);
    getch();
    closegraph();
}
int main() {
    int gd=DETECT, gm;
    initgraph(&gd, &gm, "");
    gameSelection();
    cleardevice();
    if (strcmp(games[selected_game], "Bouncy Ball")==0) {
        bouncyGame();
    } 
    else if (strcmp(games[selected_game], "Shooting Game")==0) {
        shooter();
    } else if (strcmp(games[selected_game], "Exit")==0) {
        closegraph();
        return 0;
    }
    closegraph();
    return 0;
}