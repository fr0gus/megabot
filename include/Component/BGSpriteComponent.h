#pragma once
#include "SpriteComponent.h"
#include <raylib.h>

class BGSpriteComponent : public SpriteComponent {
public:
  BGSpriteComponent(class GameActor *owner, int drawOrder = 10);
  void Update(float deltaTime) override;
  void Draw() override;
  void SetScrollSpeed(float speed) { mScrollSpeed = speed; }
  void SetPosition(Vector2 pos) { mPosition = pos; }
  Vector2 GetPosition() { return mPosition; }
  float GetScrollSpeed() const { return mScrollSpeed; }

private:
  float mScrollSpeed;
  Vector2 mPosition;
};
