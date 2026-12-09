#pragma once
#include "Component.h"
#include <raylib.h>

class SpriteComponent : public Component {
public:
  SpriteComponent(class GameActor *owner, int drawOrder = 100);
  ~SpriteComponent() override;
  virtual void Draw();
  virtual void SetTexture(Texture2D *texture);
  int GetDrawOrder() const { return mDrawOrder; }
  int GetTexHeight() const { return mTexture ? mTexture->height : 0; }
  int GetTexWidth() const { return mTexture ? mTexture->width : 0; }

protected:
  Texture2D *mTexture;
  Rectangle mSource;
  int mDrawOrder;
};
