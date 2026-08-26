#include "game.h"
#include "raylib.h"
#include <print>

namespace Mega {

#define MAX_FRAME_SPEED 15
#define MIN_FRAME_SPEED 1

void Game::Init() {

  screenWidth = 800;
  screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "game");

  zero_idle = LoadTexture("assets/zero_idle.png");

  frameWidth = zero_idle.width / 6;
  frameHeight = zero_idle.height;

  sourceRec = {0.0f, 0.0f, float(frameWidth), float(frameHeight)};

  destRec = {screenWidth / 2.0f, screenHeight / 2.0f, frameWidth * 2.0f,
             frameHeight * 2.0f};

  origin = {float(frameWidth), float(frameHeight)};
  rotation = 0;

  SetTargetFPS(gameFps); // Magic Number, fix
}

void Game::Shutdown() {
  CloseWindow();
  std::println("Closed");
}

void Game::Update(float deltaTime) {
  frameCounter++;
  //
  // Magic number
  if (frameCounter >= (gameFps / framesSpeed)) {
    frameCounter = 0;
    currentFrame++;

    if (currentFrame > 5)
      currentFrame = 0;
    sourceRec.x = currentFrame * frameWidth;
  }

  if (IsKeyPressed(KEY_RIGHT))
    framesSpeed++;
  else if (IsKeyPressed(KEY_LEFT))
    framesSpeed--;

  if (framesSpeed > MAX_FRAME_SPEED)
    framesSpeed = MAX_FRAME_SPEED;
  else if (framesSpeed < MIN_FRAME_SPEED)
    framesSpeed = MIN_FRAME_SPEED;
  //---------------------------------------------------------------------
}

void Game::Draw() {
  BeginDrawing();

  ClearBackground(DARKGRAY);

  DrawTexture(zero_idle, 15, 40, WHITE);

  DrawRectangleLines(15, 40, zero_idle.width, zero_idle.height, LIME);
  DrawRectangleLines(15 + (int)sourceRec.x, 40 + (int)sourceRec.y,
                     (int)sourceRec.width, (int)sourceRec.height, RED);
  DrawTexturePro(zero_idle, sourceRec, destRec, origin, float(rotation), WHITE);

  DrawLine(int(destRec.x), 0, int(destRec.x), screenHeight,
           Color{39, 245, 187, 255});
  DrawLine(0, int(destRec.y), screenWidth, int(destRec.y),
           Color{39, 245, 187, 255});

  EndDrawing();
}

}; // namespace Mega

using namespace Mega;
int main(int argc, char *argv[]) {
  Game game{};

  game.Init();

  while (!WindowShouldClose()) {
    float deltaTime = GetFrameTime();

    game.Update(deltaTime);
    game.Draw();
  }

  game.Shutdown();
  return 0;
}
