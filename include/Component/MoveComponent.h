#pragma once
#include "Component.h"

class MoveComponent : public Component {
public:
  MoveComponent(class GameActor *owner, int updateOrder = 10);
  void Update(float deltaTime) override;
  float GetAngularSpeed() const { return mAngularSpeed; }
  float GetForwardSpeed() const { return mForwardSpeed; }
  void SetAngularSpeed(float speed) { mAngularSpeed = speed; }
  void SetForwardSpeed(float speed) { mForwardSpeed = speed; }

private:
  // rotation, rad/s
  float mAngularSpeed;
  // forward movement (units/second)
  float mForwardSpeed;
};
