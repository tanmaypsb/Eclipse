#include <SFML/Graphics.hpp>
#include <SFML/System/NativeActivity.hpp>

#include <android/native_activity.h>
#include <android/asset_manager.h>
#include <android/log.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <vector>
#include <string>

using namespace sf;

// ======================================================
// GAME CONFIGURATION
// ======================================================

constexpr int WIDTH = 960;
constexpr int HEIGHT = 540;
constexpr int MAP_SIZE = 48;

constexpr float PI = 3.14159265f;
constexpr float FOV = PI / 3.f;

constexpr float MOVE_SPEED = 3.5f;
constexpr float LOOK_SENSITIVITY = 0.0045f;

constexpr int RAY_STEP = 2;
constexpr float RAY_DISTANCE_STEP = 0.02f;

enum GameState {
    MENU,
    PLAYING
};

int worldMap[MAP_SIZE][MAP_SIZE];

struct Door {
    int x, y;
    bool opening = false;
    float offset = 0.f;
};

struct Particle {
    float x, y, vx, vy, life;
    Color color;
};

struct RayHit {
    int type = 0;
    float distance = static_cast<float>(MAP_SIZE);
    float u = 0.f;
};

std::vector<Door> doors;
std::vector<Particle> particles;

// ======================================================
// ANDROID ASSET LOADING
// ======================================================

bool loadGameFont(Font& font, std::vector<unsigned char>& data) {
    ANativeActivity* activity = sf::getNativeActivity();

    if (!activity || !activity->assetManager)
        return false;

    AAsset* asset = AAssetManager_open(
            activity->assetManager,
            "tuffy.ttf",
            AASSET_MODE_STREAMING
    );

    if (!asset)
        return false;

    auto size = AAsset_getLength(asset);

    if (size <= 0) {
        AAsset_close(asset);
        return false;
    }

    data.resize(static_cast<std::size_t>(size));

    std::size_t offset = 0;

    while (offset < data.size()) {
        int count = AAsset_read(
                asset,
                data.data() + offset,
                data.size() - offset
        );

        if (count <= 0) {
            AAsset_close(asset);
            return false;
        }

        offset += static_cast<std::size_t>(count);
    }

    AAsset_close(asset);

    return font.loadFromMemory(data.data(), data.size());
}

// ======================================================
// WORLD GENERATION
// ======================================================

void generateMap() {
    for (int y = 0; y < MAP_SIZE; y++)
        for (int x = 0; x < MAP_SIZE; x++)
            worldMap[y][x] = 0;

    for (int i = 0; i < MAP_SIZE; i++) {
        worldMap[0][i] = 1;
        worldMap[MAP_SIZE - 1][i] = 1;
        worldMap[i][0] = 1;
        worldMap[i][MAP_SIZE - 1] = 1;
    }

    for (int x = 1; x < MAP_SIZE - 1; x++) {
        worldMap[16][x] = 1;
        worldMap[32][x] = 1;
    }

    for (int y = 1; y < MAP_SIZE - 1; y++) {
        worldMap[y][16] = 2;
        worldMap[y][32] = 3;
    }

    worldMap[16][16] = 1;
    worldMap[16][32] = 1;
    worldMap[32][16] = 1;
    worldMap[32][32] = 1;

    for (int dx : {8, 24, 40}) {
        worldMap[16][dx] = 4;
        worldMap[32][dx] = 4;
    }

    for (int dy : {8, 24, 40}) {
        worldMap[dy][16] = 4;
        worldMap[dy][32] = 4;
    }

    int py[] = {
            5,5,11,11,5,5,11,11,5,5,11,11,
            20,20,28,28,20,20,28,28,20,20,28,28,
            36,36,44,44,36,36,44,44,36,36,44,44
    };

    int px[] = {
            5,11,5,11,20,26,20,26,35,43,35,43,
            5,11,5,11,20,26,20,26,35,43,35,43,
            5,11,5,11,20,26,20,26,35,43,35,43
    };

    int pt[] = {
            1,1,1,1,2,2,2,2,3,3,3,3,
            2,2,2,2,3,3,3,3,1,1,1,1,
            3,3,3,3,1,1,1,1,2,2,2,2
    };

    for (int i = 0; i < 36; i++)
        worldMap[py[i]][px[i]] = pt[i];

    doors.clear();

    for (int y = 0; y < MAP_SIZE; y++)
        for (int x = 0; x < MAP_SIZE; x++)
            if (worldMap[y][x] == 4)
                doors.push_back({x, y});
}

