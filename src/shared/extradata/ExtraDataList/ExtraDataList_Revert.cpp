#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "Workshop_ExtraData.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/TESModel.h"
#include "shared/TESDataHandler.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BaseExtraList.h"
#include "types/ExtraActivateRefChildren.h"
#include "types/ExtraGroupConstraint.h"
#include "types/ExtraActorValueStorage.h"
#include "types/ExtraLinkedRef.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BGSChangeFlags {
  public:
    int iFlags;
    bool Test(unsigned bit) const { return (static_cast<unsigned>(iFlags) >> bit) & 1; }
    operator unsigned() const { return iFlags; }
};
class BGSLoadFormData {
  public:
    TESObjectREFR *GetReference();
    unsigned iFormID, uiDataSize, uiUncompressedSize;
    TESForm *pForm;
    BGSChangeFlags iChangeFlags, iOldChangeFlags;
    unsigned short usFlags;
    unsigned char FormInfo, cVersion;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class ExtraDataList : public BSIntrusiveRefCounted {
  public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void Revert(BGSLoadFormBuffer *apLoadGameBuffer);

    BSExtraData *GetExtraData(unsigned char acType) const;
    bool HasExtra(unsigned char acType) const;
    bool RemoveExtra(unsigned char acType);
};
class NiAVObject;
// Set3D occupies slot 136 in the reference table, beyond the declared base slots.
struct ReferenceMethods {
    void *inherited[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
};
// The handle comes back through a caller-owned slot passed to RemoveDroppedItem by address.
extern ObjectRefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ObjectRefHandle *);
extern void ExtraDataList_RemoveDroppedItem(ExtraDataList *, const ObjectRefHandle *);
struct ExtraModelSwap : BSExtraData {
    TESModel *pModelSwap;
};
struct ExtraItemDropper : BSExtraData {
    ObjectRefHandle hDropper;
};
struct MapMarkerData {
    char LocationName[16];
    unsigned char cFlags, cOriginalFlags;
};
struct ExtraMapMarker : BSExtraData {
    MapMarkerData *pMapData;
};
struct REF_ACTIVATE_DATA;
class RefrInteraction;
struct ExtraActorInteraction : BSExtraData {
    BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>,
             BSTArrayHeapAllocator>
        interactions;
};
template <class A, class B> struct BSTTuple {
    A First;
    B Second;
};
typedef BSTTuple<BSFixedString, BSFixedString> BoneEntry;
class BoneArray : public BSTArray<BoneEntry, BSTArrayHeapAllocator> {
  public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        BoneEntry *p;
        Iterator(BoneEntry *entry) : p(entry) {}
        Iterator &operator++() {
            ++p;
            return *this;
        }
        BoneEntry &operator*() const { return *p; }
        bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    };
    Iterator begin() { return Iterator(!size ? nullptr : static_cast<BoneEntry *>(data)); }
    Iterator end() { return Iterator(!size ? nullptr : static_cast<BoneEntry *>(data) + size); }
};
struct ExtraCulledBone : BSExtraData {
    BoneArray CulledBoneA;
};
// The two ForEach calls pass their captures by address.
struct LinkedRefVisitor {
    TESObjectREFR **ref;
    ExtraLinkedRef *links;
    bool *remove;
};
struct ActorVisitor {
    TESObjectREFR **actor;
};
namespace BSContainer {
enum ForEachResult { Continue, Stop };
}
extern BSContainer::ForEachResult BSTArray_ForEach_lambda_aa2ddf94(void *, const ActorVisitor &);
extern BSContainer::ForEachResult BSTArray_ForEach_lambda_6accfa94(void *, const LinkedRefVisitor &);
extern void BGSDestructibleObjectForm_SetSelfDamage(TESObjectREFR *, unsigned);
extern bool TESObjectREFR_GetTemporarilyPersistent(const TESObjectREFR *);
extern void TESObjectREFR_SetRefPersists(TESObjectREFR *, bool);
class ExtraScriptedAnimDependence : public BSExtraData {
  public:
    void Revert(TESObjectREFR &);
};
extern bool AnimationUtils_CullBoneHelper(TESObjectREFR &, const BSFixedString &, bool, BSFixedString &);
class ExtraObjectBreakable : public BSExtraData {
  public:
    void Revert(TESObjectREFR &);
};

extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *, unsigned);
extern void TESObjectREFR_DetachFromParentRef3D(TESObjectREFR *);
extern void TESObjectREFR_DetachAllChildRef3D(TESObjectREFR *);
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned iExtraChangeFlags[];
extern __declspec(thread) unsigned etMemContextS;
static inline bool TestFlag(unsigned short flags, unsigned bit) { return (flags >> bit) & 1; }
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};

enum ExtraType {
    kMapMarker = 0x2c,
    kLeveledCreature = 0x2d,
    kObjectInstance = 0x35,
    kItemDropper = 0x38,
    kStartingWorldOrCell = 0x48,
    kLinkedRef = 0x50,
    kActivateRefChildren = 0x53,
    kObjectHealth = 0x55,
    kModelSwap = 0x58,
    kCreatureAwakeSound = 0x79,
    kPromotedRef = 0x8c,
    kActorInteraction = 0xa9,
    kAttachRef = 0xac,
    kAttachRefChildren = 0xad,
    kGroupConstraint = 0xae,
    kScriptedAnimDependence = 0xaf,
    kWorkshop = 0xbf,
    kCulledBone = 0xc1,
    kActorValueStorage = 0xc2,
    kObjectBreakable = 0xc6,
    kIgnoredAttractKeywords = 0xc8
};

