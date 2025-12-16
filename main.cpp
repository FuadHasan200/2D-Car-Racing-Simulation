#include <GL/glut.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>
#include <cmath>

const int WINDOW_W = 900;
const int WINDOW_H = 650;

const int LANES = 5;
const float ROAD_LEFT = 120.0f;
const float ROAD_RIGHT = WINDOW_W - 120.0f;
const float ROAD_W = ROAD_RIGHT - ROAD_LEFT;
const float LANE_W = ROAD_W / LANES;

struct Rect { float x, y, w, h; };

float getTimeSec() {
    return glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
}

struct Tree {
    float x, y;
    float width, height;
    bool onLeftSide;
    float speed;
    int treeType;

    Tree(bool leftSide, float startY) {
        onLeftSide = leftSide;
        width = 35.0f;
        height = 120.0f;
        speed = 120.0f;
        y = startY;
        treeType = rand() % 3;

        if (leftSide) {
            x = ROAD_LEFT - width - 40.0f;
        } else {
            x = ROAD_RIGHT + 40.0f;
        }
    }

    void update(float dt, float playerSpeed) {
        y -= (speed + (playerSpeed - 360.0f) * 0.1f) * dt;
    }

    void draw() const {

        glColor3f(0.55f, 0.27f, 0.07f);
        glBegin(GL_QUADS);
            glVertex2f(x + width/2 - 6, y);
            glVertex2f(x + width/2 + 6, y);
            glVertex2f(x + width/2 + 6, y + height * 0.3f);
            glVertex2f(x + width/2 - 6, y + height * 0.3f);
        glEnd();


        if (treeType == 0) {
            glColor3f(0.0f, 0.5f, 0.0f);
            glBegin(GL_TRIANGLES);
                glVertex2f(x, y + height * 0.3f + 40);
                glVertex2f(x + width, y + height * 0.3f + 40);
                glVertex2f(x + width/2, y + height * 0.3f);
            glEnd();
            glColor3f(0.0f, 0.4f, 0.0f);
            glBegin(GL_TRIANGLES);
                glVertex2f(x + 5, y + height * 0.3f + 60);
                glVertex2f(x + width - 5, y + height * 0.3f + 60);
                glVertex2f(x + width/2, y + height * 0.3f + 20);
            glEnd();
        } else if (treeType == 1) {
            glColor3f(0.0f, 0.6f, 0.0f);
            glBegin(GL_TRIANGLE_FAN);
                glVertex2f(x + width/2, y + height * 0.3f + 40);
                for (int i = 0; i <= 20; i++) {
                    float angle = i * 2.0f * M_PI / 20.0f;
                    glVertex2f(x + width/2 + cos(angle) * 25,
                              y + height * 0.3f + 40 + sin(angle) * 25);
                }
            glEnd();
        } else {
            glColor3f(0.0f, 0.7f, 0.0f);
            for (int i = 0; i < 6; i++) {
                float angle = i * 60.0f * M_PI / 180.0f;
                glBegin(GL_TRIANGLES);
                    glVertex2f(x + width/2, y + height * 0.3f);
                    glVertex2f(x + width/2 + cos(angle) * 30,
                              y + height * 0.3f + sin(angle) * 30);
                    glVertex2f(x + width/2 + cos(angle + 0.5f) * 25,
                              y + height * 0.3f + sin(angle + 0.5f) * 25);
                glEnd();
            }
        }
    }

    bool isOffScreen() const {
        return y + height < 0;
    }
};

struct Shop {
    float x, y;
    float width, height;
    bool onLeftSide;
    float speed;
    int shopType;

    Shop(bool leftSide, float startY) {
        onLeftSide = leftSide;
        width = 60.0f;
        height = 90.0f;
        speed = 100.0f;
        y = startY;
        shopType = rand() % 4;

        if (leftSide) {
            x = ROAD_LEFT - width - 60.0f;
        } else {
            x = ROAD_RIGHT + 60.0f;
        }
    }

    void update(float dt, float playerSpeed) {
        y -= (speed + (playerSpeed - 360.0f) * 0.08f) * dt;
    }

