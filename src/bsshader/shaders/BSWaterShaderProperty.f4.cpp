// Functions of bsshader/shaders/BSWaterShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142831a00  bsshader/shaders/BSWaterShaderProperty.cpp:114
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSShaderProperty
{
public:
    struct RenderPassArray
    {
        RenderPassArray() : pPassList(0) {}

        void* pPassList;
    };

    BSShaderProperty();
    virtual ~BSShaderProperty();

    char propertyState[0x68];
};

class NiPlane
{
public:
    NiPlane();

    float m_kNormal[3];
    float m_fConstant;
};

struct BSShaderPropertyLightData
{
    BSShaderPropertyLightData() : iShadowAccumFlags(-1), uiLightListFence(0), uiShadowLightCount(0) {}

    int iShadowAccumFlags;
    unsigned int uiLightListFence;
    unsigned int uiShadowLightCount;
    BSTArray<void*> LightListA;
};

class BSWaterShaderProperty : public BSShaderProperty
{
public:
    BSWaterShaderProperty();
    virtual ~BSWaterShaderProperty();

    unsigned int uiWaterFlags;
    unsigned int iStencilMask;
    NiPlane kWaterPlane;
    RenderPassArray kSimpleRenderPassArray;
    RenderPassArray kRainOcclusionMapRenderPassList;
    BSShaderPropertyLightData kLightData;
};

// src: PC_PDB_2019 0x142831a00
BSWaterShaderProperty::BSWaterShaderProperty() : uiWaterFlags(0), iStencilMask(0)
{
}
