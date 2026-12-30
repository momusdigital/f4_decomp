// Functions of shared/ai/PackageLocation in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/BGSPackageDataList.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "types/BGSKeyword.h"
#include "types/BGSPrimitive.h"
#include "types/TESObjectCELL.h"

// @f4 0x140727110  shared/ai/PackageLocation.cpp:207
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PackageLocation_AllocateLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct AITargetContext;
class BGSLocation;
class TESWorldSpace;

// The editor query follows three additional reference slots after the form methods.
class EditorReference : public TESObjectREFR {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual bool GetEditorLocation(NiPoint3* point, NiPoint3* angle, TESForm*& pform, void* pPrefCell);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class BGSAIWorldLocationPrimitive : public IAIWorldLocation {};
class BGSAIWorldLocationRefRadius : public IAIWorldLocation {};
class BGSAIWorldLocationPointRadius : public IAIWorldLocation {};
class BGSAIWorldLocationInteriorCell : public IAIWorldLocation {};

class TESQuest {
public:
    BGSLocation* GetAliasedLoc(unsigned aiAliasID) const;
    Handle GetAliasedRef(unsigned aiAliasID) const;
    Handle GetAliasCollectionRef(unsigned auiAliasID, int aiIndex) const;
};

class BGSLocation {
public:
    char locationData[0x70];
    Handle worldMarkerHandle;
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual Handle GetRefHandle(AITargetContext* targContext) = 0;
};
class BGSPackageDataLocation : public IAITarget, public IPackageData {};

struct AITargetContext {
    TESObjectREFR* ref;
    TESQuest* quest;
};

struct AIWorldLocationContext {
    // Location queries need the extended virtual interface of the context reference.
    EditorReference* ref;
    BGSPackageDataList* packageData;
    TESQuest* quest;
};


extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern BGSPrimitive* ExtraDataList_GetPrimitive(ExtraDataList const* self);
extern BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_Allocate(const NiPointer<TESObjectREFR>& aspRef);
extern BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
extern TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR const* self, BGSKeyword* apKeyword);
extern void Actor_RememberPackageStartLocation(Actor* self);
// The first location query supplies the world-space argument, the next supplies the cell.
extern TESWorldSpace* TESObjectREFR_GetPackageStartLocationWorld(TESObjectREFR* self);
extern TESObjectCELL* TESObjectREFR_GetPackageStartLocationInteriorCell(TESObjectREFR* self);
extern const NiPoint3& TESObjectREFR_GetPackageStartLocationCoord(TESObjectREFR* self);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_Allocate_2(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius);
extern BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_Allocate(TESObjectCELL* apCell);
extern IPackageData* BGSPackageDataList_GetByUID(BGSPackageDataList const* self, unsigned char aiUid);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius, float afOrientation);

extern __declspec(thread) unsigned etMemContextS;
extern NiPoint3 NiPoint3_ZERO;
extern float fAIDistanceRadiusMinLocation_uValue_str;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~MemoryContext() { etMemContextS = previous; }
};


class PackageLocation : public IAIWorldLocationHandle {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    unsigned GetRadius() const {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }
    static ExtraDataList *GetExtraList(TESObjectREFR *ref) {
        return ref->spExtraList.pPtr;
    }
    const IAIWorldLocation* AllocateRef(const NiPointer<TESObjectREFR>& spref) const {
        if (ExtraDataList_GetPrimitive(GetExtraList(spref)))
            return BGSAIWorldLocationPrimitive_Allocate(spref);
        return BGSAIWorldLocationRefRadius_Allocate(spref, (float)GetRadius());
    }
    __forceinline void AllocateFromHandle(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
        if (spref)
            result = AllocateRef(spref);
    }
    __forceinline void AllocateFromHandleNoPrimitive(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
        if (spref)
            result = BGSAIWorldLocationRefRadius_Allocate(spref, (float)GetRadius());
    }
    char eLocType;
    unsigned iRad;
    unsigned uiRefCollectionIndex;
    union {
        TESForm* pObject;
        unsigned iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned uiAliasID;
        unsigned char uiPackDataUID;
    };
};

