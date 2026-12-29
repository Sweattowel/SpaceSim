#include "control.h"
#include "../Model/models.h"
#include "../Model/createModel.h"
#include <algorithm>
#include <iostream>
#include <ostream>

void HandleControls(olc::PixelGameEngine& Engine, Player& PlayerInfo, float fElapsedTime, std::vector<Object>& Objects)
{
    vec3d vTarget = {0.0f, 0.0f,1.0f };
    mat4x4 matCameraRot = Matrix_MakeRotationY(PlayerInfo.yaw);
    vec3d vLookDir = Matrix_MultiplyVector(matCameraRot, vTarget);

    vec3d vForward = Vector_Mul(vLookDir, 8.0f * fElapsedTime);
    vec3d vUp = { 0.0f, 1.0f, 0.0f};
    vec3d vRight = Vector_CrossProduct(vForward, vUp);
    vUp = Vector_Mul(vUp, 8.0f * fElapsedTime);

    // Rotate Camera
    float currSpeed = PlayerInfo.p_PlayerSpeed * std::stof(PlayerInfo.playerOptions[3].optionStateChoices[PlayerInfo.playerOptions[3].selectedState]);
    vec3d speedVecF = Vector_Mul(vForward, currSpeed);
    vec3d speedVecR = Vector_Mul(vRight, currSpeed);
    vec3d speedVecU = Vector_Mul(vUp, currSpeed);

    if (Engine.GetKey(olc::Key::LEFT).bHeld) PlayerInfo.yaw -= PlayerInfo.p_PlayerSpeed * fElapsedTime;
    if (Engine.GetKey(olc::Key::RIGHT).bHeld) PlayerInfo.yaw += PlayerInfo.p_PlayerSpeed * fElapsedTime;
    if (Engine.GetKey(olc::Key::UP).bHeld) PlayerInfo.pitch -= PlayerInfo.p_PlayerSpeed * fElapsedTime;
    if (Engine.GetKey(olc::Key::DOWN).bHeld) PlayerInfo.pitch += PlayerInfo.p_PlayerSpeed * fElapsedTime;
    
    if (Engine.GetKey(olc::Key::Q).bHeld) PlayerInfo.roll -= PlayerInfo.p_PlayerSpeed * fElapsedTime;
    if (Engine.GetKey(olc::Key::E).bHeld) PlayerInfo.roll += PlayerInfo.p_PlayerSpeed * fElapsedTime;
    // Move Position
    if (Engine.GetKey(olc::Key::W).bHeld) PlayerInfo.p_Camera = Vector_Add(PlayerInfo.p_Camera, speedVecF);
    if (Engine.GetKey(olc::Key::S).bHeld) PlayerInfo.p_Camera = Vector_Sub(PlayerInfo.p_Camera, speedVecF);

    if (Engine.GetKey(olc::Key::A).bHeld) PlayerInfo.p_Camera = Vector_Sub(PlayerInfo.p_Camera, speedVecR);
    if (Engine.GetKey(olc::Key::D).bHeld) PlayerInfo.p_Camera = Vector_Add(PlayerInfo.p_Camera, speedVecR);

    if (Engine.GetKey(olc::Key::SPACE).bHeld) PlayerInfo.p_Camera = Vector_Add(PlayerInfo.p_Camera, speedVecU);
    if (Engine.GetKey(olc::Key::CTRL).bHeld) PlayerInfo.p_Camera = Vector_Sub(PlayerInfo.p_Camera, speedVecU);

    if (Engine.GetKey(olc::Key::NP8).bPressed) PlayerInfo.selectedOption = std::max(0, PlayerInfo.selectedOption - 1);
    if (Engine.GetKey(olc::Key::NP2).bPressed) PlayerInfo.selectedOption = std::min((int)PlayerInfo.playerOptions.size() - 1, PlayerInfo.selectedOption + 1);
    if (Engine.GetKey(olc::Key::NP6).bPressed) 
    {
        auto& current = PlayerInfo.playerOptions[PlayerInfo.selectedOption];
        current.selectedState = std::min((int)current.optionStateChoices.size() - 1, current.selectedState + 1);
    }
    if (Engine.GetKey(olc::Key::NP4).bPressed) 
    {
        auto& current = PlayerInfo.playerOptions[PlayerInfo.selectedOption];
        current.selectedState = std::max(0, current.selectedState - 1);
    }
    /*
    if (PlayerInfo.p_Theta > 360) PlayerInfo.p_Theta = 0.0f;
    if (PlayerInfo.p_Theta < 0) PlayerInfo.p_Theta = 360.0f;
    
    if (PlayerInfo.p_Phi > 360) PlayerInfo.p_Phi = 0.0f;
    if (PlayerInfo.p_Phi < 0) PlayerInfo.p_Phi = 360.0f;
    */

    if (Engine.GetKey(olc::Key::R).bHeld) 
    {
        PlayerInfo.p_Camera = { 1.0f, 0.0f, 0.0f };
        PlayerInfo.yaw = 0.0f;
        PlayerInfo.pitch = 0.0f;
        PlayerInfo.roll = 0.0f;
    };
    /*
    if (Engine.GetKey(olc::Key::P).bPressed) PlayerInfo.ShowPlayerInfo = !PlayerInfo.ShowPlayerInfo;
    if (Engine.GetKey(olc::Key::O).bPressed) 
    {
        //    Vec,
        //    Tri,
        //    FillTri
        
        switch (PlayerInfo.DrawChoice) {
            case Vec:
            PlayerInfo.DrawChoice = Tri;
            break;
            case Tri:
            PlayerInfo.DrawChoice = FillTri;
            break;
            case FillTri:
            PlayerInfo.DrawChoice = Vec;
            break;
        }
    };
    */


    if (Engine.GetKey(olc::Key::K).bPressed)
    {
        std::cout << "Creating sphere" << std::endl;

        vec3d directionVector = Vector_Mul(PlayerInfo.vLookDir, 5.0f);
        vec3d newPos = Vector_Add(PlayerInfo.p_Camera, directionVector);
        
        newPos.x -= 10.0f;
        newPos.z -= 6.5f;

        Object sphere(&Objects);
        sphere.obj_POS = newPos;

        sphere.obj_Mesh = CreateModel::CreateSphereMesh(10,10,10,newPos);
        Objects.push_back(sphere); 
    }
    if (Engine.GetKey(olc::Key::L).bPressed)
    {
        std::cout << "Creating cube" << std::endl;
        
        vec3d directionVector = Vector_Mul(PlayerInfo.vLookDir, 5.0f);
        vec3d newPos = Vector_Add(PlayerInfo.p_Camera, directionVector);
        
        newPos.x -= 10.0f;
        newPos.z -= 6.5f;

        Object Cube(&Objects);
        Cube.emits_Light = true;
        Cube.light_Level = 1.0f;
        Cube.obj_POS = newPos;
        Cube.obj_Vel = Vector_Mul(PlayerInfo.vLookDir, 0.1f);

        Cube.obj_Mesh = CreateModel::CreateCubeMesh(10, newPos);

        Objects.push_back(Cube); 
    }
    if (Engine.GetKey(olc::Key::M).bPressed)
    {        
        std::cout << "clearing objects" << std::endl;
        
        Objects.clear();
    }
}