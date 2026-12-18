#include "Entities/Player.h"
#include "Component/AnimSpriteComponent.h"
#include "Entities/GameActor.h"
#include "Types/SpriteTypes.h"
#include "game.h"
#include <algorithm>
#include <cstdint>
#include <raylib.h>

Player::Player(Game* game)
    : GameActor(game),
      mRightSpeed(0.0f),
      mDownSpeed(0.0f) {

  mAnimSprite = new AnimSpriteComponent(this);
  Texture2D* tex = game->GetTexture("assets/ciel.png");
  SpriteSheetMap* anim = game->GetSpriteSheet(tex, "assets/ciel.json");
  mAnimSprite->SetTexture(tex);
  mAnimSprite->SetAnimations(anim);
  mAnimSprite->SetAnimation("idle");
  mAnimSprite->SetAnimationFPS(12.0f);
}

void Player::UpdateActor(float deltaTime) {
  GameActor::UpdateActor(deltaTime);
  Vector2 currPos = GetPosition();
  Vector2 newPos = {currPos.x + (mRightSpeed * deltaTime),
                    currPos.y + (mDownSpeed * deltaTime)};
  SetPosition(newPos);
}

void Player::ProcessKeyboard() {
  /*std::vector<std::string> anims = mAnimSprite->GetAnimKeys();
  auto animIt =
      std::find(anims.begin(), anims.end(), mAnimSprite->GetCurrAnim());

  if (IsKeyPressed(KEY_RIGHT)) {
    if (animIt == anims.end() - 1) {
      animIt = anims.begin();
    } else {
      animIt++;
    }

    mAnimSprite->SetAnimation(*animIt);
  }*/
  mRightSpeed = 0.0f;
  mDownSpeed = 0.0f;

  if (IsKeyDown(KEY_D)) {
    mRightSpeed += 250.0f;
  }
  if (IsKeyDown(KEY_A)) {
    mRightSpeed -= 250.0f;
  }
  if (IsKeyDown(KEY_S)) {
    mDownSpeed += 300.0f;
  }
  if (IsKeyDown(KEY_W)) {
    mDownSpeed -= 300.0f;
  }
}