// src: PC_PDB_2019 0x140727110
const IAIWorldLocation* PackageLocation::AllocateLocation(AIWorldLocationContext& arContext) const {
    MemoryContext scope(0x70);
    const IAIWorldLocation* result = 0;
    switch (eLocType) {
    case 0: {
        Handle handle;
        handle.iBits = iRefHandle;
        AllocateFromHandle(result, handle);
        break;
    }
    case 6: {
        BGSKeyword* keyword = eLocType == 6 ? (BGSKeyword*)pLocForm : 0;
        NiPointer<TESObjectREFR> spref(TESObjectREFR_GetLinkedRef(arContext.ref, keyword));
        if (spref)
            result = AllocateRef(spref);
        break;
    }
    case 2: {
        TESObjectREFR* ref = arContext.ref;
        Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor)
            Actor_RememberPackageStartLocation(actor);
        float rad = (float)GetRadius();
        float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
        TESWorldSpace* ws = TESObjectREFR_GetPackageStartLocationWorld(ref);
        TESObjectCELL* cell = TESObjectREFR_GetPackageStartLocationInteriorCell(ref);
        result = BGSAIWorldLocationPointRadius_Allocate_2(TESObjectREFR_GetPackageStartLocationCoord(ref), cell, ws, radius);
        break;
    }
    case 3: {
        NiPoint3 point = NiPoint3_ZERO;
        NiPoint3 angle = NiPoint3_ZERO;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            TESObjectCELL* cell = 0;
            TESWorldSpace* ws = 0;
            if (pform->cFormType == 0x3f)
                cell = (TESObjectCELL*)pform;
            else
                ws = (TESWorldSpace*)pform;
            float rad = (float)GetRadius();
            float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
            result = BGSAIWorldLocationPointRadius_Allocate(point, cell, ws, radius, angle.z);
        }
        break;
    }
    case 1:
        if (eLocType == 1 && pCell)
            result = BGSAIWorldLocationInteriorCell_Allocate(pCell);
        break;
    case 8:
    case 9:
    case 14: {
        TESQuest* quest = arContext.quest;
        if (quest) {
            if (eLocType == 9) {
                BGSLocation* loc = quest->GetAliasedLoc(uiAliasID);
                if (loc)
                    AllocateFromHandle(result, Handle(loc->worldMarkerHandle));
            } else if (eLocType == 8) {
                AllocateFromHandle(result, quest->GetAliasedRef(uiAliasID));
            } else if (eLocType == 14) {
                AllocateFromHandle(result, quest->GetAliasCollectionRef(uiAliasID, uiRefCollectionIndex));
            }
            if (result)
                break;
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = BGSAIWorldLocationRefRadius_Allocate(sprefSelf, (float)GetRadius());
        } else {
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = BGSAIWorldLocationRefRadius_Allocate(sprefSelf, (float)GetRadius());
        }
        break;
    }
    case 11: {
        // The package lookup returns the secondary interface, one pointer past the holder.
        IPackageData* pdata = BGSPackageDataList_GetByUID(arContext.packageData, uiPackDataUID);
        BGSPackageDataLocation* pform = pdata ? static_cast<BGSPackageDataLocation*>(pdata) : 0;
        AITargetContext targContext;
        targContext.ref = arContext.ref;
        targContext.quest = arContext.quest;
        AllocateFromHandleNoPrimitive(result, pform->GetRefHandle(&targContext));
        break;
    }
    case 12: {
        NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
        result = BGSAIWorldLocationRefRadius_Allocate(sprefSelf, (float)GetRadius());
        break;
    }
    case 13: {
        NiPoint3 point = NiPoint3_ZERO;
        NiPoint3 angle = NiPoint3_ZERO;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            if (pform->cFormType == 0x3f) {
                result = BGSAIWorldLocationInteriorCell_Allocate((TESObjectCELL*)pform);
            } else {
                float rad = (float)GetRadius();
                float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
                result = BGSAIWorldLocationPointRadius_Allocate(point, 0, (TESWorldSpace*)pform, radius, angle.z);
            }
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_PackageLocation_AllocateLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140727910  shared/ai/PackageLocation.cpp:461
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PackageLocation_IsRefAtLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (the thread's current memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; user copy constructor: handles are returned through a hidden slot)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    uint32_t iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;


// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];



// src: PC_PDB_2019 (TESWorldSpace: a form)
class TESWorldSpace : public TESForm
{
};

// src: PC_PDB_2019 (TESObjectCELL: TESForm at 0, TESFullName at 20, two spin locks at 30, sCellFlags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (cell flag 1: an interior cell)
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint8_t pad20[0x40 - 0x20];
    uint16_t sCellFlags;   // 40
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, pParentCell at b8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void PlaceholderSlot74();   // slot 74 (+0x250)
    virtual void PlaceholderSlot75();   // slot 75 (+0x258)
    virtual void PlaceholderSlot76();   // slot 76 (+0x260)
    virtual bool GetEditorLocation(NiPoint3& arPoint, NiPoint3& arAngle, TESForm*& arpForm, TESForm* apForm);   // slot 77 (+0x268)

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);   // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();       // src: PC_PDB_2019 0x140482e70
    TESObjectCELL* GetPackageStartLocationInteriorCell();                       // src: PC_PDB_2019 0x140482e40 (GetPackageStartLocationInteriorCell)
    TESWorldSpace* GetPackageStartLocationWorld();                       // src: PC_PDB_2019 0x140482e10 (the start location's worldspace)

    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0)
