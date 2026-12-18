#include "Entities/GameActor.h"
#include <print>
#pragma once

class Command {
public:
  virtual ~Command() {};
  virtual void execute() {};
  virtual void ProcessInput() {};
};

class JumpCommand : public Command {
public:
  void execute() override;
};
