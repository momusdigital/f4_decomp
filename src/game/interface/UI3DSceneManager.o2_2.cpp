// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "types/BSCullingProcess.h"
#include "types/ShadowSceneNode.h"

// @f4 0x1412b6870  game/interface/UI3DSceneManager.cpp:330
// src: PC_PDB_2019 0x1412b6870
//
// UI3DSceneManager::PushLightScheme drops the current menu light scheme, refreshes the queued
// lights and pushes the requested scheme, which also stores its colour on the scheme's light.

extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

enum INTERFACE_LIGHT_SCHEME
{
    LIGHT_SCHEME_NONE = 0
};


class MenuLight
{
public:
    void ClearLights();

    unsigned char m_reserved[0x60];  // 0x00
    float m_color[3];                // 0x60
};


// The stack of light schemes of the 3D scene; the element count and the heap block come from
// the shared array types.
class LightSchemeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push(INTERFACE_LIGHT_SCHEME scheme)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(INTERFACE_LIGHT_SCHEME));
        if (index != (uint32_t)-1)
        {
            INTERFACE_LIGHT_SCHEME* pitem = (INTERFACE_LIGHT_SCHEME*)data + index;
            if (pitem)
                *pitem = scheme;
        }
    }
};

class UI3DSceneManager
{
public:
    void PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);

    unsigned char m_reserved0[8];           // 0x00
    BSCullingProcess* pCullingProcess;      // 0x08
    unsigned char m_reserved1[0x28 - 0x10]; // 0x10
    ShadowSceneNode* pShadowScene;          // 0x28
    MenuLight* Lights[8];                   // 0x30
    MenuLight** ppCurrentLights;            // 0x70
    unsigned char m_reserved2[0x88 - 0x78]; // 0x78
    unsigned int CurrentScheme;             // 0x88
    LightSchemeArray SchemeStack;           // 0x90
};

void UI3DSceneManager::PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme)
{
    if (CurrentScheme != 0)
    {
        MenuLight* pcurrent = ppCurrentLights[CurrentScheme];
        if (pcurrent)
            pcurrent->ClearLights();
    }

    pShadowScene->ProcessQueuedLights(pCullingProcess);

    MenuLight* plight = Lights[aeScheme];
    plight->m_color[0] = NiPoint3_ZERO;
    plight->m_color[1] = NiPoint3_ZERO_y;
    plight->m_color[2] = NiPoint3_ZERO_z;

    SchemeStack.push(aeScheme);
    CurrentScheme = aeScheme;
}
