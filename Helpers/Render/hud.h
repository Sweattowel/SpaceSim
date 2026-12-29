#pragma once

#include <vector>

#include "../../../SpaceSim/olcPixelGameEngine.h"
#include "../../Helpers/Model/models.h"

struct hudItem
{
    std::string HudItemValue = "NULL";
    
    float xPos = 0.0f;
    float yPos = 0.0f;
};

void DrawHud(olc::PixelGameEngine& engine, std::vector<Object>& Objects, Player& PlayerInfo);