// ======================================================
// GAME LOGIC
// ======================================================

void spawnEnemy(float& ex, float& ey) {
    while (true) {
        int cx = rand() % MAP_SIZE;
        int cy = rand() % MAP_SIZE;

        if (worldMap[cy][cx] == 0) {
            ex = cx + 0.5f;
            ey = cy + 0.5f;
            return;
        }
    }
}

void spawnBurst(float x, float y, Color color, int count) {
    for (int i = 0; i < count; i++) {
        float angle = (rand() % 360) * PI / 180.f;
        float speed = (rand() % 60) / 25.f + 0.3f;

        particles.push_back({
                                    x, y,
                                    cosf(angle) * speed,
                                    sinf(angle) * speed,
                                    0.18f + (rand() % 20) / 100.f,
                                    color
                            });
    }
}

bool doorPassable(int mx, int my) {
    for (const auto& door : doors) {
        if (door.x == mx && door.y == my)
            return door.offset > 0.8f;
    }

    return false;
}

bool canMove(float nx, float ny) {
    int mx = static_cast<int>(floorf(nx));
    int my = static_cast<int>(floorf(ny));

    if (mx < 0 || mx >= MAP_SIZE ||
        my < 0 || my >= MAP_SIZE)
        return false;

    int tile = worldMap[my][mx];

    if (tile == 0)
        return true;

    if (tile == 4)
        return doorPassable(mx, my);

    return false;
}

void interactDoor(float px, float py, float angle) {
    int tx = static_cast<int>(px + cosf(angle) * 1.2f);
    int ty = static_cast<int>(py + sinf(angle) * 1.2f);

    for (auto& door : doors) {
        if (door.x == tx && door.y == ty) {
            door.opening = !door.opening;
            break;
        }
    }
}

// ======================================================
// RAYCASTING ENGINE
// ======================================================

RayHit castRay(float px, float py, float angle) {
    float dx = cosf(angle);
    float dy = sinf(angle);

    float rx = px;
    float ry = py;

    for (float distance = RAY_DISTANCE_STEP;
         distance < MAP_SIZE;
         distance += RAY_DISTANCE_STEP) {

        rx += dx * RAY_DISTANCE_STEP;
        ry += dy * RAY_DISTANCE_STEP;

        int mx = static_cast<int>(floorf(rx));
        int my = static_cast<int>(floorf(ry));

        if (mx < 0 || mx >= MAP_SIZE ||
            my < 0 || my >= MAP_SIZE)
            break;

        int hit = worldMap[my][mx];

        if (hit == 0)
            continue;

        float wallU = fabsf(dx) > fabsf(dy)
                      ? ry - floorf(ry)
                      : rx - floorf(rx);

        if (hit == 4) {
            bool skip = false;

            for (const auto& door : doors) {
                if (door.x == mx &&
                    door.y == my &&
                    wallU < door.offset) {

                    skip = true;
                    break;
                }
            }

            if (skip)
                continue;
        }

        return {hit, distance, wallU};
    }

    return {};
}

// ======================================================
// PROCEDURAL WALL TEXTURES
// ======================================================

Color getBrickColor(float u, float v, float dist, int hitType) {
    constexpr float ROWS = 3.5f;
    constexpr float COLS = 1.8f;
    constexpr float MORTAR = 0.07f;

    int brickRow = static_cast<int>(v * ROWS);

    float bv = fmodf(v * ROWS, 1.f);
    float bu = fmodf(
            u * COLS + (brickRow & 1) * 0.5f,
            1.f
    );

    bool grout = bv < MORTAR || bu < MORTAR;

    float noise = fmodf(
            brickRow * 5.7f +
            floorf(u * COLS + (brickRow & 1) * 0.5f) * 11.3f,
            1.f
    );

    int n = static_cast<int>(noise * 28);
    float fog = std::max(0.04f, 1.f - dist * 0.048f);

    Color color;

    switch (hitType) {
        case 1:
            color = grout
                    ? Color(68, 60, 56)
                    : Color(168+n, 50+n/5, 32);
            break;

        case 2:
            color = grout
                    ? Color(50, 42, 32)
                    : Color(136+n, 72+n/4, 26);
            break;

        case 3:
            color = grout
                    ? Color(16, 52, 62)
                    : Color(26+n/3, 106+n, 126+n/2);
            break;

        default:
            int pv = 82 + static_cast<int>(
                    fmodf(u * 3.f, 1.f) * 38
            );

            color = Color(pv, pv+3, pv+8);
            break;
    }

    return Color(
            static_cast<Uint8>(std::min(255.f, color.r * fog)),
            static_cast<Uint8>(std::min(255.f, color.g * fog)),
            static_cast<Uint8>(std::min(255.f, color.b * fog))
    );
}

