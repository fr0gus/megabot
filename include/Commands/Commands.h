#include "Entities/GameActor.h"
#include <print>
#pragma once

class Command {
public:
  virtual ~Command() {};
  virtual void execute(){};
};

class JumpCommand : public Command {
public:
  void execute() override;
};
