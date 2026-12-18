#include "Component/MoveComponent.h"
#include "Component/Component.h"
#include "Entities/GameActor.h"
#include <raylib.h>
#include <raymath.h>

MoveComponent::MoveComponent(class GameActor* owner, int updateOrder)
    : Component(owner),
      mAngularSpeed(0.0f),
      mForwardSpeed(0.0f) {}

void MoveComponent::Update(float deltaTime) {
  if (!FloatEquals(mAngularSpeed, 0.0f)) {
    float rot = mOwner->GetRotation();
    rot += mAngularSpeed * deltaTime;
  }

  if (!FloatEquals(mForwardSpeed, 0.0f)) {
    Vector2 pos = mOwner->GetPosition();
    pos += mOwner->GetForward() * mForwardSpeed * deltaTime;
    mOwner->SetPosition(pos);
  }
}
