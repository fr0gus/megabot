#include "Component/SpriteComponent.h"
#include "Component/Component.h"
#include "Entities/GameActor.h"
#include "game.h"
#include <raylib.h>

SpriteComponent::SpriteComponent(GameActor *owner, int drawOrder)
    : Component(owner),
      mTexture{0},
      mDrawOrder(drawOrder),
      mSource(0) {

  mOwner->GetGame()->AddSprite(this);
}

SpriteComponent::~SpriteComponent() { mOwner->GetGame()->RemoveSprite(this); }

void SpriteComponent::SetTexture(Texture2D *texture) {
  mTexture = texture;
  mSource = {0, 0, static_cast<float>(texture->width),
             static_cast<float>(texture->height)};
}

void SpriteComponent::Draw() {
  if (!mTexture) {
    return;
  }

  Rectangle destRec;

  destRec.width = static_cast<float>(mTexture->width * mOwner->GetScale());
  destRec.height = static_cast<float>(mTexture->height * mOwner->GetScale());
  destRec.x = static_cast<float>(mOwner->GetPosition().x);
  destRec.y = static_cast<float>(mOwner->GetPosition().y);

  Vector2 origin{static_cast<float>(destRec.width / 2),
                 static_cast<float>(destRec.height / 2)};

  DrawTexturePro(*mTexture, mSource, destRec, origin, mOwner->GetRotation(),
                 WHITE);
}
