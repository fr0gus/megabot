#include "Component/BGSpriteComponent.h"
#include "Component/SpriteComponent.h"
#include "Entities/GameActor.h"
#include "game.h"
#include <raylib.h>

BGSpriteComponent::BGSpriteComponent(class GameActor *owner, int drawOrder)
    : SpriteComponent(owner, drawOrder),
      mScrollSpeed(0.0f),
      mPosition(0.0f, 0.0f) {}

void BGSpriteComponent::Update(float deltaTime) {
  mPosition.x -= mScrollSpeed * deltaTime;

  if (mPosition.x <= -mTexture->width) {
    mPosition.x += mTexture->width;
  }
}

void BGSpriteComponent::Draw() {

  DrawTextureEx(*mTexture, mPosition, 0.0f, mOwner->GetScale(), WHITE);
  DrawTextureEx(*mTexture,
                (Vector2){mTexture->width + mPosition.x, mPosition.y}, 0.0f,
                mOwner->GetScale(), WHITE);
}
