#include "f4_common.h"
#include "BSFixedString.h"

// src: PC_PDB_2019 0x141730a00 (BSAnimation/BShkbSaveLoadUtils.cpp)
// `anonymous namespace'::FindAppropriateLayerIndex: keeps the saved layer index when that layer's generator still has
// the saved name, otherwise searches the layers for the first generator with that name (-1 when none).

bool operator==(const BSFixedString& arLHS, const char* apRHS);

// src: Havok (hkStringPtr: the low bit of the pointer flags an owned copy)
class hkStringPtr
{
public:
    enum
    {
        OWNED_FLAG = 0x1
    };

    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)OWNED_FLAG); }

    const char* m_stringAndFlag;
};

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

struct hkContainerHeapAllocator
{
};

// src: Havok (hkArray, reduced)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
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
