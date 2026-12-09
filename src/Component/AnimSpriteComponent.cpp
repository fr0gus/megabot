#include "Component/AnimSpriteComponent.h"
#include "Component/SpriteComponent.h"
#include "Entities/GameActor.h"
#include "Types/SpriteTypes.h"
#include <nlohmann/json.hpp>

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

  mSource = mSpriteSheet->at(mCurrAnim)[static_cast<int>(mCurrFrame)];
}

void AnimSpriteComponent::SetAnimations(SpriteSheetMap *animSheet) {
  mSpriteSheet = animSheet;
  if (mSpriteSheet) {
    mCurrFrame = 0.0f;
  }

  mCurrAnim = mSpriteSheet->begin()->first;
}

void AnimSpriteComponent::SetAnimation(std::string animKey) {
  mCurrAnim = animKey;
}
