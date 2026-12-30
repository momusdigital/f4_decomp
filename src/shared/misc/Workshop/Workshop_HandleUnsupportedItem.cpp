#include "ActorValueOwner.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BGSKeyword.h"
template<class T, class U> struct BSTTuple;

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Storage {};
template<class Interface> class BSPointerHandleSmartPointer;
class ActorValueInfo;
class Projectile;
class TESBoundObject : public TESForm {};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
struct TESObjectREFRMethods {
    void* formAndReferenceMethods[181];
    const Projectile* (*IsProjectile)(const TESObjectREFR*);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char eventSinks[0x58 - 0x30];
    ActorValueOwner actorValues;
    char referenceData[0xe0 - 0x60];
    TESBoundObject* objectReference;
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void SetLinkedRef(TESObjectREFR*, BGSKeyword*) throw();
    TESBoundObject* GetOriginalObjectReference() const throw();
    const Projectile* IsProjectile() const {
        return (*reinterpret_cast<const TESObjectREFRMethods* const*>(this))->IsProjectile(this);
    }
};
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern ActorValueInfo* WorkshopStacksWhenSnappedAV_pForm;

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm*) throw();
};

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned) throw(); }

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>&, TESObjectREFR*&) throw();

struct FormEntry {
    unsigned formID;
    FormEntry* next;
};
extern unsigned Workshop_ScrappableItemsMap_uiSize, Workshop_BuildableItemsMap_uiSize;
extern FormEntry *Workshop_ScrappableItemsMap_pTable, *Workshop_ScrappableItemsMap_pTerminator, *Workshop_BuildableItemsMap_pTable, *Workshop_BuildableItemsMap_pTerminator;
static inline bool ContainsForm(unsigned id, FormEntry* const& entries, const unsigned& capacity, FormEntry* const& sentinel) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    if (entries) {
        FormEntry* entry = entries + ((capacity - 1) & crc);
        if (entry && entry->next) {
            do {
                if (entry->formID == id) return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return false;
}
template<> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > {
public:
    TESObjectREFR* ptr;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) throw() : ptr(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ptr); }
    ~BSPointerHandleSmartPointer() throw() { if (ptr) ptr->DecRef(); }
};
namespace Workshop {
struct ContextData;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ChildPointer;
bool ItemHasScrapComponents(const TESObjectREFR&) throw();
void QueueDropUnsupportedItem(TESObjectREFR&) throw();
void DeleteWorkshopItem(TESObjectREFR*);
void DestroyItem(const ContextData&, ChildPointer&, bool, bool, bool) throw();
void ScrapReference(const ContextData&, ChildPointer&, BSTArray<BSTTuple<TESBoundObject*, unsigned>, BSTArrayHeapAllocator>*) throw();

// src: PC_PDB_2019 0x14020e870
void HandleUnsupportedItem(const ContextData& arContext, TESObjectREFR& arChild) {
    if (WorkshopStackedItemParentObject_pForm) arChild.SetLinkedRef(0, WorkshopStackedItemParentObject_pForm);
    bool ordinaryItem = !arChild.IsProjectile();
    if (TESContainer::ContainerCanHoldForm(arChild.objectReference) && ordinaryItem) return;
    TESObjectREFR* actor = arChild.cFormType == 0x41 ? &arChild : 0;
    unsigned id = (actor ? arChild.GetOriginalObjectReference() : arChild.objectReference)->iFormID;
    if (ContainsForm(id, Workshop_ScrappableItemsMap_pTable, Workshop_ScrappableItemsMap_uiSize, Workshop_ScrappableItemsMap_pTerminator)) {
        ChildPointer spchild(arChild.GetHandle());
        ScrapReference(arContext, spchild, 0);
    } else if (WorkshopStacksWhenSnappedAV_pForm && arChild.actorValues.GetActorValue(*WorkshopStacksWhenSnappedAV_pForm) != 0.0f) {
        ChildPointer spchild(arChild.GetHandle());
        DestroyItem(arContext, spchild, true, false, true);
    } else if (ContainsForm(id, Workshop_BuildableItemsMap_pTable, Workshop_BuildableItemsMap_uiSize, Workshop_BuildableItemsMap_pTerminator) || ItemHasScrapComponents(arChild)) {
        QueueDropUnsupportedItem(arChild);
    } else {
        DeleteWorkshopItem(&arChild);
    }
}
}
