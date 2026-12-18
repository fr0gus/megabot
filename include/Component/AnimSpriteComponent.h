#pragma once
#include "Component/SpriteComponent.h"
#include "Types/SpriteTypes.h"
#include <array>
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>

class AnimSpriteComponent : public SpriteComponent {
public:
  AnimSpriteComponent(class GameActor *owner, int drawOrder = 100);
  void Update(float deltaTime) override;
  void Draw() override;
  void SetAnimations(SpriteSheetMap *animSheet);
  void SetAnimation(std::string animKey);
  std::vector<std::string> GetAnimKeys();
  std::string GetCurrAnim() { return mCurrAnim; }
  float GetAnimFPS() const { return mAnimFps; }
  void SetAnimationFPS(float fps) { mAnimFps = fps; }

private:
  SpriteSheetMap *mSpriteSheet{nullptr};
  float mCurrFrame;
  float mAnimFps;
  std::string mCurrAnim;
};
