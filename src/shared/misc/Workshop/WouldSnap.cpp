#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include <new>
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the interned string handle; the constructor from text is bound in the map)
class BSFixedString
{
public:
    BSFixedString(const char* apText);

    BSStringPool::Entry* pData;   // 0x0
};

class NiAVObject;
class TESObjectCELL;
class BGSInventoryList;
class bhkWorld;
struct LOADED_REF_DATA;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>: one intrusive pointer)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class ExtraDataList;

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};


class NiExtraData;

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET
{
};

class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
};

struct lambda_09da1860b34a8a5904b7d8cb5fcaec16;

namespace BSConnectPoint
{
    class Parent;
}

// The connect point array (the kit's BSTArray with the ForEach this file calls)
template <class T>
class BSTArray<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // ForEach<lambda_09da1860b34a8a5904b7d8cb5fcaec16> (0x140221c10; the map names it only by the lambda's hash)
    void ForEach(const lambda_09da1860b34a8a5904b7d8cb5fcaec16& aFunctor) const;
};

namespace BSConnectPoint
{
    // src: PC_PDB_2019 (BSConnectPoint::Parents: the extra data holding a model's parent connect points)
    class Parents : public NiExtraData
    {
    public:
        BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kParents;   // 0x18
    };
}

extern const float fWorkshopItemWouldBeSnappedDistance_uValue_str;           // the snap radius setting's value (no map name)
extern const BSFixedString BSConnectPoint_Parents_TagS;   // the connect point parents' extra data name (no map name)

// The function-local static "WorkshopConnectPoints" string (used by the ForEach functor), its guard and its atexit
// destructor at the game's addresses (no map names).
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970;
void __cdecl atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_9dace970();

namespace
{
// src: reasoned name (the closure of WouldSnap's per-point test lambda; the map has no name for it). Its eleven
// references are laid out as the game's frame holds them; the ForEach functor captures it by reference.
struct lambda_WouldSnap_CheckPoint
{
    lambda_WouldSnap_CheckPoint(const TESObjectREFR& arTarget, const TESObjectREFR*& apSnappedItem,
        const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint,
        bool& abfoundTargetPoint, unsigned int& auiRejectedPoints, NiMatrix3& arktargetRotateM, NiPoint3& arkitemRotate,
        bool& abresult, float& afradiusSquared, bhkWorld*& apphysicsWorld, unsigned int& auiMatchingPoints) :
        rTarget(arTarget), rpSnappedItem(apSnappedItem), rspSnappedToPoint(arspSnappedToPoint),
        rbfoundTargetPoint(abfoundTargetPoint), ruiRejectedPoints(auiRejectedPoints), rktargetRotateM(arktargetRotateM),
        rkitemRotate(arkitemRotate), rbresult(abresult), rfradiusSquared(afradiusSquared),
        rpphysicsWorld(apphysicsWorld), ruiMatchingPoints(auiMatchingPoints)
    {
    }

    const TESObjectREFR& rTarget;
    const TESObjectREFR*& rpSnappedItem;
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& rspSnappedToPoint;
    bool& rbfoundTargetPoint;
    unsigned int& ruiRejectedPoints;
    NiMatrix3& rktargetRotateM;
    NiPoint3& rkitemRotate;
    bool& rbresult;
    float& rfradiusSquared;
    bhkWorld*& rpphysicsWorld;
    unsigned int& ruiMatchingPoints;
};
}

// src: PC_PDB_2019 (<lambda_09da1860b34a8a5904b7d8cb5fcaec16>: the functor WouldSnap hands to the connect point array's ForEach)
struct lambda_09da1860b34a8a5904b7d8cb5fcaec16
{
    lambda_09da1860b34a8a5904b7d8cb5fcaec16(const BSConnectPoint::Parent*& apPoint, const lambda_WouldSnap_CheckPoint& arCheck) :
        rpPoint(apPoint), rCheck(arCheck)
    {
    }

    const BSConnectPoint::Parent*& rpPoint;
    const lambda_WouldSnap_CheckPoint& rCheck;
};

namespace
{
// src: PC_PDB_2019 0x1401ff510
bool WouldSnap(const TESObjectREFR& arTarget, const TESObjectREFR& arItem, const TESObjectREFR* apSnappedItem,
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint)
{
    bool bresult = false;
    bhkWorld* pphysicsWorld = arItem.pParentCell ? arItem.pParentCell->GetbhkWorld() : 0;
    bool bfoundTargetPoint = false;
    unsigned int uiMatchingPoints = 0;
    unsigned int uiRejectedPoints = 0;
    if (pphysicsWorld)
    {
        float fradiusSquared = fWorkshopItemWouldBeSnappedDistance_uValue_str * fWorkshopItemWouldBeSnappedDistance_uValue_str;
        NiPoint3 kitemRotate(arItem.data.Angle);
        NiMatrix3 ktargetRotateM;
        ktargetRotateM.FromEulerAnglesZXY(arTarget.data.Angle.z, arTarget.data.Angle.x, arTarget.data.Angle.y);
        lambda_WouldSnap_CheckPoint kCheck(arTarget, apSnappedItem, arspSnappedToPoint, bfoundTargetPoint, uiMatchingPoints,
            ktargetRotateM, kitemRotate, bresult, fradiusSquared, pphysicsWorld, uiRejectedPoints);
        // src: reasoned name (a pointer-sized local the ForEach functor captures by reference). Q14: declared before
        // the Get3D call (the game stores its zero with the capture stores, ahead of the call).
        const BSConnectPoint::Parent* pPoint = 0;
        NiAVObject* p3D = arItem.Get3D();
        if (p3D)
        {
            const BSConnectPoint::Parents* pParents = static_cast<const BSConnectPoint::Parents*>(p3D->GetExtraData(BSConnectPoint_Parents_TagS));
            if (pParents)
            {
                if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970 & 1))
                {
                    anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_9dace970 |= 1;
                    new (&anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr) BSFixedString("WorkshopConnectPoints");
                    atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_9dace970);
                }
                pParents->kParents.ForEach(lambda_09da1860b34a8a5904b7d8cb5fcaec16(pPoint, kCheck));
            }
        }

        if (bfoundTargetPoint)
            return uiMatchingPoints == uiRejectedPoints ? true : bresult;
        return bresult;
    }
    return bresult;
}
}

