#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "raylib.h"

using SpriteSheetMap = std::pmr::unordered_map<std::string, std::vector<Rectangle>>;
