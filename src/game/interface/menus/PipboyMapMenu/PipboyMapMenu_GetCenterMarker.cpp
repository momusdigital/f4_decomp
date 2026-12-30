#include "f4_common.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScaleformExternalTexture.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include "types/MapMarkerData.h"
#include "shared/PipboyValue.h"

// src: PC_PDB_2019 PipboyMapMenu::GetCenterMarker 0x140b87be0 (PipboyMapMenu.obj)

struct PipboyValueChangedEvent;
class PipboyDataManager;
class PipboyMapData;
class PipboyObject;

// src: PC_PDB_2019 (thread memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS;
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern BSFixedString PipboyMapData_QuestMarkerQuestIdSC;
extern BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;

struct MemoryContextScope
{
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace MapMarker
{
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };
}

namespace Scaleform
{
    namespace GFx
    {
        class Value::ObjectInterface
        {
        public:
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
            void ObjectRelease(Value* pval, void* pdata);
        };
    }
}

// src: PC_PDB_2019 BSTScatterTable / BSTHashMap layout (capacity at 0x0c, sentinel at 0x18, entries at 0x28, size 0x30)
template <class Key, class Value>
struct BSTScatterEntry
{
    Key key;
    Value value;
    BSTScatterEntry* pNext;
};

template <class Key, class Value>
class BSTHashMapTable
{
public:
    typedef BSTScatterEntry<Key, Value> Entry;

    struct ConstIterator
    {
        ConstIterator() : pCur(0), pEnd(0) {}
        ConstIterator(const Entry* apCur, const Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}

        bool AtEmpty() const { return pCur < pEnd && !pCur->pNext; }

        ConstIterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const ConstIterator& arOther) const { return pCur != arOther.pCur; }

        const Entry* pCur;
        const Entry* pEnd;
    };

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEnd = pEntries + uiCapacity;
            iter.pCur = pEntries;
            while (iter.AtEmpty())
            {
                ++iter.pCur;
            }
        }
        return iter;
    }

    ConstIterator end() const
    {
        if (pEntries)
        {
            const Entry* pEnd = pEntries + uiCapacity;
            return ConstIterator(pEnd, pEnd);
        }
        return ConstIterator(0, 0);
    }

    template <class Func>
    __forceinline void ForEach(const Func& arFunc) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
        {
            eResult = arFunc(it.pCur->key, it.pCur->value);
        }
    }

    __forceinline const Entry* FindFixedString(const BSFixedString& arKey) const
    {
        const Entry* pResult = 0;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        if (pEntries)
        {
            size_t uiIndex = static_cast<size_t>(uiCapacity - 1) & uiHash;
            const Entry* pEntry = &pEntries[uiIndex];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;     // 0x0c
    uint32_t uiFree;         // 0x10
    uint32_t uiLastFree;     // 0x14
    Entry* pSentinel;        // 0x18
    uint64_t pad20;          // 0x20
    Entry* pEntries;         // 0x28
};


// src: PC_PDB_2019 class PipboyPrimitiveValue<T> (size 0x20)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T Value;                      // 0x18
};

// src: PC_PDB_2019 class PipboyArray (size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    PipboyValue** pElements;      // 0x18
    uint8_t pad20[0x60];
};

// src: PC_PDB_2019 class PipboyObject (size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    __forceinline const T* FindMember(const BSFixedString& arKey) const
    {
        PipboyValue* pValue = 0;
        const BSTHashMapTable<BSFixedString, PipboyValue*>::Entry* pEntry = MemberMap.FindFixedString(arKey);
        if (pEntry)
        {
            pValue = pEntry->value;
        }
        return static_cast<const T*>(pValue);
    }

    BSTHashMapTable<BSFixedString, PipboyValue*> MemberMap;  // 0x18
    uint8_t pad48[0x50];
};

// src: PC_PDB_2019 PipboyMapData::GetPlayerMarker 0x140c23640
const PipboyObject& PipboyMapData_GetPlayerMarker(const PipboyMapData* apThis, MapMarker::MARKER_SCOPE aeScope);

// src: PC_PDB_2019 class PipboyMapData (size 0x238)
class PipboyMapData
{
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

    template <class Func>
    __forceinline void ForEachQuestMarker(MapMarker::MARKER_SCOPE aeScope, const Func& arFunc) const
    {
        switch (aeScope)
        {
        case MapMarker::MS_LOCAL:
            LocalQuestMarkers.ForEach(arFunc);
            break;
        case MapMarker::MS_WORLD:
            WorldQuestMarkers.ForEach(arFunc);
            break;
        default:
            break;
        }
    }

    template <class Func>
    __forceinline void ForEachTravelLocation(const Func& arFunc) const
    {
        TravelLocationsMarkers.ForEach(arFunc);
    }

    const PipboyObject& GetPlayerMarker(MapMarker::MARKER_SCOPE aeScope) const
    {
        return PipboyMapData_GetPlayerMarker(this, aeScope);
    }