    void draw() const {
        if (shopType == 0) glColor3f(0.8f, 0.2f, 0.2f);
        else if (shopType == 1) glColor3f(0.2f, 0.5f, 0.8f);
        else if (shopType == 2) glColor3f(0.9f, 0.7f, 0.1f);
        else glColor3f(0.4f, 0.4f, 0.9f);

        glBegin(GL_QUADS);
            glVertex2f(x, y);
            glVertex2f(x + width, y);
            glVertex2f(x + width, y + height);
            glVertex2f(x, y + height);
        glEnd();

        glColor3f(0.6f, 0.3f, 0.0f);
        glBegin(GL_TRIANGLES);
            glVertex2f(x - 5, y + 20);
            glVertex2f(x + width + 5, y + 20);
            glVertex2f(x + width/2, y);
        glEnd();

        glColor3f(0.4f, 0.2f, 0.1f);
        glBegin(GL_QUADS);
            glVertex2f(x + width/2 - 10, y + 60);
            glVertex2f(x + width/2 + 10, y + 60);
            glVertex2f(x + width/2 + 10, y + height);
            glVertex2f(x + width/2 - 10, y + height);
        glEnd();

        glColor3f(0.7f, 0.9f, 1.0f);
        glBegin(GL_QUADS);
            glVertex2f(x + 10, y + 30);
            glVertex2f(x + 25, y + 30);
            glVertex2f(x + 25, y + 45);
            glVertex2f(x + 10, y + 45);

            glVertex2f(x + width - 25, y + 30);
            glVertex2f(x + width - 10, y + 30);
            glVertex2f(x + width - 10, y + 45);
            glVertex2f(x + width - 25, y + 45);
        glEnd();
    }

    bool isOffScreen() const {
        return y + height < 0;
    }
};

struct MarkupLine {
    float y;
    float width;
    float height;
    float speed;
    bool active;
    float animationTimer;
    bool collected;

    MarkupLine(float startY) {
        y = startY;
        width = ROAD_W - 40.0f;
        height = 25.0f;
        speed = 200.0f;
        active = true;
        animationTimer = 0.0f;
        collected = false;
    }

    void update(float dt, float playerSpeed) {
        y -= (speed + (playerSpeed - 360.0f) * 0.2f) * dt;
        animationTimer += dt * 8.0f;

        if (y + height < 0) {
            active = false;
        }
    }

    void draw() const {
        if (!active || collected) return;

        float centerX = ROAD_LEFT + ROAD_W / 2.0f;
        float glow = 0.7f + 0.3f * sin(animationTimer);

        glColor4f(1.0f, 1.0f, 0.0f, 0.2f * glow);
        glBegin(GL_QUADS);
            glVertex2f(centerX - width/2 - 15, y - 10);
            glVertex2f(centerX + width/2 + 15, y - 10);
            glVertex2f(centerX + width/2 + 15, y + height + 10);
            glVertex2f(centerX - width/2 - 15, y + height + 10);
        glEnd();

        glColor3f(1.0f, 0.85f * glow, 0.0f);
        glBegin(GL_QUADS);
            glVertex2f(centerX - width/2, y);
            glVertex2f(centerX + width/2, y);
            glVertex2f(centerX + width/2, y + height);
            glVertex2f(centerX - width/2, y + height);
        glEnd();

        glColor3f(1.0f, 1.0f, 0.5f);
        float segment = width / 10.0f;
        for (int i = 0; i < 10; i += 2) {
            glBegin(GL_QUADS);
                glVertex2f(centerX - width/2 + i * segment, y + 5);
                glVertex2f(centerX - width/2 + (i + 1) * segment, y + 5);
                glVertex2f(centerX - width/2 + (i + 1) * segment, y + height - 5);
                glVertex2f(centerX - width/2 + i * segment, y + height - 5);
            glEnd();
        }
    }

    Rect getRect() const {
        float centerX = ROAD_LEFT + ROAD_W / 2.0f;
        return {centerX - width/2, y, width, height};
    }

    bool isOffScreen() const {
        return !active;
    }
};

struct Player {
    int laneIndex;
    float x;
    float y;
    float width, height;
    float targetX;
    float lateralSpeed;
    float speed;
    int lives;
    float boostTimer;

    Player() {
        laneIndex = LANES/2;
        width = 56.0f; height = 100.0f;
        y = 60.0f;
        lateralSpeed = 6.0f;
        speed = 380.0f;
        lives = 5;
        boostTimer = 0.0f;
        updateTarget();
        x = targetX;
    }

