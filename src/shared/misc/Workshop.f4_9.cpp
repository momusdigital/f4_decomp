// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x140215050  shared/misc/Workshop.cpp:10017
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
class TESDataHandler;

extern float Workshop_PlacementItemTranslLS_y;               // fallback placement distance when bound XY size is non-positive
extern NiPoint3 NiPoint3_ZERO;            // default placement angle
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;     // TESDataHandler singleton


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle Workshop_hPlacementItem;     // current workshop placement reference handle

// src: PC_PDB_2019 (class name). Reasoned intrusive refcount field at offset 0.
class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    long iRefCount;
};

// Intrusive ref-counted pointer for ExtraDataList inside NEW_REFR_DATA.
struct ExtraDataListSmartPtr {
    ExtraDataListSmartPtr() : pPtr(nullptr) {}
    __forceinline ~ExtraDataListSmartPtr()
    {
        ExtraDataList* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) {
            delete p;
        }
    }

    ExtraDataList* pPtr;
};

// src: PC_PDB_2019 (struct name). Reasoned layout of fields initialized before CreateReferenceAtLocation.
class BGSPrimitive;
class INSTANCE_FILTER;
class BGSObjectInstanceExtra;
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arAngle, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
        : kLocation(arLocation)
        , kAngle(arAngle)
        , pObject(apObject)
        , pInterior(apInterior)
        , pWorld(apWorld)
        , pReference(nullptr)
        , pAddMarker(nullptr)
        , pUnk48(nullptr)
        , spExtra()
        , pUnk58(nullptr)
        , pUnk60(nullptr)
        , bForcePersist(false)
        , bClearStillLoading(false)
        , bInitiallyDisabled(false)
        , bIsTemp(true)
        , bUnk6C(false)
        , bUnk6D(false)
    {}

    virtual void HandleExterior();

    NiPoint3 kLocation;             // 0x08
    NiPoint3 kAngle;                // 0x14
    TESBoundObject* pObject;        // 0x20
    TESObjectCELL* pInterior;       // 0x28
    TESWorldSpace* pWorld;          // 0x30
    TESObjectREFR* pReference;      // 0x38
    BGSPrimitive* pAddMarker;               // 0x40
    void* pUnk48;                   // 0x48
    ExtraDataListSmartPtr spExtra;  // 0x50
    INSTANCE_FILTER* pUnk58;                   // 0x58
    BGSObjectInstanceExtra* pUnk60;                   // 0x60
    bool bForcePersist;             // 0x68
    bool bClearStillLoading;        // 0x69
    bool bInitiallyDisabled;        // 0x6a
    bool bIsTemp;                   // 0x6b
    bool bUnk6C;                    // 0x6c
    bool bUnk6D;                    // 0x6d
};

// src: PC_PDB_2019 (class and member names).
class TESBoundObject {
public:
    float GetBoundXYSize() const;
};

// src: PC_PDB_2019 (class and member names).
class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout of camera look origin/direction and cell/worldspace pointers.
struct ContextData {
    NiPoint3 kLookPos;          // 0x00
    NiPoint3 kLookDir;          // 0x0c
    uint64_t uiUnk18;           // 0x18
    TESObjectCELL* pCell;       // 0x20
    TESWorldSpace* pWorldSpace; // 0x28
};

// Spawns a temporary workshop placement reference 1000 units below the look point and stores its handle.
void InitializePlacementReference(const ContextData& arContext, TESBoundObject& arBaseObject)
{
    NiPoint3 kPos = (arBaseObject.GetBoundXYSize() > 0.0f)
        ? (arContext.kLookPos + arContext.kLookDir * arBaseObject.GetBoundXYSize())
        : (arContext.kLookPos + arContext.kLookDir * Workshop_PlacementItemTranslLS_y);
    kPos.z -= 1000.0f;

    NEW_REFR_DATA refData(kPos, NiPoint3_ZERO, &arBaseObject, arContext.pCell, arContext.pWorldSpace);
    Workshop_hPlacementItem = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
}

} // namespace Workshop
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
