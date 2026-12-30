// Functions of bsshader/shaders/BSGrassShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "types/BSRenderPass.h"
#include "types/BSShaderMaterial.h"

// @f4 0x1428256b0  bsshader/shaders/BSGrassShaderProperty.cpp:113
// src: PC_PDB_2019 0x1428256b0

extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(const uint32_t& context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);


// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSShaderProperty)
class BSShaderProperty {
public:
    virtual ~BSShaderProperty();

    void SetMaterial(BSShaderMaterial* material, bool unique) throw();

    uint8_t baseData[0x50];
    BSShaderMaterial* pMaterial;    // 58
    uint8_t propertyData[0x88];
};

// src: PC_PDB_2019 (BSLightingShaderProperty)
class BSLightingShaderProperty : public BSShaderProperty {
public:
    BSLightingShaderProperty();
};

// src: PC_PDB_2019 (BSShaderPropertyLightData)
struct BSShaderPropertyLightData {
    BSShaderPropertyLightData() : iLightListFence(-1), uiShadowAccumFlags(0), uiLightListChangedFrame(0)
    {
        BSTArrayHeapAllocator_ctor(&kLightAllocator);
        BSTArrayBase_ctor(&kLightList);
    }

    int32_t iLightListFence;
    uint32_t uiShadowAccumFlags;
    uint32_t uiLightListChangedFrame;
    BSTArrayHeapAllocator kLightAllocator;
    BSTArrayBase kLightList;
};

// src: PC_PDB_2019 (BSShaderProperty::RenderPassArray)
struct RenderPassArray {
    RenderPassArray() : pPassList(0) {}

    BSRenderPass* pPassList;
};

// src: PC_PDB_2019
class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
    BSGrassShaderProperty();

    BSFixedString TextureFilename;              // e8
    uint32_t TextureClampMode;                  // f0
    float fWavePeriod;                          // f4
    float fPreviousTimer;                       // f8
    BSRenderPass* pDepthRenderPass;             // 100
    BSShaderPropertyLightData kLightData;       // 108
    RenderPassArray kDepthRenderPassList;       // 130
};

// src: PC_PDB_2019 0x1428256b0
BSGrassShaderProperty::BSGrassShaderProperty()
{
    MemoryContextScope scope(0x1c);
    SetMaterial(pMaterial, true);
    pDepthRenderPass = 0;
    fWavePeriod = 0.0f;
    fPreviousTimer = 0.0f;
}
