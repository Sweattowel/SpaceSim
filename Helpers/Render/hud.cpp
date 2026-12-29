#include "hud.h"
#include <string>

void DrawHud(olc::PixelGameEngine& engine, std::vector<Object>& Objects, Player& PlayerInfo)
{
    if (PlayerInfo.playerOptions[1].getResult() == "True")
    {
        float textHeight = engine.GetTextSize("S").y;
        std::vector<hudItem> HudDraw;
        
        hudItem cache;
        
        // Build Player Coordinates and assign to start
        // xPos & yPos start as 0.0f
        cache.HudItemValue = "objCnt:" + std::to_string(Objects.size());

        HudDraw.push_back(cache);

        cache.HudItemValue = "X:" + std::to_string(PlayerInfo.p_Camera.x); cache.yPos += textHeight; HudDraw.push_back(cache);
        cache.HudItemValue = "Y:" + std::to_string(PlayerInfo.p_Camera.y); cache.yPos += textHeight; HudDraw.push_back(cache);
        cache.HudItemValue = "Z:" + std::to_string(PlayerInfo.p_Camera.z); cache.yPos += textHeight; HudDraw.push_back(cache);
        
        int windowWidth = engine.GetWindowSize().x;
        cache.xPos += engine.GetTextSize(cache.HudItemValue).x + 10;
        cache.yPos = 0;

        for (int i = 0; i < PlayerInfo.playerOptions.size(); i++)
        {   
            auto& o = PlayerInfo.playerOptions[i];
            
            cache.HudItemValue =  o.optionName + ":" + o.getResult();
            
            if (PlayerInfo.selectedOption == i)
            {
                cache.HudItemValue += "<";
            }

            HudDraw.push_back(cache);

            cache.yPos += textHeight;
        }
        PlayerInfo.playerOptions[2].getResult();
        for (hudItem& i : HudDraw)
        {
            engine.DrawString(i.xPos, i.yPos, i.HudItemValue, olc::WHITE, std::stof(PlayerInfo.playerOptions[2].getResult()));
        }
    }
}
/*
Replaced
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
*/