class Actor : public TESObjectREFR
{
public:
    void RememberPackageStartLocation();   // src: PC_PDB_2019 0x140daa180
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.iBits;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || (uint32_t)arPtr->m_uiRefCount >> 11 != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BGSLocation: hWorldLocMarker at 70)
class BGSLocation : public TESForm
{
public:
    uint8_t pad20[0x50 - 0x20];                   // TESFullName at 20, BGSKeywordForm at 30
    BGSLocation* pParentLoc;                      // 50
    class TESFaction* pUnreportedCrimeFaction;    // 58
    class BGSMusicType* pMusicType;               // 60
    class BGSEncounterZone* pZone;                // 68
    BSPointerHandle<TESObjectREFR> hWorldLocMarker;   // 70
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;                                          // 0x1405dd0a0
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;                        // 0x1405dcf60
    BSPointerHandle<TESObjectREFR> GetAliasCollectionRef(unsigned int auiAliasID, int aiIndex) const;   // 0x1405dce70
};

// src: PC_PDB_2019 (AIWorldLocationContext, 0x18 bytes)
class AIWorldLocationContext
{
public:
    TESObjectREFR& rUser;                      // 00
    const BGSPackageDataList& rPackageData;    // 08
    const TESQuest* pQuest;                    // 10
};

// src: PC_PDB_2019 (AITargetContext, 0x10 bytes)
class AITargetContext
{
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}

    TESObjectREFR& rUser;      // 00
    const TESQuest* pQuest;    // 08
};



// src: PC_PDB_2019 (IAIWorldLocationHandle: four slots)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const = 0;
    virtual void PlaceholderSlot2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const = 0;
};

// src: PC_PDB_2019 (IPackageDataAIWorldLocationHandle: IAIWorldLocationHandle at 0, IPackageData at 8)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

// src: PC_PDB_2019 (IAITarget, 0x10 bytes)
class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    // src: reasoned name (slot 4: the target reference for a context)
    virtual BSPointerHandle<TESObjectREFR> GetTargetRef(AITargetContext& arContext) const = 0;   // slot 4 (+0x20)
};

namespace BGSAIWorldLocationUtils
{
    bool IsRefAtLocationRef(TESObjectREFR& arRef, TESObjectREFR& arThatRef, float afRadius);   // 0x1406a31d0
    bool IsRefAtLocationPoint(TESObjectREFR& arThatRef, const NiPoint3& arPoint, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius);   // 0x1406a32f0
}

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;

private:
    // src: PC_PDB_2019 0x1407289b0 (private, inline)
    unsigned int GetRadius() const
    {
        switch (eLocType)
        {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }

public:
    char eLocType;                       // 08
    unsigned int iRad;                   // 0c
    unsigned int uiRefCollectionIndex;   // 10
    union
    {
        TESForm* pObject;
        unsigned int iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned int uiAliasID;
        unsigned char uiPackDataUID;
    };                                   // 18
};

