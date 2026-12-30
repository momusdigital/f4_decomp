#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiAVObject.h"
#include "types/ExtraRefrPath.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "NiPointer.h"

class hknpBSWorld;
class TESWorldSpace;
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* spWorldNP;
};

extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);




class TESObjectCELL : public TESForm {
public:
    char nameAndGrassLocks[0x20];
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    char cellData[0x78];
    TESWorldSpace* pWorldSpace;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    bool IsPersistent() const { return ((iFormFlags >> 13) & 1) != 0; }
    bhkWorld* GetHavokWorld() const {
        return IsInterior() ? spExtraList.pPtr->GetbhkWorld() : *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    }
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3&) const;
};

struct ReadGuard {
    BSReadWriteLock* lock;
    ReadGuard(BSReadWriteLock* p) : lock(p) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};

struct ClearVelocity {};
extern int BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(NiAVObject*, const ClearVelocity&);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;

    WorldLock(bhkWorld* owner) : mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }

    ~WorldLock() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// These two virtuals follow the form methods in the primary reference table.
struct ReferenceDispatch {
    void* formMethods[80];
    void (*Update3DPosition)(TESObjectREFR*, bool);
    void* referenceMethods[59];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

static inline const ReferenceDispatch* Methods(TESObjectREFR* ref) {
    return *reinterpret_cast<const ReferenceDispatch* const*>(ref);
}

struct MovingReference {
    TESObjectREFR* m_pObject;
    MovingReference() : m_pObject(0) {}
    MovingReference(const MovingReference& other) {
        TESObjectREFR* ref = other.m_pObject;
        if (ref)
            ref->IncRefCount();
        m_pObject = ref;
    }
    ~MovingReference() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    TESObjectREFR* operator->() const { return m_pObject; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator> MovedRefs;

// The resolver writes the single pointer that the event and array calls retain.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle&, MovingReference&);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR*, const NiPoint3&);
// The event takes the address of the same reference and a 32-bit event kind.
extern void TESObjectREFR_Events_SendTranslationEvent(const MovingReference&, int);
// Add takes an owning copy of the resolved pointer by value.
extern unsigned BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator(MovedRefs*, MovingReference);

struct lambda_ecfda5c3102a05b11775d84485693087 {
    TESObjectCELL* cell;
    const float* time;
    MovedRefs* moved;

    // The visitor returns the full 32-bit continuation code.
    int operator()(const RefHandle& href, bool& abRemove) const;
};

// src: PC_PDB_2019 0x1403c9730
int lambda_ecfda5c3102a05b11775d84485693087::operator()(const RefHandle& href, bool& abRemove) const {
    MovingReference spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(href, spref);
    if (spref.m_pObject && spref->pParentCell == cell) {
        ExtraDataList* extras = spref->spExtraList.pPtr;
        ExtraRefrPath* path;
        {
            ReadGuard guard(&extras->ExtraRWLock);
            path = static_cast<ExtraRefrPath*>(extras->ExtraData.GetExtraData(0xa1));
        }
        bool done = false;
        if (path) {
            NiPoint3 newRefPos;
            newRefPos = NiPoint3(spref->data.Location);
            NiPoint3 prevRefEuler(spref->data.Angle);
            NiPoint3 newRefEuler(prevRefEuler);
            bool balmostDoneMoving = false;
            done = path->ComputeNextPosition(prevRefEuler, *time, newRefPos, newRefEuler, balmostDoneMoving);
            TESObjectREFR_SetLocationOnReference(spref.m_pObject, newRefPos);
            if (spref.m_pObject != TESObjectREFR_pPlayerRefr)
                TESObjectREFR_SetAngleOnReference(spref.m_pObject, newRefEuler);
            if (balmostDoneMoving)
                TESObjectREFR_Events_SendTranslationEvent(spref, 2);
            if (done) {
                spref->spExtraList.pPtr->RemoveExtra(0xa1);
                abRemove = true;
                Methods(spref.m_pObject)->Update3DPosition(spref.m_pObject, false);
                TESObjectREFR_Events_SendTranslationEvent(spref, 1);
                WorldLock lock(cell->GetHavokWorld());
                BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(Methods(spref.m_pObject)->Get3D(spref.m_pObject), ClearVelocity());
            }
        }
        Methods(spref.m_pObject)->Update3DPosition(spref.m_pObject, done);
        if (!cell->IsInterior() && cell->pWorldSpace && !cell->IsPersistent() &&
            cell->GetWorldSpace()->GetCellFromWorldCoord(spref->data.Location) != cell)
            BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator(moved, spref);
    } else {
        abRemove = true;
    }
    return 1;
}