// ======================================================
// DRAWING UTILITIES
// ======================================================

void appendRectangle(
        VertexArray& vertices,
        float x, float y,
        float w, float h,
        Color color
) {
    Vector2f a(x, y);
    Vector2f b(x + w, y);
    Vector2f c(x + w, y + h);
    Vector2f d(x, y + h);

    // Triangle 1
    vertices.append(Vertex(a, color));
    vertices.append(Vertex(b, color));
    vertices.append(Vertex(c, color));

    // Triangle 2
    vertices.append(Vertex(a, color));
    vertices.append(Vertex(c, color));
    vertices.append(Vertex(d, color));
}

void drawRectangle(
        RenderWindow& window,
        float x, float y,
        float w, float h,
        Color color
) {
    RectangleShape shape(Vector2f(w, h));

    shape.setPosition(x, y);
    shape.setFillColor(color);

    window.draw(shape);
}

void drawText(
        RenderWindow& window,
        Font& font,
        const std::string& value,
        unsigned int size,
        float x, float y,
        Color color,
        bool centered = false
) {
    Text text(value, font, size);

    text.setFillColor(color);

    if (centered) {
        FloatRect bounds = text.getLocalBounds();

        text.setOrigin(
                bounds.left + bounds.width / 2.f,
                bounds.top + bounds.height / 2.f
        );
    }

    text.setPosition(x, y);
    window.draw(text);
}

void drawButton(
        RenderWindow& window,
        Font& font,
        const FloatRect& bounds,
        const std::string& label,
        Color color
) {
    RectangleShape button(
            Vector2f(bounds.width, bounds.height)
    );

    button.setPosition(bounds.left, bounds.top);
    button.setFillColor(color);
    button.setOutlineColor(Color(150, 200, 220, 160));
    button.setOutlineThickness(1.5f);

    window.draw(button);

    drawText(
            window, font, label, 21,
            bounds.left + bounds.width / 2.f,
            bounds.top + bounds.height / 2.f,
            Color::White, true
    );
}

void drawCircle(
        RenderWindow& window,
        Vector2f position,
        float radius,
        Color color,
        Color outline = Color::Transparent
) {
    CircleShape circle(radius);

    circle.setOrigin(radius, radius);
    circle.setPosition(position);
    circle.setFillColor(color);
    circle.setOutlineThickness(1.5f);
    circle.setOutlineColor(outline);

    window.draw(circle);
}

bool insideCircle(Vector2f p, Vector2f center, float radius) {
    float dx = p.x - center.x;
    float dy = p.y - center.y;

    return dx * dx + dy * dy <= radius * radius;
}

// ======================================================
// DISPLAY SCALING
// ======================================================

void configureView(RenderWindow& window) {
    Vector2u size = window.getSize();

    if (size.x == 0 || size.y == 0)
        return;

    View view(FloatRect(0.f, 0.f, WIDTH, HEIGHT));

    float screenRatio =
            static_cast<float>(size.x) / size.y;

    float gameRatio =
            static_cast<float>(WIDTH) / HEIGHT;

    float viewportWidth = 1.f;
    float viewportHeight = 1.f;

    if (screenRatio > gameRatio) {
        viewportWidth = gameRatio / screenRatio;
    } else {
        viewportHeight = screenRatio / gameRatio;
    }

    view.setViewport(FloatRect(
            (1.f - viewportWidth) / 2.f,
            (1.f - viewportHeight) / 2.f,
            viewportWidth,
            viewportHeight
    ));

    window.setView(view);
}

// ======================================================
// ANDROID APPLICATION ENTRY POINT
// ======================================================

