#include "Entities/Player.h"
#include "Component/AnimSpriteComponent.h"
#include "Entities/GameActor.h"
#include "Types/SpriteTypes.h"
#include "game.h"
#include <cstdint>
#include <raylib.h>

Player::Player(Game *game)
    : GameActor(game),
      mRightSpeed(0.0f),
      mDownSpeed(0.0f) {

  mAnimSprite = new AnimSpriteComponent(this);
  Texture2D *tex = game->GetTexture("assets/zero_sprites.png");
  SpriteSheetMap *anim = game->GetSpriteSheet(tex, "assets/zero_sprites.json");
  mAnimSprite->SetTexture(tex);
  mAnimSprite->SetAnimations(anim);
  mAnimSprite->SetAnimation("Idle");
}

void Player::UpdateActor(float deltaTime) {
  GameActor::UpdateActor(deltaTime);
  Vector2 pos = GetPosition();
  pos.x += mRightSpeed * deltaTime;
  pos.y += mDownSpeed * deltaTime;
}
