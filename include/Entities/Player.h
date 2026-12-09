#pragma once
#include "Component/AnimSpriteComponent.h"
#include "GameActor.h"
#include <raylib.h>

class Player : public GameActor {
public:
  Player(class Game *game);
  void UpdateActor(float deltaTime) override;
  void ProcessKeyboard(std::uint8_t key);
  float GetRightSpeed() const { return mRightSpeed; }
  float GetDownSpeed() const { return mRightSpeed; }

private:
  class AnimSpriteComponent *mAnimSprite{nullptr};
  float mRightSpeed;
  float mDownSpeed;
};
