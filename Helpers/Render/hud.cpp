#include "hud.h"

void DrawHud(olc::PixelGameEngine& engine, std::vector<Object>& Objects, Player& PlayerInfo)
{
    if (PlayerInfo.playerOptions[optionNames::ShowPlayerInfo].getResult() == "True")
    {
        std::vector<std::string> ToDrawStrings;

        ToDrawStrings.push_back( 
            "X:" + std::to_string(PlayerInfo.p_Camera.x) +
            "Y:" + std::to_string(PlayerInfo.p_Camera.y) +
            "Z:" + std::to_string(PlayerInfo.p_Camera.z)
        );
        
        ToDrawStrings.push_back("SC" + std::to_string(PlayerInfo.Scale));

        ToDrawStrings.push_back("DC:" + PlayerInfo.playerOptions[optionNames::DrawChoice].getResult());
        
        
        float height = engine.GetTextSize("S").y;

        for (size_t i = 0; i < ToDrawStrings.size(); i++)
        {
            std::string& str = ToDrawStrings[i];
            engine.DrawString(0.0f, (i * height) + (i * PlayerInfo.Scale), str, olc::WHITE, PlayerInfo.Scale);
        }
    }
}