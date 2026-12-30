// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include <math.h>
#include "shared/HandleManager.h"
#include "shared/PipboyDataGroup.h"
#include "types/MapMarkerData.h"

// @f4 0x140c24a60  game/interface/PipboyMapData.cpp:1105
// src: PC_PDB_2019 0x140c24a60

enum BSEventNotifyControl
{
    kEventNotifyControl_Continue = 0,
    kEventNotifyControl_Stop = 1
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent
    {
        const ActorValueInfo& rActorValue;
        TESObjectREFR* pOwnerOfValue;
    };
}

template<>
class BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(
        const ActorValueEvents::ActorValueChangedEvent& rEvent,
        BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* apSource) = 0;
};


template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T* apObject, bool) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

namespace Workshop
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetMapMarkerFromWorkshop(const TESObjectREFR& arWorkshop);
}

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);
};

static inline NiPointer<TESObjectREFR> GetSmartPointerFromHandle(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    TESObjectREFR* pRaw = 0;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        arHandle, reinterpret_cast<NiPointer<TESObjectREFR>&>(pRaw));
    return NiPointer<TESObjectREFR>(pRaw, true);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInit);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void MarkDirty();

    unsigned char pad_08[0x10];
};

template<class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T Value;

    void SetValue(const T& arVal)
    {
        if (Value != arVal)
        {
            Value = arVal;
            MarkDirty();
        }
    }
};

class PipboyObject : public PipboyValue
{
public:
    template<class T>
    T* GetMember(const BSFixedString& arName);
};


extern "C"
{
    extern ActorValueInfo* WorkshopPopulation_DO_pForm;
    extern ActorValueInfo* WorkshopHappiness_DO_pForm;
    extern BSFixedString PipboyMapData_WorkshopOwnedSC;
    extern BSFixedString PipboyMapData_WorkshopPopulationSC;
    extern BSFixedString PipboyMapData_WorkshopHappinessPctSC;

    MapMarkerData* TESObjectREFR_GetMapMarkerData(TESObjectREFR* apRef);
    void PipboyDataGroup_LockDataGroup(PipboyDataGroup* apGroup);
    void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup* apGroup);
}

template<class Key, class Value>
class BSTScatterTableMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    unsigned char pad_00[0x0c];
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeIdx;
    Entry* pSentinel;
    unsigned char pad_20[0x08];
    Entry* pEntries;

    Entry* FindEntry(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->next != 0)
            {
                do
                {
                    if (pEntry->key != arKey)
                    {
                        pEntry = pEntry->next;
                    }
                    else
                    {
                        pFound = pEntry;
                        break;
                    }
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = FindEntry(arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};

struct MapSinkPad0 {};
struct MapSinkPad1 {};
struct MapSinkPad2 {};
struct MapSinkPad3 {};
struct MapSinkPad4 {};
struct MapSinkPad5 {};
struct MapSinkPad6 {};
struct MapSinkPad7 {};
struct MapSinkPad8 {};

class PipboyMapData
    : public PipboyDataGroup
    , public BSTEventSink<MapSinkPad0>
    , public BSTEventSink<MapSinkPad1>
    , public BSTEventSink<MapSinkPad2>
    , public BSTEventSink<MapSinkPad3>
    , public BSTEventSink<MapSinkPad4>
    , public BSTEventSink<MapSinkPad5>
    , public BSTEventSink<MapSinkPad6>
    , public BSTEventSink<MapSinkPad7>
    , public BSTEventSink<MapSinkPad8>
    , public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
public:
    PipboyObject& rMapObject;
    BSTScatterTableMap<const MapMarkerData*, PipboyObject*> TravelLocationsMarkers;

protected:
    virtual BSEventNotifyControl ProcessEvent(
        const ActorValueEvents::ActorValueChangedEvent& rEvent,
        BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* __formal);
};

// src: PC_PDB_2019 0x140c24a60
BSEventNotifyControl PipboyMapData::ProcessEvent(
    const ActorValueEvents::ActorValueChangedEvent& rEvent,
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* __formal)
{
    (void)__formal;
    const ActorValueInfo* pPopAV = WorkshopPopulation_DO_pForm;
    const ActorValueInfo* pHapAV = WorkshopHappiness_DO_pForm;

    if (rEvent.pOwnerOfValue &&
        (&rEvent.rActorValue == pPopAV ||
         &rEvent.rActorValue == pHapAV ||
         &rEvent.rActorValue == ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED))
    {
        NiPointer<TESObjectREFR> spworkshopMapMarker =
            GetSmartPointerFromHandle(Workshop::GetMapMarkerFromWorkshop(*rEvent.pOwnerOfValue));

        const MapMarkerData* pMarkerData = spworkshopMapMarker.m_pObject
            ? TESObjectREFR_GetMapMarkerData(spworkshopMapMarker.m_pObject)
            : 0;

        PipboyDataGroup_LockDataGroup(this);

        PipboyObject* pMarkerObj = 0;
        if (TravelLocationsMarkers.GetAt(pMarkerData, pMarkerObj))
        {
            if (pMarkerObj)
            {
                PipboyPrimitiveValue<bool>* pOwned =
                    pMarkerObj->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_WorkshopOwnedSC);
                PipboyPrimitiveValue<unsigned int>* pPop =
                    pMarkerObj->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyMapData_WorkshopPopulationSC);
                PipboyPrimitiveValue<float>* pHap =
                    pMarkerObj->GetMember<PipboyPrimitiveValue<float> >(PipboyMapData_WorkshopHappinessPctSC);

                const ActorValueInfo* pOwnedAV0 = ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
                if (&rEvent.rActorValue == pOwnedAV0)
                {
                    if (pOwned)
                    {
                        const ActorValueInfo* pOwnedAV = ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
                        float fVal = rEvent.pOwnerOfValue->GetActorValue(*pOwnedAV);
                        pOwned->SetValue(fabsf(fVal) > 0.0001f);
                    }
                }
                else if (pPopAV && pPop && &rEvent.rActorValue == pPopAV)
                {
                    float fVal = rEvent.pOwnerOfValue->GetActorValue(*pPopAV);
                    pPop->SetValue(static_cast<unsigned int>(static_cast<int>(fVal)));
                }
                else if (pHapAV && pHap && &rEvent.rActorValue == pHapAV)
                {
                    float fVal = rEvent.pOwnerOfValue->GetActorValue(*pHapAV);
                    pHap->SetValue(fVal);
                }
            }
        }
        PipboyDataGroup_UnlockDataGroup(this);
    }

    return kEventNotifyControl_Continue;
}
