#include "f4_common.h"
#include "NiPoint3.h"

// Fallout 4 animation stance types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1416b1850



struct AnimationBoneTransform
{
    float Rotate[4];    // 0x00
    NiPoint3 Translate; // 0x10
    float Scale;        // 0x1c
};

class AnimationBoneTransformData;

struct BSTPoint2Char
{
    char x;
    char y;
    BSTPoint2Char& operator=(const BSTPoint2Char& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct BSTPoint2Float
{
    float x;
    float y;
    BSTPoint2Float& operator=(const BSTPoint2Float& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct FireLocationData
{
    NiPoint3 FireLocation;            // 0x00
    BSTPoint2Char GridExtents;        // 0x0c
    BSTPoint2Float GridStart;         // 0x10
    BSTPoint2Float GridSize;          // 0x18
    NiPoint3* pFireLocationGridArray; // 0x20
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern "C" void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(const void*, void*);
extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);
extern "C" void* MemoryManager_Allocate(void*, unsigned long long, unsigned int, int);

void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
}

extern "C" void AnimationStanceFireLocationData_NiPoint3_Init(FireLocationData* self, const AnimationBoneTransformData& arFireLocationTransformData,
                              const BSTPoint2Char& arGridExtents, const BSTPoint2Float& arGridStart,
                              const BSTPoint2Float& arGridSize)
{
    AnimationBoneTransform transform;
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(&arFireLocationTransformData, &transform);

    self->FireLocation.x = transform.Translate.x;
    self->FireLocation.y = transform.Translate.y;
    self->FireLocation.z = transform.Translate.z;

    self->GridExtents = arGridExtents;
    self->GridStart = arGridStart;
    self->GridSize = arGridSize;

    unsigned int numPoints = (unsigned int)(self->GridExtents.x * self->GridExtents.y);
    if (numPoints != 0)
    {
        self->pFireLocationGridArray = new NiPoint3[numPoints];
        memset(self->pFireLocationGridArray, 0, numPoints * sizeof(NiPoint3));
    }
}