    void updateTarget() {
        float center = ROAD_LEFT + laneIndex * LANE_W + LANE_W/2.0f;
        targetX = center;
    }

    void moveLeft() {
        if (laneIndex > 0) {
            laneIndex--;
            updateTarget();
        }
    }
    void moveRight() {
        if (laneIndex < LANES - 1) {
            laneIndex++;
            updateTarget();
        }
    }

    void boost() {
        boostTimer = 1.0f;
        speed += 80.0f;
        if (speed > 900.0f) speed = 900.0f;
    }

    void update(float dt) {
        float diff = targetX - x;
        float step = lateralSpeed * 200.0f * dt;
        if (fabs(diff) <= step) x = targetX;
        else x += (diff > 0 ? step : -step);

        if (speed < 160.0f) speed = 160.0f;
        if (speed > 900.0f) speed = 900.0f;

        if (boostTimer > 0) {
            boostTimer -= dt;
            if (boostTimer < 0) boostTimer = 0;
        }
    }

    Rect getRect() const {
        return { x - width/2.0f, y, width, height };
    }

    void draw() const {
        Rect r = getRect();

        glColor4f(0.0f, 0.0f, 0.0f, 0.35f);
        glBegin(GL_TRIANGLES);
           glVertex2f(r.x + 10, r.y - 6);
           glVertex2f(r.x + r.w - 10, r.y - 6);
           glVertex2f(r.x + r.w/2.0f, r.y - 16);
        glEnd();

        if (boostTimer > 0) {
            glColor3f(0.9f, 0.6f, 0.0f);
        } else {
            glColor3f(0.08f, 0.45f, 0.9f);
        }
        glBegin(GL_QUADS);
            glVertex2f(r.x, r.y + 12);
            glVertex2f(r.x + r.w, r.y + 12);
            glVertex2f(r.x + r.w, r.y + r.h - 10);
            glVertex2f(r.x, r.y + r.h - 10);
        glEnd();

        glColor3f(0.11f, 0.55f, 0.95f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(r.x + r.w/2.0f, r.y + r.h - 10);
            for (int i = 180; i <= 360; i += 12) {
                float a = i * 3.14159f / 180.0f;
                float cx = r.x + r.w/2.0f + (r.w/2.0f - 6) * cos(a);
                float cy = r.y + r.h - 10 + (r.w/6.0f) * sin(a);
                glVertex2f(cx, cy);
            }
        glEnd();

        glColor3f(0.75f, 0.94f, 1.0f);
        glBegin(GL_QUADS);
           glVertex2f(r.x + 10, r.y + r.h - 34);
           glVertex2f(r.x + r.w - 10, r.y + r.h - 34);
           glVertex2f(r.x + r.w - 20, r.y + r.h - 14);
           glVertex2f(r.x + 20, r.y + r.h - 14);
        glEnd();

        auto drawWheel = [&](float cx, float cy) {
            glColor3f(0.05f, 0.05f, 0.05f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, cy);
            for (int t = 0; t <= 20; ++t) {
                float ang = t * 2.0f * 3.14159f / 20.0f;
                glVertex2f(cx + 8.0f * cos(ang), cy + 8.0f * sin(ang));
            }
            glEnd();
            glColor3f(0.45f, 0.45f, 0.45f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, cy);
            for (int t = 0; t <= 10; ++t) {
                float ang = t * 2.0f * 3.14159f / 10.0f;
                glVertex2f(cx + 4.2f * cos(ang), cy + 4.2f * sin(ang));
            }
            glEnd();
        };
        drawWheel(r.x + 14, r.y + 14);
        drawWheel(r.x + r.w - 14, r.y + 14);
        drawWheel(r.x + 14, r.y + r.h - 22);
        drawWheel(r.x + r.w - 14, r.y + r.h - 22);

        glColor3f(1.0f, 0.98f, 0.7f);
        glBegin(GL_QUADS);
            glVertex2f(r.x + 8, r.y + 8);
            glVertex2f(r.x + 22, r.y + 8);
            glVertex2f(r.x + 22, r.y + 16);
            glVertex2f(r.x + 8, r.y + 16);

            glVertex2f(r.x + r.w - 22, r.y + 8);
            glVertex2f(r.x + r.w - 8, r.y + 8);
            glVertex2f(r.x + r.w - 8, r.y + 16);
            glVertex2f(r.x + r.w - 22, r.y + 16);
        glEnd();

        glColor3f(1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
            glVertex2f(r.x + 6, r.y + r.h/2.0f - 6);
            glVertex2f(r.x + r.w - 6, r.y + r.h/2.0f - 6);
            glVertex2f(r.x + r.w - 6, r.y + r.h/2.0f - 2);
            glVertex2f(r.x + 6, r.y + r.h/2.0f - 2);
        glEnd();

        if (boostTimer > 0) {
            glColor3f(1.0f, 0.5f, 0.0f);
            glBegin(GL_TRIANGLES);
                glVertex2f(r.x + r.w/2 - 10, r.y - 5);
                glVertex2f(r.x + r.w/2 + 10, r.y - 5);
                glVertex2f(r.x + r.w/2, r.y - 25);
            glEnd();
        }
    }
};

struct AICar {
    float x, y;
    float w, h;
    float speed;
    float colorR, colorG, colorB;

    AICar(int lane, float startY, float spd) {
        float center = ROAD_LEFT + lane * LANE_W + LANE_W/2.0f;
        w = 50.0f; h = 90.0f;
        x = center - w/2.0f;
        y = startY;
        speed = spd;
        int c = rand() % 3;
        if (c==0) { colorR=0.88f;colorG=0.2f;colorB=0.18f; }
        else if (c==1) { colorR=0.95f;colorG=0.7f;colorB=0.1f; }
        else { colorR=0.18f;colorG=0.7f;colorB=0.25f; }
    }

    Rect getRect() const { return { x, y, w, h }; }

    void update(float dt, float globalSpeed) {
        y -= (speed + (globalSpeed - 360.0f)*0.3f) * dt;
    }

    void draw() const {
        glColor3f(colorR, colorG, colorB);
        glBegin(GL_QUADS);
         glVertex2f(x, y+10);
         glVertex2f(x+w, y+10);
         glVertex2f(x+w, y+h-8);
         glVertex2f(x, y+h-8);
        glEnd();
        glColor3f(0.75f, 0.94f, 1.0f);
        glBegin(GL_QUADS);
         glVertex2f(x+8, y+h-34);
         glVertex2f(x+w-8, y+h-34);
         glVertex2f(x+w-18, y+h-16);
         glVertex2f(x+18, y+h-16);
        glEnd();
        glColor3f(0.05f,0.05f,0.05f);
        float wx = x + 10;
        glBegin(GL_QUADS);
            glVertex2f(wx, y+6); glVertex2f(wx+12, y+6); glVertex2f(wx+12, y+12); glVertex2f(wx, y+12);
            glVertex2f(x+w-22, y+6); glVertex2f(x+w-10, y+6); glVertex2f(x+w-10, y+12); glVertex2f(x+w-22, y+12);
        glEnd();
    }
};

struct Particle {
    float x, y;
    float vx, vy;
    float life;
    float color[3];

    Particle(float px, float py) {
        x = px;
        y = py;
        vx = (rand() % 100 - 50) / 10.0f;
        vy = (rand() % 100 - 50) / 10.0f;
        life = 1.0f + (rand() % 100) / 100.0f;
        color[0] = (rand() % 100) / 100.0f;
        color[1] = (rand() % 100) / 100.0f;
        color[2] = (rand() % 100) / 100.0f;
    }

    void update(float dt) {
        x += vx * dt * 50.0f;
        y += vy * dt * 50.0f;
        vy += 20.0f * dt;
        life -= dt;
    }

    void draw() const {
        if (life <= 0) return;
        glColor3f(color[0], color[1], color[2]);
        glPointSize(4.0f);
        glBegin(GL_POINTS);
            glVertex2f(x, y);
        glEnd();
    }

    bool isDead() const { return life <= 0; }
};

Player player;
std::vector<AICar> enemies;
std::vector<Tree> trees;
std::vector<Shop> shops;
std::vector<MarkupLine> markupLines;
std::vector<Particle> particles;
bool gameOver = false;
int scoreVal = 0;
int level = 1;
int enemiesCrossed = 0;
float spawnTimer = 0.0f;
float spawnInterval = 0.95f;
float treeSpawnTimer = 0.0f;
float shopSpawnTimer = 0.0f;
float difficultyTimer = 0.0f;
float roadOffset = 0.0f;
float celebrationTimer = 0.0f;
float lastTime = 0.0f;

int leftTreeCount = 0;
int rightTreeCount = 0;
int leftShopCount = 0;
int rightShopCount = 0;

void drawText(float x, float y, const std::string &s, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c: s) glutBitmapCharacter(font, c);
}

void drawCenteredText(float x, float y, const std::string &s, void* font = GLUT_BITMAP_HELVETICA_18) {
    int width = 0;
    for (char c : s) width += glutBitmapWidth(font, c);
    glRasterPos2f(x - width/2, y);
    for (char c: s) glutBitmapCharacter(font, c);
}

bool rectCollide(const Rect &a, const Rect &b) {
    return !(a.x + a.w < b.x || b.x + b.w < a.x || a.y + a.h < b.y || b.y + b.h < a.y);
}

void resetGame() {
    enemies.clear();
    trees.clear();
    shops.clear();
    markupLines.clear();
    particles.clear();
    player = Player();
    gameOver = false;
    scoreVal = 0;
    level = 1;
    enemiesCrossed = 0;
    spawnTimer = 0.0f;
    spawnInterval = 0.95f;
    treeSpawnTimer = 0.0f;
    shopSpawnTimer = 0.0f;
    difficultyTimer = 0.0f;
    celebrationTimer = 0.0f;
    roadOffset = 0.0f;
    leftTreeCount = 0;
    rightTreeCount = 0;
    leftShopCount = 0;
    rightShopCount = 0;
    glutSetWindowTitle("Car Racing - Level 1");
}

void drawSpeedometer(float cx, float cy, float radius, float speedVal) {
    int segments = 60;
    float startAng = 210.0f * M_PI / 180.0f;
    float endAng = -30.0f * M_PI / 180.0f;
    glColor3f(0.12f,0.12f,0.12f);
    glBegin(GL_TRIANGLE_FAN);
       glVertex2f(cx, cy);
       for (int i = 0; i <= segments; ++i) {
           float t = (float)i / segments;
           float ang = startAng + (endAng - startAng) * t;
           glVertex2f(cx + (radius) * cos(ang), cy + (radius) * sin(ang));
       }
    glEnd();

    glColor3f(1,1,1);
    for (int i = 0; i <= 6; ++i) {
        float t = (float)i / 6.0f;
        float ang = startAng + (endAng - startAng) * t;
        float x1 = cx + (radius-6) * cos(ang);
        float y1 = cy + (radius-6) * sin(ang);
        float x2 = cx + (radius-14) * cos(ang);
        float y2 = cy + (radius-14) * sin(ang);
        glBegin(GL_LINES);
          glVertex2f(x1,y1); glVertex2f(x2,y2);
        glEnd();
        float labelSpeed = (int)( (i/6.0f) * 200.0f );
        std::ostringstream ss; ss << (int)labelSpeed;
        glRasterPos2f(cx + (radius-26) * cos(ang) - 6, cy + (radius-26) * sin(ang) - 6);
        for (char c: ss.str()) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    float percent = (speedVal - 160.0f) / (900.0f - 160.0f);
    if (percent < 0) percent = 0;
    if (percent > 1) percent = 1;
    float nang = startAng + (endAng - startAng) * percent;
    glColor3f(1.0f, 0.2f, 0.15f);
    glBegin(GL_LINES);
       glVertex2f(cx, cy);
       glVertex2f(cx + (radius-28) * cos(nang), cy + (radius-28) * sin(nang));
    glEnd();

    glColor3f(0.2f,0.2f,0.2f);
    glBegin(GL_TRIANGLE_FAN);
      glVertex2f(cx, cy);
      for (int i=0;i<=20;i++){
          float a = i*2.0f*M_PI/20.0f;
          glVertex2f(cx + 6.0f*cos(a), cy + 6.0f*sin(a));
      }
    glEnd();
}

void drawCelebration() {
    if (celebrationTimer <= 0) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.0f, 0.3f, 0.6f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(WINDOW_W, 0);
        glVertex2f(WINDOW_W, WINDOW_H);
        glVertex2f(0, WINDOW_H);
    glEnd();

    float pulse = 0.8f + 0.2f * sin(celebrationTimer * 10.0f);
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCenteredText(WINDOW_W/2, WINDOW_H/2 + 80,
                    "CONGRATULATIONS!", GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(1.0f, 0.8f, 0.2f);
    drawCenteredText(WINDOW_W/2, WINDOW_H/2 + 40,
                    "LEVEL 2 UNLOCKED!", GLUT_BITMAP_TIMES_ROMAN_24);



    drawCenteredText(WINDOW_W/2, WINDOW_H/2 - 30,
                    "Every 20 enemies = Golden Line (+50)", GLUT_BITMAP_HELVETICA_18);

    drawCenteredText(WINDOW_W/2, WINDOW_H/2 - 60,
                    "Press SPACE for boost!", GLUT_BITMAP_HELVETICA_18);

    glDisable(GL_BLEND);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_QUADS);
        glColor3f(0.1f, 0.3f, 0.1f);
        glVertex2f(0, 0);
        glVertex2f(WINDOW_W, 0);
        glColor3f(0.16f, 0.55f, 0.16f);
        glVertex2f(WINDOW_W, WINDOW_H);
        glVertex2f(0, WINDOW_H);
    glEnd();

    for (const auto& tree : trees) {
        tree.draw();
    }

    for (const auto& shop : shops) {
        shop.draw();
    }

    glColor3f(0.14f, 0.14f, 0.14f);
    glBegin(GL_QUADS);
       glVertex2f(ROAD_LEFT,0); glVertex2f(ROAD_RIGHT,0); glVertex2f(ROAD_RIGHT,WINDOW_H); glVertex2f(ROAD_LEFT, WINDOW_H);
    glEnd();

    for (const auto& line : markupLines) {
        line.draw();
    }

    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
       glVertex2f(ROAD_LEFT-8,0); glVertex2f(ROAD_LEFT,0); glVertex2f(ROAD_LEFT,WINDOW_H); glVertex2f(ROAD_LEFT-8,WINDOW_H);
       glVertex2f(ROAD_RIGHT,0); glVertex2f(ROAD_RIGHT+8,0); glVertex2f(ROAD_RIGHT+8,WINDOW_H); glVertex2f(ROAD_RIGHT,WINDOW_H);
    glEnd();

    float dashH = 42.0f;
    roadOffset += (player.speed/320.0f) * 6.0f;
    if (roadOffset > dashH*2) roadOffset -= dashH*2;
    glColor3f(1,1,1);
    for (int i = 1; i < LANES; ++i) {
        float lx = ROAD_LEFT + i * LANE_W;
        float y = -roadOffset;
        while (y < WINDOW_H) {
            glBegin(GL_QUADS);
               glVertex2f(lx - 5.0f, y);
               glVertex2f(lx + 5.0f, y);
               glVertex2f(lx + 5.0f, y + dashH);
               glVertex2f(lx - 5.0f, y + dashH);
            glEnd();
            y += dashH * 2.0f;
        }
    }

    for (auto &e : enemies) e.draw();

    glEnable(GL_POINT_SMOOTH);
    for (const auto& particle : particles) {
        particle.draw();
    }
    glDisable(GL_POINT_SMOOTH);

    player.draw();

    glColor3f(1,1,1);
    std::ostringstream ss; ss << "Score: " << scoreVal;
    drawText(12, WINDOW_H - 20, ss.str());
    std::ostringstream ss2; ss2 << "Lives: " << player.lives;
    drawText(12, WINDOW_H - 40, ss2.str());
    std::ostringstream ss3; ss3 << "Level: " << level;
    drawText(12, WINDOW_H - 60, ss3.str());
    std::ostringstream ss4; ss4 << "Enemies: " << enemiesCrossed << "/20";
    drawText(12, WINDOW_H - 80, ss4.str());

    if (player.boostTimer > 0) {
        glColor3f(1.0f, 0.6f, 0.0f);
        std::ostringstream ss5; ss5 << "BOOST!";
        drawText(WINDOW_W - 100, WINDOW_H - 100, ss5.str());
    }

    std::ostringstream sp; sp << "Speed: " << (int)player.speed << " km/h";
    drawText(WINDOW_W - 160, WINDOW_H - 20, sp.str());

    drawSpeedometer(WINDOW_W - 110, 110, 70, player.speed);

    if (level == 2 && celebrationTimer <= 0) {
        glColor3f(1.0f, 1.0f, 0.0f);
        drawText(WINDOW_W/2 - 150, WINDOW_H - 120, "Collect golden lines for +50 bonus!");
    }

    drawCelebration();

    if (gameOver) {
        glColor4f(0,0,0,0.55f);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_QUADS);
           glVertex2f(0,0); glVertex2f(WINDOW_W,0); glVertex2f(WINDOW_W,WINDOW_H); glVertex2f(0,WINDOW_H);
        glEnd();
        glDisable(GL_BLEND);

        glColor3f(1,0.2f,0.2f);
        drawText(WINDOW_W/2 - 80, WINDOW_H/2 + 20, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1,1,1);
        std::ostringstream go; go << "Final Score: " << scoreVal;
        drawText(WINDOW_W/2 - 80, WINDOW_H/2 - 8, go.str(), GLUT_BITMAP_HELVETICA_18);
        drawText(WINDOW_W/2 - 160, WINDOW_H/2 - 35, "Press R to restart or Esc to quit", GLUT_BITMAP_HELVETICA_12);
    }

    glutSwapBuffers();
}

void spawnEnemy() {
    int lane = rand() % LANES;
    float y = WINDOW_H + 60.0f + (rand() % 220);
    float base = 150.0f + rand() % 160;
    float enemySpeed = base + (rand()%80) + (level - 1) * 30.0f;
    enemies.emplace_back(lane, y, enemySpeed);
}

void spawnTree() {
    bool leftSide;
    if (leftTreeCount <= rightTreeCount) {
        leftSide = true;
        leftTreeCount++;
    } else {
        leftSide = false;
        rightTreeCount++;
    }

    float y = WINDOW_H + 100.0f + (rand() % 300);
    trees.emplace_back(leftSide, y);
}

void spawnShop() {
    bool leftSide;
    if (leftShopCount <= rightShopCount) {
        leftSide = true;
        leftShopCount++;
    } else {
        leftSide = false;
        rightShopCount++;
    }

    float y = WINDOW_H + 150.0f + (rand() % 400);
    shops.emplace_back(leftSide, y);
}

void spawnMarkupLine() {
    float y = WINDOW_H + 50.0f;
    markupLines.emplace_back(y);
}

void update(int value) {
    float now = getTimeSec();
    if (lastTime <= 0.0f) lastTime = now;
    float dt = now - lastTime;
    if (dt > 0.05f) dt = 0.05f;
    lastTime = now;

    if (!gameOver) {
        // Update celebration timer
        if (celebrationTimer > 0) {
            celebrationTimer -= dt;

            // Add celebration particles
            static float particleTimer = 0.0f;
            particleTimer += dt;
            if (particleTimer > 0.05f) {
                particleTimer = 0.0f;
                for (int i = 0; i < 5; i++) {
                    particles.emplace_back(WINDOW_W/2 + (rand()%200 - 100),
                                         WINDOW_H/2 + (rand()%200 - 100));
                }
            }
        }

        if (scoreVal >= 300 && level == 1) {
            level = 2;
            celebrationTimer = 3.0f;
            glutSetWindowTitle("Car Racing - LEVEL 2! CONGRATULATIONS!");


            for (int i = 0; i < 100; i++) {
                particles.emplace_back(WINDOW_W/2, WINDOW_H/2);
            }
        }


        treeSpawnTimer += dt;
        if (treeSpawnTimer >= 1.2f) {
            treeSpawnTimer = 0.0f;
            spawnTree();
        }

        shopSpawnTimer += dt;
        if (shopSpawnTimer >= 2.5f) {
            shopSpawnTimer = 0.0f;
            spawnShop();
        }

        spawnTimer += dt;
        difficultyTimer += dt;
        if (spawnTimer >= spawnInterval) {
            spawnTimer = 0.0f;
            spawnEnemy();
            if (level == 2 && (rand() % 100) < 40) {
                spawnEnemy();
            }
        }

        if (difficultyTimer > (level == 1 ? 7.0f : 4.0f)) {
            difficultyTimer = 0.0f;
            if (spawnInterval > 0.35f) spawnInterval -= 0.08f;
        }

        for (auto &t : trees) t.update(dt, player.speed);
        std::vector<Tree> keptTrees;
        for (auto &t : trees) {
            if (!t.isOffScreen()) {
                keptTrees.push_back(t);
            } else {
                if (t.onLeftSide) leftTreeCount--;
                else rightTreeCount--;
            }
        }
        trees.swap(keptTrees);

        for (auto &s : shops) s.update(dt, player.speed);
        std::vector<Shop> keptShops;
        for (auto &s : shops) {
            if (!s.isOffScreen()) {
                keptShops.push_back(s);
            } else {
                if (s.onLeftSide) leftShopCount--;
                else rightShopCount--;
            }
        }
        shops.swap(keptShops);

        for (auto &line : markupLines) line.update(dt, player.speed);
        std::vector<MarkupLine> keptLines;
        for (auto &line : markupLines) {
            if (!line.isOffScreen()) {
                keptLines.push_back(line);
            }
        }
        markupLines.swap(keptLines);

        std::vector<Particle> keptParticles;
        for (auto &p : particles) {
            p.update(dt);
            if (!p.isDead()) {
                keptParticles.push_back(p);
            }
        }
        particles.swap(keptParticles);

        std::vector<AICar> kept;
        for (auto &e : enemies) {
            e.update(dt, player.speed);
            if (e.y + e.h < 0) {
                scoreVal += 12;
                enemiesCrossed++;

                if (enemiesCrossed >= 20 && level >= 2) {
                    spawnMarkupLine();
                    enemiesCrossed = 0;
                }
            } else {
                kept.push_back(e);
            }
        }
        enemies.swap(kept);

        player.update(dt);

        for (auto &e : enemies) {
            Rect pr = player.getRect();
            Rect er = e.getRect();
            Rect exInfl = { er.x + 6, er.y + 6, er.w - 12, er.h - 12 };
            if (rectCollide(pr, exInfl)) {
                player.lives--;
                e.y = -1000.0f;
                if (player.lives <= 0) {
                    gameOver = true;
                }
                break;
            }
        }

        for (auto &line : markupLines) {
            if (!line.collected) {
                Rect pr = player.getRect();
                Rect lr = line.getRect();
                if (rectCollide(pr, lr)) {
                    line.collected = true;
                    scoreVal += 50;

                    for (int i = 0; i < 20; i++) {
                        particles.emplace_back(pr.x + pr.w/2, pr.y + pr.h/2);
                    }
                }
            }
        }

        player.speed -= 18.0f * dt;
        if (player.speed < 160.0f) player.speed = 160.0f;

        if (level == 2) {
            player.speed += 2.0f * dt;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 27) exit(0);
    if (key == 'r' || key == 'R') resetGame();

    if (!gameOver) {
        if (key == 'a' || key == 'A') player.moveLeft();
        else if (key == 'd' || key == 'D') player.moveRight();
        else if (key == 'w' || key == 'W') {
            player.speed += 60.0f;
            if (player.speed > 920.0f) player.speed = 920.0f;
        } else if (key == 's' || key == 'S') {
            player.speed -= 60.0f;
            if (player.speed < 160.0f) player.speed = 160.0f;
        } else if (key == ' ' || key == 32) {
            if (level >= 2) {
                player.boost();
            }
        }
    }
}

void specialKeys(int key, int x, int y) {
    if (!gameOver) {
        if (key == GLUT_KEY_LEFT) player.moveLeft();
        else if (key == GLUT_KEY_RIGHT) player.moveRight();
        else if (key == GLUT_KEY_UP) {
            player.speed += 60.0f; if (player.speed > 920.0f) player.speed = 920.0f;
        } else if (key == GLUT_KEY_DOWN) {
            player.speed -= 60.0f; if (player.speed < 160.0f) player.speed = 160.0f;
        }
    }
}

void initGL() {
    glClearColor(0.10f, 0.58f, 0.10f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_W, 0, WINDOW_H);
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv) {
    srand((unsigned int)time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WINDOW_W, WINDOW_H);
    glutInitWindowPosition(90, 60);
    glutCreateWindow("Car Racing with Trees, Shops & Markup Lines");
    initGL();
    resetGame();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
