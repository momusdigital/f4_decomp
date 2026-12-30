#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "types/NiTimeController.h"
#include "NiObjectNET.h"

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}


extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

class NiExtraData
{
public:
    void* vtable00;
    uint32_t uiRefCount;
    uint32_t unk0C;
    BSFixedString kName;
    uint64_t unk18;
    uint64_t unk20;
    int32_t iValue;
};

class NiAVObject;

class VatsEffectTarget
{
public:
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long uiRefCount;
    uint32_t unk04;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t Parts_SegmentDeltas_pTerminator;
    uint64_t unk58;
    uint64_t Parts_SegmentDeltas_pTable;
    uint64_t Parts_BaseBoneName_pData;
    uint64_t SavedSegmentStates_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t QueryResults;
    uint64_t unkA0;
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <>
class BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(VatsEffectTarget* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        VatsEffectTarget* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    VatsEffectTarget* pPtr;
};

class VatsEffectControl
{
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>& aspTarget);
    static void Enable(bool abEnable, bool abForce);
};

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t auiID);
};

class NiExtraDataContainer;

class NiAVObject : public NiObjectNET
{
public:
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint32_t uiFlags;
    uint32_t unk10C;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

typedef BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator> ModArray;

struct lambda_c0906444cb43e2cb3e56c59073085d9c
{
    const ModArray& rMods;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild->IsGeometry() && !(apChild->uiFlags & 1))
        {
            NiExtraData* pExtra = apChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->iValue)
            {
                BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(pExtra->iValue);
                uint32_t uiIndex = 0xFFFFFFFF;
                for (uint32_t i = 0; i < rMods.size; ++i)
                {
                    if (uiIndex != 0xFFFFFFFF)
                        break;
                    if (static_cast<BGSMod::Attachment::Mod**>(rMods.data)[i] == pMod)
                        uiIndex = i;
                }
                if (uiIndex < 0xFFFFFFFF)
                {
                    BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount> spTarget(new VatsEffectTarget(apChild));
                    VatsEffectControl::AddTarget(spTarget);
                    VatsEffectControl::Enable(false, false);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// Calls the functor on every child until it says stop.
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    uint32_t i = 0;
    while (eResult == BSContainer::FER_CONTINUE && i < usSize)
    {
        NiAVObject* pChild = ppChildren[i];
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x140ba6530
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_c0906444cb43e2cb3e56c59073085d9c>(
    const lambda_c0906444cb43e2cb3e56c59073085d9c& aFunctor) const;
