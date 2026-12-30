#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

namespace BSGraphics
{
struct RenderTargetProperties
{
    uint32_t uiWidth;          // 0x00
    uint32_t uiHeight;         // 0x04
    uint32_t uiArraySize;      // 0x08
    uint32_t uiMipLevel;       // 0x0C
    bool bAllowRenderTarget;   // 0x10
    bool bAllowUAV;            // 0x11
    bool bAllowMipGen;         // 0x12
    bool bUseTextureArray;     // 0x13
    uint32_t eFormat;          // 0x14
    uint32_t uiMultiSample;    // 0x18
    bool bCreateSRV;           // 0x1C

    bool operator==(const RenderTargetProperties& arOther) const
    {
        return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight && uiArraySize == arOther.uiArraySize
            && uiMipLevel == arOther.uiMipLevel && bAllowRenderTarget == arOther.bAllowRenderTarget
            && bAllowUAV == arOther.bAllowUAV && bAllowMipGen == arOther.bAllowMipGen
            && bUseTextureArray == arOther.bUseTextureArray && eFormat == arOther.eFormat
            && uiMultiSample == arOther.uiMultiSample && bCreateSRV == arOther.bCreateSRV;
    }
};

class RenderTargetManager
{
public:
    template <class P>
    struct TTargetHandles
    {
        P Properties;  // 0x00
    };
};
}

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> RenderTargetHandles;

template <>
class BSTArray<RenderTargetHandles*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(RenderTargetHandles** apItem) : pItem(apItem) {}
        RenderTargetHandles*& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        RenderTargetHandles** pItem;
    };

    iterator begin();  // begin
    iterator end();  // end

    BSContainer::ForEachResult ForEach(const struct FindRenderTarget& functor);
};

struct FindRenderTarget
{
    BSContainer::ForEachResult operator()(RenderTargetHandles* apHandles) const
    {
        if (apHandles->Properties == *pProperties)
        {
            *ppFound = apHandles;
            return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    const BSGraphics::RenderTargetProperties* pProperties;  // 0x00
    RenderTargetHandles** ppFound;                          // 0x08
};

// src: PC_PDB_2019 0x141d33cb0
BSContainer::ForEachResult BSTArray<RenderTargetHandles*, BSTArrayHeapAllocator>::ForEach(const FindRenderTarget& functor)
{
    BSTArray& rkArray = *this;
    const iterator itBegin = rkArray.begin();
    const iterator itEnd = rkArray.end();
    for (iterator it = itBegin; it != itEnd; ++it)
    {
        if (functor(*it) == BSContainer::FER_STOP)
            return BSContainer::FER_STOP;
    }
    return BSContainer::FER_CONTINUE;
}
