#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x141730a00 (BSAnimation/BShkbSaveLoadUtils.cpp)
// `anonymous namespace'::FindAppropriateLayerIndex: keeps the saved layer index when that layer's generator still has
// the saved name, otherwise searches the layers for the first generator with that name (-1 when none).

bool operator==(const BSFixedString& arLHS, const char* apRHS);


// src: Havok (hkbGenerator, reduced: hkbNode::m_name at +0x38)
class hkbGenerator
{
public:
    const char* getName() const { return m_name.cString(); }

    char unk00[0x38];
    hkStringPtr m_name;   // +0x38
};

// src: Havok (hkbLayer, reduced)
class hkbLayer
{
public:
    char unk00[0x30];
    hkbGenerator* m_generator;   // +0x30
};



namespace
{
    bool IsLayerNamed(const hkbLayer* apLayer, const BSFixedString& arName)
    {
        return apLayer && apLayer->m_generator && arName == apLayer->m_generator->getName();
    }

    unsigned int FindAppropriateLayerIndex(const hkArray<hkbLayer*, hkContainerHeapAllocator>& arLayers,
                                           unsigned int aIndex, const BSFixedString& arLayersGeneratorName)
    {
        const unsigned int uiNumLayers = arLayers.getSize();
        unsigned int uiIndex = aIndex;
        if (!(aIndex < uiNumLayers && IsLayerNamed(arLayers[aIndex], arLayersGeneratorName)))
            uiIndex = (unsigned int)-1;

        for (unsigned int i = 0; uiIndex == (unsigned int)-1 && i < uiNumLayers; ++i)
        {
            if (IsLayerNamed(arLayers[i], arLayersGeneratorName))
                uiIndex = i;
        }
        return uiIndex;
    }
}
