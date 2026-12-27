#pragma once

#include <string>
#include <vector>
#include "../../olcPixelGameEngine.h"

struct mat4x4
{
    float m[4][4] = { 0 };
};

struct vec2d
{
    float u = 0.0f;
    float v = 0.0f;
    float w = 1.0f;
};
struct vec3d 
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
};

struct triangle
{
    vec3d p[3];
    vec2d t[3];
    wchar_t sym;
    olc::Pixel col = olc::WHITE;
};

struct mesh 
{
    //vec3d Position = { 0.0f,0.0f,0.0f,0.0f };
   // float Yaw = 0.0f;
    //float Theta = 0.0f;
    //float d_Yaw = 1.0f;
    //float d_Theta = 0.0f;
    std::vector<triangle> triangles;
};

struct Object
{

    int obj_ID = -1;
    std::string obj_Name = "untitledObject";

    float obj_Mass = 1.0f;

    vec3d obj_POS = {0.0f, 0.0f, 0.0f};
    vec3d obj_Vel = {0.0f, 0.0f, 0.0f};

    vec2d obj_Rot = {0.0f, 0.0f };
    vec2d obj_RotVel = {0.0f, 0.0f};
    
    mesh obj_Mesh;

    bool obj_DrawHeading = false;
    
    bool emits_Light = false;
    float light_Level = 0.0f;

    mesh update_Obj(float& fElapsedTime);

    
};
enum DrawFlag
{
    Vec,
    Tri,
    FillTri
};
struct Player
{
    vec3d p_Camera;
    vec3d vLookDir;
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;
    float p_PlayerSpeed = 4.0f;
    
    // Flags for rendering
    DrawFlag DrawChoice = FillTri;
    bool ShowPlayerInfo = true;
    float Scale = 1.0f;
};