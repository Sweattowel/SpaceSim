#include "Helpers/Control/control.h"
#define OLC_PGE_APPLICATION

#include <vector>
#include "olcPixelGameEngine.h"

#include "./Helpers/Model/models.h"
#include "./Helpers/Model/createModel.h"

#include "./Helpers/Render/render.h"
#include "./Helpers/Render/hud.h"

#include "./Helpers/Math/math.h"

class Sim : public olc::PixelGameEngine
{
    
    public:
        Sim()
        {
            sAppName = "SpaceSim";
        }
        float *pDepthBuffer = nullptr;
        

    private:

        std::vector<Object> Objects;
        Player PlayerInfo;

        mat4x4 matProj;
    public:
        bool OnUserCreate() override
        {
            pDepthBuffer = new float[ScreenWidth() * ScreenHeight()];

            matProj = Matrix_MakeProjection(90.0f, (float)ScreenHeight() / (float)ScreenWidth(), 0.1f, 1000.0f);

            Object Sphere;
            
            Sphere.obj_Mesh = CreateModel::CreateSphereMesh(9,9, 10.0f, PlayerInfo.p_Camera);
            
            Object Cube;
            Cube.emits_Light = true;
            Cube.light_Level = 0.5f;
            Cube.obj_POS = {0.0f,40.0f,0.0f};
            Cube.obj_Mesh = CreateModel::CreateCubeMesh(20.0f, {0.0f,0.0f,0.0f});
            
            Objects.push_back(Sphere);
            Objects.push_back(Cube);

            Cube.emits_Light = false;
            Cube.light_Level = 0.5f;
            Cube.obj_POS = {0.0f,0.0f,10.0f};
            Cube.obj_Mesh = CreateModel::CreateCubeMesh(20.0f, {0.0f,0.0f,0.0f});
            
            Objects.push_back(Cube);
            
            return true;
        }

        bool OnUserUpdate(float fElapsedTime) override
        {
            std::vector<mesh> ToDraw;
            std::vector<Object> LightSources;
            
            for (Object& obj : Objects)
            {
                if (obj.emits_Light)
                {
                    LightSources.push_back(obj);
                }

                mesh drawMesh = obj.update_Obj(fElapsedTime);

                ToDraw.push_back(drawMesh);
            }
            
            HandleControls(*this, PlayerInfo, fElapsedTime, Objects);
            std::list<triangle> CreatedFrame =  CreateFrame(LightSources, ToDraw, Sim::ScreenWidth(), Sim::ScreenHeight(), 90.0, PlayerInfo, matProj, *pDepthBuffer);
            RenderFrame(*this, CreatedFrame, PlayerInfo);
            
            DrawHud(*this, Objects, PlayerInfo);

            return true;
        }
};

int main()
{
    Sim TestSimDemo;

    if (TestSimDemo.Construct(256,240,4,4))
        TestSimDemo.Start();

    return 0;
}