// src: PC_PDB_2019 0x140727910
bool PackageLocation::IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const
{
    MemoryContextScope kScope(0x70);
    bool bResult = false;
    if (apThatRef)
    {
        switch (eLocType)
        {
        case 0:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 14:
            {
                NiPointer<TESObjectREFR> spref;
                switch (eLocType)
                {
                case 0:
                    // Q14: the union keeps the raw handle bits (PDB: unsigned int iRefHandle); the game copies them into a handle
                    // temporary before the lookup, as its kept PackageLocation::GetLocReference (0x140726700) also does.
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(reinterpret_cast<const BSPointerHandle<TESObjectREFR>&>(iRefHandle)), spref);
                    break;
                case 6:
                    // Q14: the game tests the type again before it reads the keyword (cmp 6 inside this case)
                    spref = arContext.rUser.GetLinkedRef(eLocType == 6 ? static_cast<BGSKeyword*>(pLocForm) : 0);
                    break;
                case 8:
                case 9:
                case 14:
                    if (arContext.pQuest)
                    {
                        if (eLocType == 9)
                        {
                            BGSLocation* pLoc = arContext.pQuest->GetAliasedLoc(uiAliasID);
                            if (pLoc)
                            {
                                // Q14: the game copies the marker handle into a temporary before the lookup (no named local in the PDB)
                                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(pLoc->hWorldLocMarker), spref);
                            }
                        }
                        else if (eLocType == 8)
                        {
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContext.pQuest->GetAliasedRef(uiAliasID), spref);
                        }
                        else if (eLocType == 14)
                        {
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContext.pQuest->GetAliasCollectionRef(uiAliasID, uiRefCollectionIndex), spref);
                        }
                    }
                    if (!spref)
                        spref = &arContext.rUser;
                    break;
                case 11:
                    {
                        IAITarget* pTarget = static_cast<IAITarget*>(arContext.rPackageData.GetByUID(uiPackDataUID));
                        AITargetContext targContext(arContext.rUser, arContext.pQuest);
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pTarget->GetTargetRef(targContext), spref);
                    }
                    break;
                case 12:
                    spref = &arContext.rUser;
                    break;
                }
                if (spref)
                    bResult = BGSAIWorldLocationUtils::IsRefAtLocationRef(*spref, *apThatRef, static_cast<float>(GetRadius()));
            }
            break;
        case 2:
        case 3:
        case 13:
            {
                NiPoint3 point;
                TESObjectCELL* pCell = 0;
                TESWorldSpace* pWorld = 0;
                switch (eLocType)
                {
                case 2:
                    {
                        TESObjectREFR& rUser = arContext.rUser;
                        Actor* pActor = rUser.cFormType == 0x41 ? static_cast<Actor*>(&rUser) : 0;
                        if (pActor)
                            pActor->RememberPackageStartLocation();
                        point = rUser.GetPackageStartLocationCoord();
                        pCell = rUser.GetPackageStartLocationInteriorCell();
                        pWorld = rUser.GetPackageStartLocationWorld();
                    }
                    break;
                case 3:
                case 13:
                    {
                        NiPoint3 angle(NiPoint3::ZERO);
                        TESForm* pform = 0;
                        if (arContext.rUser.GetEditorLocation(point, angle, pform, 0) && pform)
                        {
                            if (pform->cFormType == 0x3f)
                                pCell = static_cast<TESObjectCELL*>(pform);
                            else
                                pWorld = static_cast<TESWorldSpace*>(pform);
                        }
                    }
                    break;
                }
                if (eLocType == 13 && pCell && pCell->IsInterior())
                    bResult = apThatRef->pParentCell == pCell;
                else if (pCell || pWorld)
                    bResult = BGSAIWorldLocationUtils::IsRefAtLocationPoint(*apThatRef, point, pCell, pWorld, static_cast<float>(GetRadius()));
            }
            break;
        case 1:
            // Q14: the game tests the type again inside this case (cmp 1)
            if (eLocType == 1 && pCell)
                bResult = pCell->IsInterior() && apThatRef->pParentCell == pCell;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_PackageLocation_IsRefAtLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140727d70  shared/ai/PackageLocation.cpp:2669
namespace ns_PackageLocation_GetDescription {
class BGSBaseAlias;
class TESCustomPackageData;
class BSString;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetEditorID();
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
};

class TESObjectCELL : public TESForm {};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class TESQuest : public TESForm {};

class TESPackage : public TESForm {
public:
    char pad20[0x70 - 0x20];
    TESQuest* pQuest;
};


