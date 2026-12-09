#pragma once

#include <bitset>
#include <cstdint>
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "Types/SpriteTypes.h"

class Game {
public:
  Game();
  bool Init();
  void RunLoop();
  void Shutdown();

  void AddActor(class GameActor *actor);
  void RemoveActor(class GameActor *actor);

  void AddSprite(class SpriteComponent *sprite);
  void RemoveSprite(class SpriteComponent *sprite);

  Texture2D *GetTexture(const std::string &fileName);
  SpriteSheetMap *GetSpriteSheet(Texture2D *texture,
                                 const std::string &fileName);

private:
  void ProcessInput();
  void UpdateGame(float deltaTime);
  void Render();
  void LoadData();
  void UnloadData();

  std::unordered_map<std::string, Texture2D> mTextures;
  std::unordered_map<Texture2D *, SpriteSheetMap> mSpriteSheets;

  bool mIsRunning;
  bool mUpdatingActos;

  static constexpr float SECONDS_PER_UPDATE{1.0f / 60.0f};

  std::vector<class SpriteComponent *> mSprites;
  std::vector<class GameActor *> mActors;
  std::vector<class GameActor *> mPendingActors;
  class Player *mPlayer = nullptr;
};
