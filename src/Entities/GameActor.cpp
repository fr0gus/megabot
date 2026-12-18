#include "Entities/GameActor.h"
#include "Component/Component.h"
#include "game.h"
#include <algorithm>
#include <raylib.h>

GameActor::GameActor(Game* game)
    : mState(EActive),
      mPosition({0.0f, 0.0f}),
      mRotation(0.0f),
      mScale(1.0f),
      mGame(game) {

  mGame->AddActor(this);
}

GameActor::~GameActor() {
  mGame->RemoveActor(this);
  //~Component calls Remove Component, need a different style loop

  while (!mComponents.empty()) {
    delete mComponents.back();
  }
}

void GameActor::Update(float deltaTime) {

  if (mState == EActive) {
    UpdateComponents(deltaTime);
    UpdateActor(deltaTime);
  }
}

void GameActor::UpdateComponents(float deltaTime) {
  for (auto comp : mComponents) {
    comp->Update(deltaTime);
  }
}

void GameActor::UpdateActor(float deltaTime) {}

void GameActor::ProcessInput() {
  if (mState == EActive) {
    for (auto comp : mComponents) {
      comp->ProcessInput();
    }
  }
}

void GameActor::AddComponent(Component* component) {
  // Find the insertion point in the sorted vector
  // (The first element with a order higher than me)
  int myOrder = component->GetUpdateOrder();
  auto iter = mComponents.begin();
  for (; iter != mComponents.end(); ++iter) {
    if (myOrder < (*iter)->GetUpdateOrder()) {
      break;
    }
  }

  mComponents.insert(iter, component);
}

void GameActor::RemoveComponent(Component* component) {
  auto iter = std::find(mComponents.begin(), mComponents.end(), component);
  if (iter != mComponents.end()) {
    mComponents.erase(iter);
  }
}