extern unsigned BSUntypedPointerHandle_21_5_hNull;

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned*, SmartPtr&);
struct SmartPtr {
    TESObjectREFR* p;
    __forceinline SmartPtr(const unsigned* ahHandle) : p(0) { ResolveHandle(ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

bool ResolveHandle(const unsigned* ahHandle, SmartPtr& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* self, const char* apString, unsigned __int64 auiMaxLen);
extern BGSBaseAlias* TESQuest_GetAlias_uint(const TESQuest* self, unsigned aiAliasID);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern TESCustomPackageData* TESPackage_GetCustomPackageData(const TESPackage* self);
extern IPackageData* BGSPackageDataList_GetByUID(const BGSPackageDataList* self, unsigned char aiUid);
extern const char* TESCustomPackageData_GetName(const TESCustomPackageData* self, const IPackageData* apPackData);
extern int FormatBSString(BSString*, const char*, ...);
extern const char* PackageInterruptLocation_Names[];

class BGSBaseAlias {
public:
    char pad00[8];
    BSFixedString* NamePtr() { return reinterpret_cast<BSFixedString*>(pad00 + 8); }
    char name[8];
};
class TESCustomPackageData {
public:
    char pad00[8];
    char dataList[8];
};

class PackageLocation : public IAIWorldLocationHandle {
public:
    void GetDescription(BSString& aString, TESForm* pparentForm) const;
    unsigned GetRadius() const {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }
    char eLocType;
    unsigned iRad;
    unsigned uiRefCollectionIndex;
    union {
        TESForm* pObject;
        unsigned iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned uiAliasID;
        unsigned char uiPackDataUID;
    };
};

// src: PC_PDB_2019 0x140727d70
void PackageLocation::GetDescription(BSString& aString, TESForm* pparentForm) const {
    switch (eLocType) {
    case 0: {
        unsigned hRef = BSUntypedPointerHandle_21_5_hNull;
        if (eLocType == 0)
            hRef = iRefHandle;
        SmartPtr spref(&hRef);
        TESObjectCELL* cell = spref.p ? spref.p->parentCell : 0;
        const char* refName = "(none)";
        const char* cellName = cell ? cell->GetEditorID() : refName;
        if (spref.p)
            refName = spref.p->GetEditorID();
        FormatBSString(&aString, "'%s' in '%s' radius %u", refName, cellName, GetRadius());
        break;
    }
    case 1: {
        const char* cellName = (eLocType == 1 && pCell) ? pCell->GetEditorID() : "(none)";
        FormatBSString(&aString, "In cell '%s'", cellName);
        break;
    }
    case 2:
        FormatBSString(&aString, "Near package start location, radius %u", GetRadius());
        break;
    case 3:
        FormatBSString(&aString, "Near editor location, radius %u", GetRadius());
        break;
    case 13:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&aString, "Entire editor-location cell.", 0);
        break;
    case 4:
    case 5:
        break;
    case 6: {
        const char* none = "";
        const char* keywordName = (eLocType == 6 && pLocForm) ? pLocForm->GetEditorID() : none;
        TESForm* keyword = eLocType == 6 ? pLocForm : 0;
        unsigned radius = GetRadius();
        const char* sep = keyword ? ", keyword " : none;
        FormatBSString(&aString, "Near linked reference, radius %u%s%s", radius, sep, keywordName);
        break;
    }
    case 7:
        FormatBSString(&aString, "At package location, radius %u", GetRadius());
        break;
    case 8:
    case 9:
    case 14: {
        const char* aliasName = "<error! non-quest pkg>";
        if (pparentForm && pparentForm->formType == 0x52) {
            TESQuest* quest = static_cast<TESPackage*>(pparentForm)->pQuest;
            if (quest) {
                BGSBaseAlias* alias = TESQuest_GetAlias_uint(quest, uiAliasID);
                aliasName = alias ? BSFixedString_QString(alias->NamePtr()) : "<NONE>";
            }
        }
        if (eLocType == 14)
            FormatBSString(&aString, "Alias: %s [item #%u], radius %u", aliasName, uiRefCollectionIndex, iRad);
        else
            FormatBSString(&aString, "Alias: %s, radius %u", aliasName, GetRadius());
        break;
    }
    case 10:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&aString, PackageInterruptLocation_Names[(int)iRefHandle], 0);
    case 11: {
        const char* targetName = "<Target>";
        if (pparentForm && pparentForm->formType == 0x52) {
            TESCustomPackageData* custom = TESPackage_GetCustomPackageData(static_cast<TESPackage*>(pparentForm));
            if (custom) {
                const char* name = TESCustomPackageData_GetName(custom, BGSPackageDataList_GetByUID(reinterpret_cast<BGSPackageDataList*>(custom->dataList), uiPackDataUID));
                targetName = name ? name : "<NONE>";
            }
        }
        FormatBSString(&aString, "Target: %s, radius %u", targetName, GetRadius());
        break;
    }
    case 12:
        FormatBSString(&aString, "Near Self, radius %u", GetRadius());
        break;
    }
}
}   // namespace ns_PackageLocation_GetDescription
