#pragma once
#include "game.h"
#include <cmath>
#include <raylib.h>
#include <vector>

class GameActor {
public:
  enum State { EActive, EPaused, EDead };

  GameActor(class Game* game);

  void Update(float deltaTime);
  void UpdateComponents(float deltaTime);
  virtual void UpdateActor(float deltaTime);

  void ProcessInput();
  virtual void ActorInput();

  void SetState(State);
  const Vector2& GetPosition() const { return mPosition; }
  Vector2 GetForward() const {
    return Vector2(cosf(mRotation), sinf(mRotation));
  }
  void SetPosition(Vector2 position) { mPosition = position; }
  float GetScale() const { return mScale; }
  void SetScale(float scale) { mScale = scale; }
  float GetRotation() const { return mRotation; }
  void SetRotation(float rotation) { mRotation = rotation; }

  State GetState() const { return mState; }
  class Game* GetGame() { return mGame; }

  void AddComponent(class Component* component);
  void RemoveComponent(class Component* component);

  virtual ~GameActor();

private:
  State mState;
  Vector2 mPosition;
  float mScale;
  float mRotation;
  std::vector<class Component*> mComponents;

  class Game* mGame;
};
