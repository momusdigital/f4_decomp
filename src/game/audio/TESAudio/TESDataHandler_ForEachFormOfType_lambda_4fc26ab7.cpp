// TESDataHandler::ForEachFormOfType<<lambda_4fc26ab7d95545bebfcdf7fe2144d538> > (0x140c94010)
// Original source file: Game/Audio/TESAudio.cpp
// Pauses or unpauses SFX sound categories that pause during menus.
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSISoundCategory.h"
#include "types/TESFullName.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


template <class T>
inline BSTArrayConstIterator<T> begin(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    const T* p = 0;
    if (arArray.size)
        p = static_cast<const T*>(arArray.data);
    return BSTArrayConstIterator<T>(p);
}

template <class T>
inline BSTArrayConstIterator<T> end(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

struct BGSHotloadCompletedEvent;
class TESObjectList;

// src: PC_PDB_2019 (TESDataHandler: bases at 0x0 and 0x58, pObjectList at 0x60, pFormArrayA at 0x68)
class TESDataHandler
    : public BSTEventSource<BGSHotloadCompletedEvent>
    , public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class TFunctor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const TFunctor& arFunc);

    TESObjectList* pObjectList;                                 // 0x60
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159]; // 0x68
};



// src: PC_PDB_2019 (BGSSoundCategory: TESForm + TESFullName + BSISoundCategory, uiAppFlags at 0x60)
class BGSSoundCategory
    : public TESForm
    , public TESFullName
    , public BSISoundCategory
{
public:
    bool QDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool QPauseDuringMenus() const { return ((uiAppFlags >> 3) & 1) != 0; }
    bool QPauseDuringMenusFade() const { return ((uiAppFlags >> 4) & 1) != 0; }

    BGSSoundCategory* pParentCategory; // 0x38
    BGSSoundCategory* pSliderCategory; // 0x40
    float fVolumeMult;                 // 0x48
    float fSnapshotMult;               // 0x4c
    float fCurrCompressionMult;        // 0x50
    float fFullyCompressedMult;        // 0x54
    float fFrequencyMult;              // 0x58
    float fMinFrequencyMult;           // 0x5c
    unsigned int uiAppFlags;           // 0x60
    unsigned short usAttenuation[6];   // 0x64
    unsigned short usStateFlags;       // 0x70
    unsigned short usStaticMult;       // 0x72
    unsigned short usDefaultMenuValue; // 0x74
};

// src: PC_PDB_2019 (BSSoundCategoryHandle: handle wrapper for Pause/Unpause)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abExclusive, unsigned short ausFadeOverMS);
    void Unpause(bool abExclusive, unsigned short ausFadeOverMS);

    BSISoundCategory* pCategory; // 0x00
};

namespace
{
    inline void PauseUnpauseCategory(bool abPause, BSISoundCategory* apCategory, bool abExclusive, unsigned short ausFadeMS)
    {
        if (apCategory)
        {
            BSSoundCategoryHandle kHandle(apCategory);
            if (abPause)
                kHandle.Pause(abExclusive, ausFadeMS);
            else
                kHandle.Unpause(abExclusive, ausFadeMS);
        }
    }

    namespace MenuModeHandler
    {
        bool IsSFXCategory(BGSSoundCategory* apCat); // 0x140c90050
    }
}

// Closure of MenuModeHandler::PauseUnpauseSFXCategories's lambda (captures aFadeMS and aPause by reference).
class lambda_4fc26ab7d95545bebfcdf7fe2144d538
{
public:
    unsigned short& aFadeMS;
    bool& aPause;

    inline BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(apForm);
        if (!pCategory->QDeleted() && MenuModeHandler::IsSFXCategory(pCategory))
        {
            if (pCategory->QPauseDuringMenus() || pCategory->QPauseDuringMenusFade())
            {
                unsigned short usFadeMS = pCategory->QPauseDuringMenus() ? 0 : aFadeMS;
                PauseUnpauseCategory(aPause, pCategory, true, usFadeMS);
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140c94010
template <>
void TESDataHandler::ForEachFormOfType<lambda_4fc26ab7d95545bebfcdf7fe2144d538>(
    ENUM_FORM_ID aeType,
    const lambda_4fc26ab7d95545bebfcdf7fe2144d538& arFunc)
{
    for (TESForm* pForm : pFormArrayA[aeType])
    {
        if (pForm && arFunc(pForm) == BSContainer::Stop)
            break;
    }
}
