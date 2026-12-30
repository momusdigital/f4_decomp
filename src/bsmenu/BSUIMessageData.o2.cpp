// Functions of bsmenu/BSUIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14204ffd0  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_BSUIScaleformData {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSUIScaleformData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object*);

void* UIMessageDataFactory_CreateT_BSUIScaleformData(Object2* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
    if (result2 != 0)
    {
        UIMessage_ctor(result2);
        result2->m18 = 0;
        result2->m0 = BSUIScaleformData_vftable;
        apArg1->m0 = result2;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_UIMessageDataFactory_CreateT_BSUIScaleformData

// @f4 0x1420500c0  bsmenu/BSUIMessageData.h:64
namespace ns_BSUIScaleformData_ctor {
struct BSUIScaleformData;

struct BSUIScaleformData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pScaleformEvent; // +0x18
};

extern unsigned char BSUIScaleformData_vftable[];
void UIMessage_ctor(void*);

void* BSUIScaleformData_ctor(BSUIScaleformData* apArg1)
{
    UIMessage_ctor(apArg1);
    apArg1->m0 = BSUIScaleformData_vftable;
    apArg1->pScaleformEvent = 0;
    return apArg1;
}
}   // namespace ns_BSUIScaleformData_ctor

// @f4 0x142050170
namespace ns_BSUIScaleformData_scalar_deleting_dtor {
struct BSUIScaleformData;

struct BSUIScaleformData
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IUIMessageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_dtor(BSUIScaleformData*, int);

void* BSUIScaleformData_scalar_deleting_dtor(BSUIScaleformData* apArg1, int apArg2)
{
    apArg1->m0 = IUIMessageData_vftable;
    UIMessage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSUIScaleformData_scalar_deleting_dtor

// @f4 0x142b15000  Scaleform/src/kernel/sf_array.h:61
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