int main(int argc, char* argv[]) {

    __android_log_print(
            ANDROID_LOG_INFO,
            "Eclipse",
            "Starting Eclipse Android"
    );

    srand(static_cast<unsigned int>(time(nullptr)));

    generateMap();

    GameState state = MENU;
    bool gameStarted = false;

    RenderWindow window(
            VideoMode::getDesktopMode(),
            "Eclipse",
            Style::Fullscreen
    );

    window.setFramerateLimit(60);

    configureView(window);

    // Font memory must remain valid while Font is in use.
    std::vector<unsigned char> fontData;
    Font font;

    if (!loadGameFont(font, fontData)) {
        __android_log_print(
                ANDROID_LOG_ERROR,
                "Eclipse",
                "Failed to load tuffy.ttf"
        );

        window.close();
        return 1;
    }

    // ==================================================
    // PLAYER
    // ==================================================

    float playerX = 2.5f;
    float playerY = 2.5f;
    float viewAngle = 0.f;

    float targetX;
    float targetY;

    spawnEnemy(targetX, targetY);

    float shootTimer = 1.f;
    float gameTime = 0.f;

    int score = 0;

    Clock frameClock;

    VertexArray wallVertices(Triangles);

    std::vector<float> zBuffer(
            WIDTH,
            static_cast<float>(MAP_SIZE)
    );

    // ==================================================
    // MOBILE CONTROL POSITIONS
    // ==================================================

    const Vector2f joystickCenter(110.f, HEIGHT - 105.f);
    const float joystickRadius = 70.f;

    const Vector2f fireCenter(WIDTH - 110.f, HEIGHT - 95.f);
    const float fireRadius = 55.f;

    const Vector2f useCenter(WIDTH - 110.f, HEIGHT - 220.f);
    const float useRadius = 42.f;

    const FloatRect pauseButton(18.f, 76.f, 110.f, 42.f);

    const FloatRect playButton(
            WIDTH / 2.f - 150.f, 275.f, 300.f, 58.f
    );

    const FloatRect quitButton(
            WIDTH / 2.f - 150.f, 355.f, 300.f, 58.f
    );

    int moveFinger = -1;
    int lookFinger = -1;
    int fireFinger = -1;

    Vector2f joystick(0.f, 0.f);
    Vector2f lastLookPosition(0.f, 0.f);

    auto resetControls = [&]() {
        moveFinger = -1;
        lookFinger = -1;
        fireFinger = -1;

        joystick = Vector2f(0.f, 0.f);
    };

    auto updateJoystick = [&](Vector2f position) {

        Vector2f direction = position - joystickCenter;

        float length = sqrtf(
                direction.x * direction.x +
                direction.y * direction.y
        );

        if (length < 8.f) {
            joystick = Vector2f(0.f, 0.f);
            return;
        }

        float magnitude = std::min(
                1.f,
                length / joystickRadius
        );

        joystick = direction / length * magnitude;
    };

    // ==================================================
    // MINIMAP GEOMETRY
    // ==================================================

    constexpr float MS = 3.f;

    const float MMAP_X = WIDTH - MAP_SIZE * MS - 12.f;
    const float MMAP_Y = 12.f;

    VertexArray minimap(Triangles);

    for (int my = 0; my < MAP_SIZE; my++) {
        for (int mx = 0; mx < MAP_SIZE; mx++) {

            int tile = worldMap[my][mx];

            if (tile == 0)
                continue;

            Color color =
                    tile == 4 ? Color::Yellow :
                    tile == 2 ? Color(138, 68, 26) :
                    tile == 3 ? Color(26, 108, 126) :
                    Color(76, 64, 60);

            appendRectangle(
                    minimap,
                    MMAP_X + mx * MS,
                    MMAP_Y + my * MS,
                    MS - 0.5f,
                    MS - 0.5f,
                    color
            );
        }
    }

    // ==================================================
    // MAIN GAME LOOP
    // ==================================================

    while (window.isOpen()) {

        float delta = std::min(
                frameClock.restart().asSeconds(),
                0.05f
        );

        gameTime += delta;
        shootTimer += delta;

        bool shootRequested = false;

        // ==============================================
        // TOUCH INPUT
        // ==============================================

        Event event;

        while (window.pollEvent(event)) {

            if (event.type == Event::Closed) {
                window.close();
                break;
            }

            if (event.type == Event::Resized) {
                configureView(window);
                resetControls();
            }

            if (event.type == Event::LostFocus) {
                state = MENU;
                resetControls();
            }

            if (event.type == Event::KeyPressed &&
                event.key.code == Keyboard::Escape) {

                if (state == PLAYING) {
                    state = MENU;
                    resetControls();
                } else {
                    window.close();
                }
            }

            // ------------------------------------------
            // Finger touches screen
            // ------------------------------------------

            if (event.type == Event::TouchBegan) {

                int finger =
                        static_cast<int>(event.touch.finger);

                Vector2f position = window.mapPixelToCoords(
                        Vector2i(event.touch.x, event.touch.y)
                );

                // Ignore touches outside the game viewport.
                if (!FloatRect(0.f, 0.f, WIDTH, HEIGHT)
                        .contains(position))
                    continue;

                if (state == MENU) {

                    if (playButton.contains(position)) {
                        state = PLAYING;
                        gameStarted = true;
                        resetControls();
                    }
                    else if (quitButton.contains(position)) {
                        window.close();
                    }

                    continue;
                }

                if (pauseButton.contains(position)) {
                    state = MENU;
                    resetControls();
                    continue;
                }

                if (insideCircle(
                        position, fireCenter, fireRadius)) {

                    if (fireFinger == -1) {
                        fireFinger = finger;
                        shootRequested = true;
                    }

                    continue;
                }

                if (insideCircle(
                        position, useCenter, useRadius)) {

                    interactDoor(playerX, playerY, viewAngle);
                    continue;
                }

                if (insideCircle(
                        position,
                        joystickCenter,
                        joystickRadius + 25.f)) {

                    if (moveFinger == -1) {
                        moveFinger = finger;
                        updateJoystick(position);
                    }

                    continue;
                }

                if (position.x > WIDTH * 0.5f &&
                    lookFinger == -1) {

                    lookFinger = finger;
                    lastLookPosition = position;
                }
            }

            // ------------------------------------------
            // Finger moves across screen
            // ------------------------------------------

            if (event.type == Event::TouchMoved &&
                state == PLAYING) {

                int finger =
                        static_cast<int>(event.touch.finger);

                Vector2f position = window.mapPixelToCoords(
                        Vector2i(event.touch.x, event.touch.y)
                );

                if (finger == moveFinger) {
                    updateJoystick(position);
                }

                if (finger == lookFinger) {

                    float dx =
                            position.x - lastLookPosition.x;

                    viewAngle += dx * LOOK_SENSITIVITY;

                    viewAngle = std::remainder(
                            viewAngle,
                            2.f * PI
                    );

                    lastLookPosition = position;
                }
            }

            // ------------------------------------------
            // Finger released
            // ------------------------------------------

            if (event.type == Event::TouchEnded) {

                int finger =
                        static_cast<int>(event.touch.finger);

                if (finger == moveFinger) {
                    moveFinger = -1;
                    joystick = Vector2f(0.f, 0.f);
                }

                if (finger == lookFinger)
                    lookFinger = -1;

                if (finger == fireFinger)
                    fireFinger = -1;
            }
        }

        if (!window.isOpen())
            break;

        // ==============================================
        // MAIN MENU
        // ==============================================

        if (state == MENU) {

            window.clear(Color::Black);

            drawRectangle(
                    window, 0, 0, WIDTH, HEIGHT,
                    Color(4, 4, 16)
            );

            for (int x = 0; x < WIDTH; x += 40) {

                int alpha = 30 + static_cast<int>(
                        20 * sinf(gameTime + x * 0.01f)
                );

                drawRectangle(
                        window, x, 0, 1, HEIGHT,
                        Color(0, 80, 120, alpha)
                );
            }

            for (int y = 0; y < HEIGHT; y += 40) {

                int alpha = 30 + static_cast<int>(
                        20 * sinf(gameTime + y * 0.01f)
                );

                drawRectangle(
                        window, 0, y, WIDTH, 1,
                        Color(0, 80, 120, alpha)
                );
            }

            int titleColor = 180 + static_cast<int>(
                    60 * sinf(gameTime * 1.5f)
            );

            drawText(
                    window, font,
                    "ECLIPSE", 76,
                    WIDTH / 2.f, 95.f,
                    Color(titleColor, 230, 255),
                    true
            );

            drawText(
                    window, font,
                    "RAYCASTING ENGINE", 19,
                    WIDTH / 2.f, 165.f,
                    Color(100, 180, 200),
                    true
            );

            drawRectangle(
                    window,
                    WIDTH / 2.f - 150.f,
                    192.f, 300.f, 1.f,
                    Color(0, 160, 200, 150)
            );

            drawText(
                    window, font,
                    "Joystick to move  |  Swipe to look",
                    15, WIDTH / 2.f, 220.f,
                    Color(150, 170, 190), true
            );

            drawButton(
                    window, font, playButton,
                    gameStarted ? "RESUME" : "PLAY",
                    Color(20, 90, 40, 220)
            );

            drawButton(
                    window, font, quitButton,
                    "QUIT",
                    Color(100, 20, 20, 220)
            );

            drawText(
                    window, font,
                    "ANDROID EDITION",
                    13, WIDTH / 2.f, HEIGHT - 35.f,
                    Color(90, 100, 130), true
            );

            window.display();
            continue;
        }

        // ==============================================
        // UPDATE DOORS
        // ==============================================

        for (auto& door : doors) {

            if (door.opening) {
                door.offset = std::min(
                        1.f, door.offset + 2.f * delta
                );
            } else {
                door.offset = std::max(
                        0.f, door.offset - 2.f * delta
                );
            }
        }

        // ==============================================
        // UPDATE PARTICLES
        // ==============================================

        for (auto& particle : particles) {

            particle.x += particle.vx * delta;
            particle.y += particle.vy * delta;
            particle.life -= delta;
        }

        particles.erase(
                std::remove_if(
                        particles.begin(),
                        particles.end(),
                        [](const Particle& particle) {
                            return particle.life <= 0.f;
                        }
                ),
                particles.end()
        );

        // ==============================================
        // PLAYER MOVEMENT
        // ==============================================

        float forward = -joystick.y;
        float strafe = joystick.x;

        float speed = MOVE_SPEED * delta;

        float moveX =
                (cosf(viewAngle) * forward -
                 sinf(viewAngle) * strafe) * speed;

        float moveY =
                (sinf(viewAngle) * forward +
                 cosf(viewAngle) * strafe) * speed;

        if (canMove(playerX + moveX, playerY))
            playerX += moveX;

        if (canMove(playerX, playerY + moveY))
            playerY += moveY;

        // ==============================================
        // SHOOTING
        // ==============================================

        if ((fireFinger != -1 || shootRequested) &&
            shootTimer > 0.25f) {

            shootTimer = 0.f;

            RayHit hit = castRay(
                    playerX, playerY, viewAngle
            );

            float dx = targetX - playerX;
            float dy = targetY - playerY;

            float enemyDistance = sqrtf(dx*dx + dy*dy);

            float enemyAngle = std::remainder(
                    atan2f(dy, dx) - viewAngle,
                    2.f * PI
            );

            if (fabsf(enemyAngle) < 0.06f &&
                enemyDistance < hit.distance + 0.4f) {

                spawnBurst(
                        targetX, targetY,
                        Color(210, 20, 210), 3
                );

                score++;

                spawnEnemy(targetX, targetY);

            } else if (hit.type != 0) {

                spawnBurst(
                        playerX + cosf(viewAngle) * hit.distance,
                        playerY + sinf(viewAngle) * hit.distance,
                        Color(195, 170, 85), 2
                );
            }
        }

        // ==============================================
        // RENDER CEILING AND FLOOR
        // ==============================================

        window.clear(Color::Black);

        drawRectangle(
                window, 0, 0,
                WIDTH, HEIGHT / 2.f,
                Color(8, 8, 24)
        );

        drawRectangle(
                window, 0, HEIGHT / 2.f,
                WIDTH, HEIGHT / 2.f,
                Color(14, 11, 9)
        );

        // ==============================================
        // RENDER RAYCASTED WALLS
        // ==============================================

        wallVertices.clear();

        std::fill(
                zBuffer.begin(),
                zBuffer.end(),
                static_cast<float>(MAP_SIZE)
        );

        for (int col = 0; col < WIDTH; col += RAY_STEP) {

            float rayAngle =
                    viewAngle - FOV * 0.5f +
                    FOV * (col + RAY_STEP * 0.5f) / WIDTH;

            RayHit hit = castRay(
                    playerX,
                    playerY,
                    rayAngle
            );

            if (hit.type == 0)
                continue;

            float distance =
                    hit.distance * cosf(rayAngle - viewAngle);

            distance = std::max(0.001f, distance);

            int columnWidth = std::min(
                    RAY_STEP,
                    WIDTH - col
            );

            for (int i = 0; i < columnWidth; i++)
                zBuffer[col + i] = distance;

            int wallHeight = std::min(
                    HEIGHT,
                    static_cast<int>(
                            HEIGHT / (distance + 0.001f)
                    )
            );

            int top = std::max(
                    0, HEIGHT / 2 - wallHeight / 2
            );

            int bottom = std::min(
                    HEIGHT,
                    HEIGHT / 2 + wallHeight / 2
            );

            for (int row = top; row < bottom; row += 4) {

                int rowEnd = std::min(row + 4, bottom);

                float v =
                        static_cast<float>(
                                row - (HEIGHT / 2 - wallHeight / 2)
                        ) / wallHeight;

                v = std::clamp(v, 0.f, 0.999f);

                Color color = getBrickColor(
                        hit.u, v, distance, hit.type
                );

                appendRectangle(
                        wallVertices,
                        static_cast<float>(col),
                        static_cast<float>(row),
                        static_cast<float>(columnWidth),
                        static_cast<float>(rowEnd - row),
                        color
                );
            }
        }

        window.draw(wallVertices);

        // ==============================================
        // RENDER TARGET
        // ==============================================

        {
            float dx = targetX - playerX;
            float dy = targetY - playerY;

            float distance = sqrtf(dx*dx + dy*dy);

            float angle = std::remainder(
                    atan2f(dy, dx) - viewAngle,
                    2.f * PI
            );

            if (fabsf(angle) < FOV * 0.5f) {

                float screenX =
                        (angle + FOV * 0.5f) / FOV * WIDTH;

                float perpendicularDistance =
                        distance * cosf(angle);

                int column = std::clamp(
                        static_cast<int>(screenX),
                        0, WIDTH - 1
                );

                if (perpendicularDistance <
                    zBuffer[column] + 0.3f) {

                    float size =
                            HEIGHT / (perpendicularDistance + 0.1f);

                    int pulse = 155 + static_cast<int>(
                            95 * sinf(gameTime * 8.f)
                    );

                    drawCircle(
                            window,
                            Vector2f(screenX, HEIGHT * 0.5f),
                            std::min(100.f, size / 3.5f),
                            Color(pulse, 45, 255, 205)
                    );
                }
            }
        }

        // ==============================================
        // RENDER PARTICLES
        // ==============================================

        for (const auto& particle : particles) {

            float dx = particle.x - playerX;
            float dy = particle.y - playerY;

            float distance = std::max(
                    0.05f,
                    sqrtf(dx*dx + dy*dy)
            );

            float angle = std::remainder(
                    atan2f(dy, dx) - viewAngle,
                    2.f * PI
            );

            if (fabsf(angle) < FOV * 0.5f) {

                float screenX =
                        (angle + FOV * 0.5f) / FOV * WIDTH;

                float size = std::clamp(
                        6.f / distance, 1.5f, 50.f
                );

                drawRectangle(
                        window, screenX, HEIGHT * 0.5f,
                        size, size,
                        Color(
                                particle.color.r,
                                particle.color.g,
                                particle.color.b,
                                static_cast<Uint8>(
                                        std::clamp(
                                                particle.life * 500.f,
                                                0.f, 255.f
                                        )
                                )
                        )
                );
            }
        }

        // ==============================================
        // DOOR INTERACTION HINT
        // ==============================================

        {
            int tx = static_cast<int>(
                    playerX + cosf(viewAngle) * 1.2f
            );

            int ty = static_cast<int>(
                    playerY + sinf(viewAngle) * 1.2f
            );

            if (tx >= 0 && tx < MAP_SIZE &&
                ty >= 0 && ty < MAP_SIZE &&
                worldMap[ty][tx] == 4) {

                drawText(
                        window, font,
                        "TAP USE TO OPEN / CLOSE",
                        16, WIDTH / 2.f, HEIGHT - 35.f,
                        Color::Yellow, true
                );
            }
        }

        // ==============================================
        // CROSSHAIR
        // ==============================================

        drawRectangle(
                window,
                WIDTH / 2.f - 9.f,
                HEIGHT / 2.f - 1.f,
                19.f, 2.f,
                Color(235, 235, 235, 185)
        );

        drawRectangle(
                window,
                WIDTH / 2.f - 1.f,
                HEIGHT / 2.f - 9.f,
                2.f, 19.f,
                Color(235, 235, 235, 185)
        );

        // ==============================================
        // WEAPON RENDERING
        // ==============================================

        bool moving =
                fabsf(joystick.x) > 0.05f ||
                fabsf(joystick.y) > 0.05f;

        float bob = moving
                    ? sinf(gameTime * 10.f) * 4.5f
                    : 0.f;

        float gx = WIDTH * 0.47f;
        float gy = HEIGHT * 0.65f + bob;

        drawRectangle(
                window, gx, gy,
                158.f, 11.f,
                Color(36, 38, 42)
        );

        drawRectangle(
                window, gx + 8.f, gy - 7.f,
                122.f, 20.f,
                Color(50, 54, 58)
        );

        drawRectangle(
                window, gx + 52.f, gy - 4.f,
                26.f, 9.f,
                Color(26, 26, 30)
        );

        drawRectangle(
                window, gx + 88.f, gy + 13.f,
                40.f, 62.f,
                Color(28, 24, 22)
        );

        for (int i = 0; i < 5; i++) {

            drawRectangle(
                    window,
                    gx + 90.f,
                    gy + 18.f + i * 8.f,
                    36.f, 1.f,
                    Color(42, 38, 36)
            );
        }

        drawRectangle(
                window, gx + 78.f, gy + 13.f,
                30.f, 4.f,
                Color(40, 38, 36)
        );

        drawRectangle(
                window, gx + 149.f, gy - 6.f,
                3.f, 6.f,
                Color(185, 185, 190)
        );

        if (shootTimer < 0.055f) {

            float fade = 1.f - shootTimer / 0.055f;

            drawCircle(
                    window,
                    Vector2f(gx + 157.f, gy + 5.f),
                    12.f,
                    Color(
                            255, 195, 65,
                            static_cast<Uint8>(fade * 160.f)
                    )
            );
        }

        // ==============================================
        // MINIMAP
        // ==============================================

        drawRectangle(
                window,
                MMAP_X - 3.f,
                MMAP_Y - 3.f,
                MAP_SIZE * MS + 6.f,
                MAP_SIZE * MS + 6.f,
                Color(0, 0, 0, 145)
        );

        window.draw(minimap);

        Vector2f playerMapPosition(
                MMAP_X + playerX * MS,
                MMAP_Y + playerY * MS
        );

        drawCircle(
                window,
                playerMapPosition,
                MS * 0.9f,
                Color::Green
        );

        RectangleShape direction(
                Vector2f(MS * 3.f, MS * 0.5f)
        );

        direction.setOrigin(0, MS * 0.25f);
        direction.setPosition(playerMapPosition);
        direction.setRotation(viewAngle * 180.f / PI);
        direction.setFillColor(Color::Green);

        window.draw(direction);

        // ==============================================
        // SCORE AND HUD
        // ==============================================

        drawText(
                window, font,
                "SCORE: " + std::to_string(score),
                23, 18.f, 15.f,
                Color::Cyan
        );

        drawButton(
                window, font,
                pauseButton,
                "PAUSE",
                Color(30, 45, 65, 170)
        );

        // ==============================================
        // TOUCHSCREEN JOYSTICK
        // ==============================================

        drawCircle(
                window,
                joystickCenter,
                joystickRadius,
                Color(100, 120, 140, 65),
                Color(190, 210, 230, 150)
        );

        drawCircle(
                window,
                joystickCenter + joystick * joystickRadius,
                27.f,
                Color(150, 180, 200, 145)
        );

        // ==============================================
        // FIRE BUTTON
        // ==============================================

        drawCircle(
                window,
                fireCenter,
                fireRadius,
                fireFinger != -1
                ? Color(220, 60, 60, 190)
                : Color(160, 45, 45, 110),
                Color(240, 130, 130, 190)
        );

        drawText(
                window, font,
                "FIRE", 19,
                fireCenter.x, fireCenter.y,
                Color::White, true
        );

        // ==============================================
        // INTERACTION BUTTON
        // ==============================================

        drawCircle(
                window,
                useCenter,
                useRadius,
                Color(40, 90, 130, 130),
                Color(130, 190, 220, 180)
        );

        drawText(
                window, font,
                "USE", 17,
                useCenter.x, useCenter.y,
                Color::White, true
        );

        window.display();
    }

    return 0;
}