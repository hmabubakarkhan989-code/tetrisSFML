/*
 * Name: hafiz muhammad abubakar bhutta
 * Student-ID: 2502069,
 * Programming Fundamentals Project - Tetris
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <ctime>

using namespace std;

// Matrix and Game Constants
const int M = 20;
const int N = 10;
int field[M][N] = { 0 };

// Tetrimino shapes
int figures[7][4] = {
    1,3,5,7, // I
    2,4,5,7, // Z
    3,5,4,6, // S
    3,5,4,7, // T
    2,3,5,7, // L
    3,5,7,6, // J
    2,3,4,5  // O
};

// Colors based on requirement table
sf::Color colors[] = {
    sf::Color::Cyan, sf::Color::Blue, sf::Color{255,165,0},
    sf::Color::Yellow, sf::Color::Green, sf::Color::Red, sf::Color::Magenta
};

struct Point { int x, y; } a[4], b[4], shadow_p[4];

enum GameState { MENU, PLAYING, PAUSED, HELP, GAMEOVER };
GameState currentState = MENU;

int score = 0;
int level = 1;
int linesClearedTotal = 0;
float timer = 0, delay = 0.3f;
int currentPieceType = 0;

// Collision Check
bool check() {
    for (int i = 0; i < 4; i++)
        if (a[i].x < 0 || a[i].x >= N || a[i].y >= M) return false;
        else if (field[a[i].y][a[i].x]) return false;
    return true;
}

// Shadow/Ghost Piece Logic
void updateShadow() {
    for (int i = 0; i < 4; i++) shadow_p[i] = a[i];
    while (true) {
        for (int i = 0; i < 4; i++) shadow_p[i].y++;
        bool collision = false;
        for (int i = 0; i < 4; i++) {
            if (shadow_p[i].y >= M || field[shadow_p[i].y][shadow_p[i].x]) collision = true;
        }
        if (collision) {
            for (int i = 0; i < 4; i++) shadow_p[i].y--;
            break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    sf::RenderWindow window(sf::VideoMode({ 320, 480}), "Air university tetris");

    // Load Background
    sf::Texture t1;
    if (!t1.loadFromFile("background.png")) return -1;
    sf::Sprite background(t1);

    // Load Font
    sf::Font font;
    if (!font.openFromFile("arial.ttf")) return -1;

    sf::Text uiText(font);
    uiText.setCharacterSize(18);
    uiText.setFillColor(sf::Color::White);

    sf::Clock clock;
    sf::Clock difficultyClock;

    while (window.isOpen()) {
        float timeDelta = clock.getElapsedTime().asSeconds();
        clock.restart();
        if (currentState == PLAYING) timer += timeDelta;

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == MENU || currentState == PAUSED) {
                    if (keyPressed->code == sf::Keyboard::Key::Num1) {
                        score = 0; level = 1; linesClearedTotal = 0;
                        for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) field[i][j] = 0;
                        currentState = PLAYING;
                        difficultyClock.restart();
                    }
                    if (keyPressed->code == sf::Keyboard::Key::Num3) currentState = HELP;
                    if (keyPressed->code == sf::Keyboard::Key::Num4) window.close();
                    if (currentState == PAUSED && keyPressed->code == sf::Keyboard::Key::Num5) currentState = PLAYING;
                }
                else if (currentState == HELP && keyPressed->code == sf::Keyboard::Key::Escape) currentState = MENU;
                else if (currentState == PLAYING) {
                    if (keyPressed->code == sf::Keyboard::Key::P) currentState = PAUSED;

                    if (keyPressed->code == sf::Keyboard::Key::Up) { 
                        // Rotation
                        for (int i = 0; i < 4; i++) b[i] = a[i];
                        Point center = a[1];
                        for (int i = 0; i < 4; i++) {
                            int x = a[i].y - center.y;
                            int y = a[i].x - center.x;
                            a[i].x = center.x - x;
                            a[i].y = center.y + y;
                        }
                        if (!check()) for (int i = 0; i < 4; i++) a[i] = b[i];
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Left) {
                        for (int i = 0; i < 4; i++) { b[i] = a[i]; a[i].x -= 1; }
                        if (!check()) for (int i = 0; i < 4; i++) a[i] = b[i];
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Right) {
                        for (int i = 0; i < 4; i++) { b[i] = a[i]; a[i].x += 1; }
                        if (!check()) for (int i = 0; i < 4; i++) a[i] = b[i];
                    }
                }
            }
        }

        if (currentState == PLAYING) {
            // Speed logic
            delay = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ? 0.05f : (level == 1 ? 0.7f : 0.15f);

            if (timer > delay) {
                for (int i = 0; i < 4; i++) { b[i] = a[i]; a[i].y += 1; }
                if (!check()) {
                    for (int i = 0; i < 4; i++) field[b[i].y][b[i].x] = currentPieceType + 1;

                    // Level 1 logic: First 4 shapes only
                    currentPieceType = (level == 1) ? rand() % 4 : rand() % 7;
                    for (int i = 0; i < 4; i++) {
                        a[i].x = figures[currentPieceType][i] % 2 + 4;
                        a[i].y = figures[currentPieceType][i] / 2;
                    }
                    if (!check()) currentState = GAMEOVER;
                }
                timer = 0;
            }

            // Scoring Multipliers
            int linesThisTurn = 0, k = M - 1;
            for (int i = M - 1; i >= 0; i--) {
                int count = 0;
                for (int j = 0; j < N; j++) { if (field[i][j]) count++; field[k][j] = field[i][j]; }
                if (count < N) k--; else linesThisTurn++;
            }
            if (linesThisTurn > 0) {
                if (linesThisTurn == 1) score += 10 * level;
                else if (linesThisTurn == 2) score += 30 * level;
                else if (linesThisTurn == 3) score += 60 * level;
                else if (linesThisTurn == 4) score += 100 * level;
                linesClearedTotal += linesThisTurn;
                if (level == 1 && linesClearedTotal >= 10) level = 2;
            }

            // 5-Minute Difficulty Struggle Rule
            if (difficultyClock.getElapsedTime().asSeconds() > 300) {
                for (int j = 0; j < N; j++) field[M - 1][j] = 8; // Gray row
                difficultyClock.restart();
            }
            updateShadow();
        }

        window.clear();
        window.draw(background);

        if (currentState == MENU) {
            uiText.setString("AIR UNIVERSITY TETRIS\n\n1. Start New Game\n2. High Scores\n3. Help\n4. Exit");
            uiText.setPosition({ 50.f, 150.f });
            window.draw(uiText);
        }
        else if (currentState == HELP) {
            uiText.setString("RULES:\n- Left/Right: Move\n- Up: Rotate\n- Down: Drop\n- P: Pause\n\nESC to Return");
            uiText.setPosition({ 50.f, 150.f });
            window.draw(uiText);
        }
        else if (currentState == PLAYING || currentState == PAUSED) {
            // Draw grid and shadow
            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++) {
                    if (field[i][j] == 0) continue;
                    sf::RectangleShape block(sf::Vector2f{ 17.f, 17.f });
                    block.setPosition(sf::Vector2f{ j * 18.f, i * 18.f });
                    block.setFillColor(field[i][j] == 8 ? sf::Color{ 80,80,80 } : colors[field[i][j] - 1]);
                    window.draw(block);
                }
            for (int i = 0; i < 4; i++) {
                sf::RectangleShape shadow(sf::Vector2f{ 17.f, 17.f });
                shadow.setPosition(sf::Vector2f{ shadow_p[i].x * 18.f, shadow_p[i].y * 18.f });
                shadow.setFillColor(sf::Color{ 255,255,255,50 });
                window.draw(shadow);

                sf::RectangleShape active(sf::Vector2f{ 17.f, 17.f });
                active.setPosition(sf::Vector2f{ a[i].x * 18.f, a[i].y * 18.f });
                active.setFillColor(colors[currentPieceType]);
                window.draw(active);
            }
            uiText.setString("Score: " + to_string(score) + "\nLevel: " + to_string(level));
            uiText.setPosition({ 210.f, 20.f });
            window.draw(uiText);

            if (currentState == PAUSED) {
                uiText.setString("PAUSED\n1. New Game\n5. Continue\n4. Exit");
                uiText.setPosition({ 100.f, 200.f });
                window.draw(uiText);
            }
        }
        else if (currentState == GAMEOVER) {
            uiText.setString("GAME OVER\nScore: " + to_string(score) + "\nPress 1 to Restart");
            uiText.setPosition({ 80.f, 200.f });
            window.draw(uiText);
        }
        window.display();
    }
    return 0;
}
