#include "./models.h"
#include "../../Helpers/Math/math.h"
#include <vector>

mesh Object::update_Obj(float& fElapsedTime, Player& p)
{
    mesh updatedMesh;

    vec3d newPos = Vector_Add(obj_POS, obj_Vel);

    vec3d pDistance = Vector_Sub(p.p_Camera,newPos);
    if (Vector_Length(pDistance) > 10.0f) Object::delete_obj();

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
void Object::delete_obj()
{
    std::vector<Object> cache;

    for (Object& o : Object::obj_Location)
    {
        if (o.obj_ID != Object::obj_ID)
        {
            cache.push_back(o);
        }
    }

    Object::obj_Location = cache;
}
std::string PlayerOptions::getResult()
{
    return PlayerOptions::optionStateChoices[PlayerOptions::selectedState];
}