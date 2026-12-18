#include "game.h"
#include "Component/BGSpriteComponent.h"
#include "Component/Component.h"
#include "Component/SpriteComponent.h"
#include "Entities/GameActor.h"
#include "Entities/Player.h"
#include "nlohmann/json.hpp"
#include "raylib.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <print>
#include <vector>

using namespace nlohmann;

Game::Game()
    : mIsRunning(true),
      mUpdatingActos(false) {}

bool Game::Init() {
  InitWindow(1920, 1080, "MegaClone");

  if (!IsWindowReady()) {
    TraceLog(LOG_ERROR, "Unable to initialize Window");
    return false;
  }

  SetTargetFPS(60);
  LoadData();
  return true;
}

void Game::RunLoop() {
  float lag = 0.0f;
  while (mIsRunning) {
    float deltaTime = GetFrameTime();
    deltaTime = std::min(deltaTime, 0.05f);
    lag += deltaTime;
    ProcessInput();

    while (lag >= SECONDS_PER_UPDATE) {
      UpdateGame(SECONDS_PER_UPDATE);
      lag -= SECONDS_PER_UPDATE;
    }

    Render();
  }
}

void Game::ProcessInput() {
  if (WindowShouldClose()) {
    mIsRunning = false;
  }
}

void Game::UpdateGame(float deltaTime) {
  mUpdatingActos = true;

  for (auto actor : mActors) {
    actor->Update(deltaTime);
  }

  mUpdatingActos = false;

  for (auto pending : mPendingActors) {
    mActors.emplace_back(pending);
  }

  mPendingActors.clear();

  std::vector<GameActor*> deadActors;

  for (auto actor : mActors) {
    if (actor->GetState() == GameActor::EDead) {
      deadActors.emplace_back(actor);
    }
  }

  for (auto actor : deadActors) {
    delete actor;
  }
}

void Game::Render() {
  BeginDrawing();

  ClearBackground(DARKGRAY);

  for (auto sprite : mSprites) {
    sprite->Draw();
  }

  EndDrawing();
}

void Game::LoadData() {
  mPlayer = new Player(this);
  mPlayer->SetPosition(Vector2(300.0f, 384.0f));
  int virtualHeight = 270;
  mPlayer->SetScale(GetScreenHeight() / virtualHeight);

  GameActor* temp = new GameActor(this);
  BGSpriteComponent* bg = new BGSpriteComponent(temp);

  bg->SetTexture(GetTexture("assets/lab_bg/lab_far.png"));
  bg->SetScrollSpeed(10.0f);

  bg = new BGSpriteComponent(temp);
  bg->SetTexture(GetTexture("assets/lab_bg/lab_mid.png"));
  bg->SetPosition({bg->GetPosition().x, bg->GetPosition().y - 40});
  bg->SetScrollSpeed(30.0f);

  bg = new BGSpriteComponent(temp);
  bg->SetTexture(GetTexture("assets/lab_bg/lab_mid.png"));
  bg->SetPosition({bg->GetPosition().x, bg->GetPosition().y - 32});
  bg->SetScrollSpeed(50.0f);
}

void Game::UnloadData() {

  // Delete all actors, need different style loop because ~GameActors calls
  // RemoveActor()
  while (!mActors.empty()) {
    delete mActors.back();
  }

  for (auto i : mTextures) {
    UnloadTexture(i.second);
  }
  mTextures.clear();
}

Texture2D* Game::GetTexture(const std::string& fileName) {
  auto iter = mTextures.find(fileName);
  if (iter != mTextures.end()) {
    return &iter->second;
  } else {
    Texture2D texture = LoadTexture(fileName.c_str());
    if (texture.id <= 0) {
      TraceLog(LOG_ERROR, "%s : Failed to load texture: %s",
               GetWorkingDirectory(), fileName.c_str());
      return nullptr;
    }

    auto [insertedIt, success] = mTextures.emplace(fileName, texture);
    return &insertedIt->second;
  }
}

SpriteSheetMap* Game::GetSpriteSheet(Texture2D* texture,
                                     const std::string& fileName) {
  auto iter = mSpriteSheets.find(texture);

  if (iter != mSpriteSheets.end()) {
    return &iter->second;
  }

  std::ifstream f(fileName);
  if (!f.is_open()) {
    TraceLog(LOG_ERROR, "Failed to open json");
    return nullptr;
  }
  json data = json::parse(f);

  SpriteSheetMap map;
  for (auto i : data["meta"]["frameTags"]) {
    std::vector<Rectangle> animation;
    for (auto j = i["from"].get<int>(); j <= i["to"].get<int>(); ++j) {
      json frame_data = data["frames"][j]["frame"];

      animation.emplace_back(frame_data["x"], frame_data["y"], frame_data["w"],
                             frame_data["h"]);
    }

    map.emplace(i["name"], animation);
    // TODO add check for successful insertgame
  }
  auto [insertedIt, success] = mSpriteSheets.emplace(texture, std::move(map));
  for (const auto [key, value] : mSpriteSheets) {
    TraceLog(LOG_INFO, "Key:%s", key);
  }

  return &insertedIt->second;
}

void Game::Shutdown() {
  UnloadData();
  CloseWindow();
  std::println("Closed");
}

void Game::AddActor(GameActor* actor) {
  if (mUpdatingActos) {
    mPendingActors.emplace_back(actor);
  } else {
    mActors.emplace_back(actor);
  }
}

void Game::RemoveActor(GameActor* actor) {
  auto it = std::find(mPendingActors.begin(), mPendingActors.end(), actor);

  if (it != mPendingActors.end()) {
    std::iter_swap(it, mPendingActors.end() - 1);
    mPendingActors.pop_back();
  }

  it = std::find(mActors.begin(), mActors.end(), actor);

  if (it != mActors.end()) {
    std::iter_swap(it, mActors.end() - 1);
    mActors.pop_back();
  }
}

void Game::AddSprite(SpriteComponent* sprite) {
  int myDrawOrder = sprite->GetDrawOrder();
  auto it = mSprites.begin();

  for (; it != mSprites.end(); ++it) {
    if (myDrawOrder < (*it)->GetDrawOrder()) {
      break;
    }
  }

  mSprites.insert(it, sprite);
}

void Game::RemoveSprite(SpriteComponent* sprite) {
  auto it = std::find(mSprites.begin(), mSprites.end(), sprite);
  mSprites.erase(it);
}
