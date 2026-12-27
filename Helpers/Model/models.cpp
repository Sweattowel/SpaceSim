#include "./models.h"
#include "../../Helpers/Math/math.h"

mesh Object::update_Obj(float& fElapsedTime)
{
    mesh updatedMesh;

    vec3d newPos = Vector_Add(obj_POS, obj_Vel);
    //newPos = Vector_Mul(newPos, fElapsedTime);

    Object::obj_POS = newPos;

    for (int i = 0; i < obj_Mesh.triangles.size(); i++)
    {
        triangle currTri = obj_Mesh.triangles[i];

        currTri.p[0] = Vector_Add(currTri.p[0], newPos);
        currTri.p[1] = Vector_Add(currTri.p[1], newPos);
        currTri.p[2] = Vector_Add(currTri.p[2], newPos);

        updatedMesh.triangles.push_back(currTri);
    }

    

    return updatedMesh;
}
std::string PlayerOptions::getResult()
{
    return PlayerOptions::optionStateChoices[PlayerOptions::selectedState];
}