// src: PC_PDB_2019 0x1400a15f0
void ExtraDataList::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    MemoryContext context(0x5e);
    TESObjectREFR *ref = apLoadGameBuffer->GetReference();
    bool created;
    if (ref) {
        {
            ExtraModelSwap *model = static_cast<ExtraModelSwap *>(GetExtraData(kModelSwap));
            // Q14: Test the returned model pointer before calling Set3D.
            if (model ? model->pModelSwap : nullptr)
                (*reinterpret_cast<ReferenceMethods **>(ref))->Set3D(ref, nullptr, true);
            if (GetExtraData(kObjectHealth))
                BGSDestructibleObjectForm_SetSelfDamage(ref, 0);

            ObjectRefHandle dropper;
            dropper.iBits = 0;
            ExtraItemDropper *itemDropper =
                static_cast<ExtraItemDropper *>(GetExtraData(kItemDropper));
            if (itemDropper)
                dropper = itemDropper->hDropper;
            NiPointer<TESObjectREFR> spdropper;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(dropper, spdropper);
            TESObjectREFR *owner = spdropper.m_pObject;
            if (owner) {
                ExtraDataList *list = owner->spExtraList.pPtr;
                ObjectRefHandle handle;
                ExtraDataList_RemoveDroppedItem(list, TESObjectREFR_GetHandle(ref, &handle));
                spdropper = nullptr;
            }

            ExtraMapMarker *marker = static_cast<ExtraMapMarker *>(GetExtraData(kMapMarker));
            if (marker && marker->pMapData)
                marker->pMapData->cFlags = marker->pMapData->cOriginalFlags;

            if (apLoadGameBuffer->iOldChangeFlags.Test(26)) {
                ExtraActivateRefChildren *children =
                    static_cast<ExtraActivateRefChildren *>(GetExtraData(kActivateRefChildren));
                if (children)
                    children->fActivateChildrenTimer = 0;
            }

            if (HasExtra(kPromotedRef) && apLoadGameBuffer->iOldChangeFlags.Test(25) &&
                !apLoadGameBuffer->iChangeFlags.Test(25)) {
                if (TESObjectREFR_GetTemporarilyPersistent(ref))
                    TESObjectREFR_SetRefPersists(ref, false);
                RemoveExtra(kPromotedRef);
            }

            TESObjectREFR *actor = ref->cFormType == 0x41 ? ref : nullptr;
            ExtraActorInteraction *interaction =
                static_cast<ExtraActorInteraction *>(GetExtraData(kActorInteraction));
            if (actor && interaction) {
                ActorVisitor visit = {&actor};
                BSTArray_ForEach_lambda_aa2ddf94(&interaction->interactions, visit);
            }

            if (HasExtra(kGroupConstraint)) {
                ExtraGroupConstraint *constraint =
                    static_cast<ExtraGroupConstraint *>(GetExtraData(kGroupConstraint));
                if (constraint)
                    constraint->Revert(ref);
                RemoveExtra(kGroupConstraint);
            }

            if (HasExtra(kScriptedAnimDependence)) {
                ExtraScriptedAnimDependence *dependence =
                    static_cast<ExtraScriptedAnimDependence *>(
                        GetExtraData(kScriptedAnimDependence));
                if (dependence)
                    dependence->Revert(*ref);
                RemoveExtra(kScriptedAnimDependence);
            }

            if (HasExtra(kCulledBone)) {
                ExtraCulledBone *bones = static_cast<ExtraCulledBone *>(GetExtraData(kCulledBone));
                BSFixedString unusedParentBone;
                if (bones) {
                    for (const BoneEntry &entry : bones->CulledBoneA)
                        AnimationUtils_CullBoneHelper(*ref, entry.First, false, unusedParentBone);
                }
                RemoveExtra(kCulledBone);
            }

            if (HasExtra(kActorValueStorage)) {
                ExtraActorValueStorage *storage =
                    static_cast<ExtraActorValueStorage *>(GetExtraData(kActorValueStorage));
                if (storage)
                    storage->Revert();
                RemoveExtra(kActorValueStorage);
            }

            if (HasExtra(kLinkedRef) && apLoadGameBuffer->iOldChangeFlags.Test(8)) {
                ExtraLinkedRef *links = static_cast<ExtraLinkedRef *>(GetExtraData(kLinkedRef));
                if (links) {
                    TESObjectREFR *owner = ref;
                    bool remove = true;
                    LinkedRefVisitor visit = {&owner, links, &remove};
                    BSTArray_ForEach_lambda_6accfa94(&links->LinkedRefsA, visit);
                }
            }

            if (HasExtra(kObjectBreakable)) {
                ExtraObjectBreakable *object =
                    static_cast<ExtraObjectBreakable *>(GetExtraData(kObjectBreakable));
                if (object)
                    object->Revert(*ref);
                RemoveExtra(kObjectBreakable);
            }

            if (HasExtra(kIgnoredAttractKeywords))
                RemoveExtra(kIgnoredAttractKeywords);

            if (HasExtra(kWorkshop) && apLoadGameBuffer->iOldChangeFlags.Test(9)) {
                Workshop::ExtraData *workshop =
                    static_cast<Workshop::ExtraData *>(GetExtraData(kWorkshop));
                if (workshop)
                    workshop->Revert();
                RemoveExtra(kWorkshop);
            }
        }
        created = TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, ref->iFormID);
        if (created && TestFlag(ref->sInGameFormFlags, 2)) {
            TESObjectREFR_DetachFromParentRef3D(ref);
            TESObjectREFR_DetachAllChildRef3D(ref);
            RemoveExtra(kAttachRef);
            RemoveExtra(kAttachRefChildren);
        }
    } else {
        created = false;
    }
    for (unsigned char type = 0; type < 0xd6; ++type) {
        unsigned mask = iExtraChangeFlags[type];
        bool changed = false;
        if (mask && (apLoadGameBuffer->iOldChangeFlags & mask))
            changed = true;
        if ((created || (changed && !(mask & (1u << 30)))) && changed) {
            switch (type) {
            case kMapMarker:
            case kLeveledCreature:
            case kObjectInstance:
            case kStartingWorldOrCell:
            case kActivateRefChildren:
            case kCreatureAwakeSound:
            case kPromotedRef:
                break;
            default:
                RemoveExtra(type);
                break;
            }
        }
    }
}
