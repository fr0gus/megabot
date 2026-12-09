#include "Component/Component.h"
#include "Entities/GameActor.h"
#include <raylib.h>

Component::Component(GameActor *owner, int updateOrder)
    : mOwner(owner), mUpdateOrder(updateOrder) {

  mOwner->AddComponent(this);
}

Component::~Component(){
  mOwner->RemoveComponent(this);
}

void Component::Update(float deltaTime){}
