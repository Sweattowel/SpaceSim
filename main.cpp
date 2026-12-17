#include "Helpers/Control/control.h"
#define OLC_PGE_APPLICATION

#include <vector>
#include "olcPixelGameEngine.h"

#include "./Helpers/Model/models.h"
#include "./Helpers/Model/createModel.h"
#include "./Helpers/Render/render.h"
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
            Cube.obj_Mesh = CreateModel::CreateCubeMesh(20.0f, {0.0f,0.0f,0.0f});
            
            Objects.push_back(Sphere);
            Objects.push_back(Cube);


            
            return true;
        }

        bool OnUserUpdate(float fElapsedTime) override
        {
            std::vector<mesh> ToDraw;
            
            for (int i = 0; i < Objects.size(); i++) {
                //TODO add rotate and move mesh before sending it to be rendered and handle rendering as purely rendering so it is seperate and simple
                Object& curObj = Objects[i];

                mesh drawMesh = curObj.update_Obj();

                ToDraw.push_back(drawMesh);
            }
            
            HandleControls(*this, PlayerInfo, fElapsedTime, ToDraw);
            std::list<triangle> CreatedFrame =  CreateFrame(ToDraw, Sim::ScreenWidth(), Sim::ScreenHeight(), 90.0, PlayerInfo, matProj, *pDepthBuffer);
            RenderFrame(*this, CreatedFrame, PlayerInfo);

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