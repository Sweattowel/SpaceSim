#pragma once

#include "../../olcPixelGameEngine.h"
#include "../Model/models.h"
#include "../../Helpers/Math/math.h"
#include <vector>

void HandleControls(olc::PixelGameEngine& Engine, Player& PlayerInfo, float fElapsedTime, std::vector<Object>& toDraw);