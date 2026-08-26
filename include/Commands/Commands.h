#include "Entities/GameActor.h"
#pragma once

class Command {
public:
  virtual ~Command() {}
  virtual void execute() = 0;
};

class JumpCommand : public Command {
public:
  virtual void execute(GameActor& actor) override { actor.jump()};
};
