#pragma once

#include <bitset>
#include <raylib.h>

namespace Mega {
class Game{
public:
  void Init();
  void Update( float deltaTime );
  void Shutdown();
  void Draw();
private:
  
  int screenWidth{};
  int screenHeight{};
  Texture2D zero_idle{};
  int frameWidth{};
  int frameHeight{};
  Rectangle sourceRec{};
  Rectangle destRec{};
  Vector2 origin{};

  int gameFps{60};
  int currentFrame{0};
  int frameCounter{0};
  int framesSpeed{8};
  float rotation{0.0f};
};

};
