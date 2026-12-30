#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/NiTMapItem.h"
#include "BSFixedString.h"

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void operator delete(void* pMemory)
{
    MemoryManager::Instance().Deallocate(pMemory, false);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aOther) : iBits(aOther.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};


class Actor : public TESObjectREFR
{
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* pPlayer_2;   // the player


struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


extern const NiPoint2 NiPoint2_ZERO;   // a zero 2D point
extern const NiPoint3 NiPoint3_ZERO;   // a zero 3D point

class WadingWaterData
{
public:
    WadingWaterData() : fDisplaceOffset(NiPoint2_ZERO), fLastDisplaceOffset(NiPoint2_ZERO), fLastPosition(NiPoint3_ZERO) {}

    NiPoint2 fDisplaceOffset;       // 0x0
    NiPoint2 fLastDisplaceOffset;   // 0x8
    NiPoint3 fLastPosition;         // 0x10
};


// src: reasoned (the map's item allocator)
template <class T>
class NiTPointerAllocator
{
};

// src: reasoned (hash map base: bucket count, bucket array, item count; Gamebryo-style member names)
template <class TAlloc, class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    // @f4-second-body 0x1407e5390
    bool GetAt(TKEY key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }
    void SetAt(TKEY key, TVAL val);
    bool RemoveAt(TKEY key);

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 0x1407e0630 (TESWaterSystem::WadingWaterMap type); pointer-map layout reasoned
template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>
{
};

class NiNode;
class TESWaterObject;
class TESWaterReflections;
class TESWaterNormals;
class TESWaterDisplacement;
class TESWaterForm;
class TESWorldSpace;

namespace Private
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    };
}

class TESWaterSystem
{
public:
    void UpdateActorInWater(BSPointerHandle<Actor> ahActor, bool abAdd);

    unsigned char uiUnknown00;      // 0x0: the BSTSingletonSDM base (1 byte)
    BSFixedString* pTag;            // 0x8
    int iAccumulationCount;         // 0x10
    int iGlobalGetWaterGeometryCount;   // 0x14
    Private::BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;               // 0x18
    Private::BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;      // 0x30
    Private::BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;              // 0x48
    Private::BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;   // 0x60
    float fBlendTimer;              // 0x78
    NiPoint2 fLastDisplaceOffset;   // 0x7c
    NiPointer<NiNode> spWaterRoot;  // 0x88
    TESWaterForm* pCurrentWaterType;            // 0x90
    unsigned int uiNumExteriorReflectionsAllowed;   // 0x98
    unsigned int uiNumInteriorReflectionsAllowed;   // 0x9c
    TESWorldSpace* pCustomWorldSpace;           // 0xa0
    bool bWaterEnabled;             // 0xa8
    int iLODWaterObjects;           // 0xac
    bool bUnderWater;               // 0xb0
    bool bPartiallyUnderWater;      // 0xb1
    bool bWaterVisible;             // 0xb2
    unsigned int iLastFrameCounter; // 0xb4
    float fCameraWaterHeight;       // 0xb8
    bool bForceWaterUpdate;         // 0xbc
    bool bDisplayWaterSoundPlacement;   // 0xbd
    bool bForceWaterSettings;       // 0xbe
    bool bWaterRipplesEnabled;      // 0xbf
    bool bClearDisplacementSimulation;  // 0xc0
    int iMaxActorDisplacement;      // 0xc4
    int iActiveWaterGroups;         // 0xc8
    float fTimeSinceLastRipplePlaced;       // 0xcc
    NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*> WadingWaterMap;   // 0xd0
};

// src: PC_PDB_2019 0x1407e0630
void TESWaterSystem::UpdateActorInWater(BSPointerHandle<Actor> ahActor, bool abAdd)
{
    NiPointer<Actor> spact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spact);
    if (spact && abAdd)
    {
        NiPoint3 kPlayerPos = pPlayer_2->data.Location;
        NiPoint3 kActorPos = spact->data.Location;
        WadingWaterData* pdata = 0;
        if (!WadingWaterMap.GetAt(ahActor, pdata))
        {
            pdata = new WadingWaterData;
            pdata->fLastPosition = kActorPos;
            WadingWaterMap.SetAt(ahActor, pdata);
        }
        fTimeSinceLastRipplePlaced = 0.0f;
        NiPoint3 kDelta = kActorPos - kPlayerPos;
        NiPoint3 kLastDelta = pdata->fLastPosition - kPlayerPos;
        pdata->fLastPosition = kActorPos;
        pdata->fDisplaceOffset.x = (kDelta.x - -512.0f) * (1.0f / 1024.0f) - 0.5f;
        pdata->fDisplaceOffset.y = (kDelta.y - -512.0f) * (1.0f / 1024.0f) - 0.5f;
        pdata->fLastDisplaceOffset.x = (kLastDelta.x - -512.0f) * (1.0f / 1024.0f) - 0.5f;
        pdata->fLastDisplaceOffset.y = (kLastDelta.y - -512.0f) * (1.0f / 1024.0f) - 0.5f;
    }
    else
    {
        WadingWaterData* pdata;
        if (WadingWaterMap.GetAt(ahActor, pdata))
        {
            WadingWaterMap.RemoveAt(ahActor);
            if (pdata)
                delete pdata;
        }
    }
}
