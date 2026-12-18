#include "Component/AnimSpriteComponent.h"
#include "Component/SpriteComponent.h"
#include "Entities/GameActor.h"
#include "Types/SpriteTypes.h"
#include <nlohmann/json.hpp>
#include <raylib.h>
#include <vector>

AnimSpriteComponent::AnimSpriteComponent(GameActor *owner, int drawOrder)
    : SpriteComponent(owner, drawOrder),
      mCurrFrame(0.0f),
      mAnimFps(24.0f) {}

void AnimSpriteComponent::Update(float deltaTime) {
  SpriteComponent::Update(deltaTime);
  if (mSpriteSheet) {
    mCurrFrame += mAnimFps * deltaTime;
  }

  while (mCurrFrame >= mSpriteSheet->at(mCurrAnim).size()) {
    mCurrFrame -= mSpriteSheet->at(mCurrAnim).size();
  }
}

void AnimSpriteComponent::Draw() {
  Rectangle source = (*mSpriteSheet)[mCurrAnim][static_cast<int>(mCurrFrame)];
  Rectangle destRec;

  destRec.width = static_cast<float>(source.width * mOwner->GetScale());
  destRec.height = static_cast<float>(source.height * mOwner->GetScale());
  destRec.x = static_cast<float>(mOwner->GetPosition().x);
  destRec.y = static_cast<float>(mOwner->GetPosition().y);

  Vector2 origin{static_cast<float>(destRec.width / 2),
                 static_cast<float>(destRec.height / 2)};

  DrawTexturePro(*mTexture, source, destRec, origin, mOwner->GetRotation(),
                 WHITE);
}

void AnimSpriteComponent::SetAnimations(SpriteSheetMap *animSheet) {
  mSpriteSheet = animSheet;
  if (mSpriteSheet) {
    mCurrFrame = 0.0f;
  }

  mCurrAnim = mSpriteSheet->begin()->first;
}

void AnimSpriteComponent::SetAnimation(std::string animKey) {
  if (animKey == mCurrAnim) {
    return;
  }

  mCurrFrame = 0;
  mCurrAnim = animKey;
}

std::vector<std::string> AnimSpriteComponent::GetAnimKeys() {
  std::vector<std::string> keys;
  for (auto it : *mSpriteSheet) {
    keys.push_back(it.first);
  }

  return keys;
}
