#pragma once
#include <raylib.h>

class Component {
public:
  Component(class GameActor* owner, int updateOrder = 100);
  virtual ~Component();
  virtual void Update(float deltaTime);
  virtual void ProcessInput() {};
  int GetUpdateOrder() const { return mUpdateOrder; }

protected:
  class GameActor* mOwner;
  int mUpdateOrder;
};
