#include "f4_common.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "NiMatrix3.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/BaseExtraList.h"

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

enum EXTRA_DATA_TYPE {
    EXTRA_USED_MARKERS = 0x12,
    EXTRA_RESERVED_MARKERS = 0x7e
};


class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(EXTRA_DATA_TYPE aeType) const
    {
        BSAutoReadLock locker(&ExtraRWLock);
        return ExtraData.GetExtraData(static_cast<unsigned char>(aeType));
    }

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class TESBoundObject : public TESForm {
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

class ExtraUsedMarkers : public BSExtraData {
public:
    ActorHandle GetMarkerUser(uint32_t auiIndex) const;
};

class ExtraReservedMarkers : public BSExtraData {
public:
    ActorHandle GetMarkerReserver(uint32_t auiIndex) const;
};

namespace InteractionUtils {
float QUprightAngleCosine(); // src: PC_PDB_2019 0x14019bf80
}

NiMatrix3& TESObjectREFR_GetOrientation(const TESObjectREFR* pRef, NiMatrix3& arMatrix);

namespace {
class CalculateFirstFreeMarkerFunctor {
public:
    CalculateFirstFreeMarkerFunctor(const Actor* apActorC_, TESObjectREFR* rFurRef_, unsigned int uiMarkerid_, ExtraReservedMarkers* pReservedMarkerExtraData_)
        : pActorC(apActorC_), rFurRef(rFurRef_), uiMarkerid(uiMarkerid_), pReservedMarkerExtraData(pReservedMarkerExtraData_)
    {
    }

    const Actor* pActorC;
    TESObjectREFR* rFurRef;
    unsigned int uiMarkerid;
    ExtraReservedMarkers* pReservedMarkerExtraData;
};
}

class TESFurniture : public TESBoundObject {
public:
    template<class TFunctor>
    void ForEachEnabledMarkerIndex(TFunctor& arFunctor);
};

static __forceinline void GetFirstFreeMarkerIndexImpl(TESObjectREFR* pRef, const Actor* apActorC, bool abIgnoreReservations, unsigned int& uiMarkerid)
{
    bool bIsFurniture;
    TESBoundObject* pObjectReference = pRef->data.pObjectReference;
    if (pObjectReference && (pObjectReference->cFormType == 42 || pObjectReference->cFormType == 55))
    {
        bIsFurniture = true;
        NiMatrix3 arRot;
        TESObjectREFR_GetOrientation(pRef, arRot);
        float z = arRot.m_pEntry[2].v.z;
        if (!(z >= InteractionUtils::QUprightAngleCosine()))
            return;
    }
    else
    {
        bIsFurniture = false;
    }

    BSAutoReadLock locker(&pRef->spExtraList.pPtr->ExtraRWLock);
    ExtraReservedMarkers* pReservedMarkers = static_cast<ExtraReservedMarkers*>(pRef->spExtraList.pPtr->GetByType(EXTRA_RESERVED_MARKERS));

    if (bIsFurniture)
    {
        ExtraReservedMarkers* pReservedMarkerExtraData = nullptr;
        if (!abIgnoreReservations)
            pReservedMarkerExtraData = pReservedMarkers;
        CalculateFirstFreeMarkerFunctor functor(apActorC, pRef, uiMarkerid, pReservedMarkerExtraData);
        static_cast<TESFurniture*>(pRef->data.pObjectReference)->ForEachEnabledMarkerIndex(functor);
        uiMarkerid = functor.uiMarkerid;
    }
    else
    {
        ExtraUsedMarkers* pUsedMarkers = static_cast<ExtraUsedMarkers*>(pRef->spExtraList.pPtr->GetByType(EXTRA_USED_MARKERS));
        NiPointer<Actor> spother;
        if (pUsedMarkers)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pUsedMarkers->GetMarkerUser(0), spother);
        if (!spother && !abIgnoreReservations && pReservedMarkers)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pReservedMarkers->GetMarkerReserver(0), spother);
        if (!spother || spother == apActorC)
            uiMarkerid = 0;
    }
}

unsigned int TESObjectREFR::GetFirstFreeMarkerIndex(const Actor* apActorC, bool abIgnoreReservations) // src: PC_PDB_2019 0x14047c410
{
    unsigned int uiMarkerid = (unsigned int)-1;
    GetFirstFreeMarkerIndexImpl(this, apActorC, abIgnoreReservations, uiMarkerid);
    return uiMarkerid;
}