    uint8_t pad000[0x0f0];
    BSTHashMapTable<const MapMarkerData*, PipboyObject*> TravelLocationsMarkers;  // 0x0f0
    uint8_t pad120[0x060];
    BSTHashMapTable<RefHandle, PipboyObject*> LocalQuestMarkers;                  // 0x180
    BSTHashMapTable<RefHandle, PipboyObject*> WorldQuestMarkers;                  // 0x1b0
    uint8_t pad1e0[0x058];
};

// src: PC_PDB_2019 class PipboyDataManager (size 0xd48)
class PipboyDataManager
{
public:
    const PipboyMapData& QMapData() const { return MapData; }

    uint8_t pad000[0x7f0];
    PipboyMapData MapData;  // 0x7f0
};

// src: PC_PDB_2019 class PipboySubMenu (size 0x18)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent>
{
protected:
    Scaleform::GFx::Value& rDataObj;  // 0x08
private:
    Scaleform::GFx::Value& rMenuObj;  // 0x10
};

// src: PC_PDB_2019 class PipboyMapMenu (size 0x60)
class PipboyMapMenu : public PipboySubMenu
{
protected:
    BSScaleformExternalTexture WorldMapTexture;  // 0x18
    Scaleform::GFx::Value MapPageObj;            // 0x30
    unsigned int CenteredQuestMarkerID;          // 0x50
    unsigned int CenteredMapMarkerID;            // 0x54
    unsigned int uiQueuedFastTravelId;           // 0x58
    bool bMapTexturesSentToMenu;                 // 0x5c
    bool bRequestedDelayedLocalMapRender;        // 0x5d

public:
    void GetCenterMarker(bool abWorldMap);
};

static inline bool IsManagedValue(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
}

// src: PC_PDB_2019 0x140b87be0
void PipboyMapMenu::GetCenterMarker(bool abWorldMap)
{
    unsigned int uiresult = static_cast<unsigned int>(-1);
    MapMarker::MARKER_SCOPE escope = abWorldMap ? MapMarker::MS_WORLD : MapMarker::MS_LOCAL;
    const PipboyMapData& rmapData = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->QMapData();

    if (CenteredQuestMarkerID != 0)
    {
        struct FindQuestMarkerFunctor
        {
            unsigned int& uiresult;
            PipboyMapMenu* pThis;

            __forceinline BSContainer::ForEachResult operator()(
                const PipboyMapData::RefHandle&, const PipboyObject* apMarker) const
            {
                const PipboyArray* pQuestIds = apMarker->FindMember<PipboyArray>(PipboyMapData_QuestMarkerQuestIdSC);
                for (unsigned int i = 0; pQuestIds && uiresult == static_cast<unsigned int>(-1) && i < pQuestIds->GetSize(); ++i)
                {
                    const PipboyPrimitiveValue<unsigned int>* pQuestId =
                        static_cast<const PipboyPrimitiveValue<unsigned int>*>(pQuestIds->pElements[i]);
                    if (pQuestId->Value == pThis->CenteredQuestMarkerID)
                    {
                        uiresult = apMarker->GetId();
                    }
                }
                return (uiresult == static_cast<unsigned int>(-1)) ? BSContainer::Continue : BSContainer::Stop;
            }
        };

        FindQuestMarkerFunctor finder = { uiresult, this };
        rmapData.ForEachQuestMarker(escope, finder);

        if (uiresult == static_cast<unsigned int>(-1))
        {
            UIUtils::PlayMenuSound("UIMenuCancel");
        }
    }
    else if (CenteredMapMarkerID != 0)
    {
        rmapData.ForEachTravelLocation(
            [&](const MapMarkerData*, PipboyObject* apMarker) -> BSContainer::ForEachResult
            {
                BSContainer::ForEachResult eResult = BSContainer::Continue;
                const PipboyPrimitiveValue<unsigned int>* pMarkerId =
                    apMarker->FindMember<PipboyPrimitiveValue<unsigned int> >(PipboyMapData_LocationMarkerFormIdKeySC);
                if (pMarkerId->Value == CenteredMapMarkerID)
                {
                    uiresult = apMarker->GetId();
                    eResult = BSContainer::Stop;
                }
                return eResult;
            });

        if (uiresult == static_cast<unsigned int>(-1))
        {
            UIUtils::PlayMenuSound("UIMenuCancel");
        }
    }

    if (uiresult == static_cast<unsigned int>(-1))
    {
        uiresult = rmapData.GetPlayerMarker(escope).GetId();
    }

    CenteredQuestMarkerID = 0;
    CenteredMapMarkerID = 0;

    Scaleform::GFx::Value markerId;
    markerId.pObjectInterface = 0;
    markerId.Type = Scaleform::GFx::Value::VT_UInt;
    markerId.mValue.UIValue = uiresult;
    {
        MemoryContextScope scope(0x44);
        bool isDisplayObject =
            (MapPageObj.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_DisplayObject;
        MapPageObj.pObjectInterface->Invoke(
            MapPageObj.mValue.pData, 0, "SetCenterMarker", &markerId, 1, isDisplayObject);
    }
    if (IsManagedValue(markerId))
    {
        markerId.pObjectInterface->ObjectRelease(&markerId, markerId.mValue.pData);
    }
}
