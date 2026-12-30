#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <new>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/TESContainer.h"
#include "types/ExtraLinkedRef.h"
#include "types/BaseExtraList.h"


namespace BSScript {
    struct IObjectHandlePolicy {
        virtual ~IObjectHandlePolicy();
        virtual void unk08(); virtual void unk10(); virtual void unk18();
        virtual void unk20(); virtual void unk28(); virtual void unk30();
        virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) = 0;
    };

    class MergedBoundScript {
    public:
        ~MergedBoundScript();   // 0x140cf8360
        uint64_t unk00;
        uint64_t unk08;
    };

    class ObjectBindPolicy {
    public:
        void CallGetBoundInfo(uint64_t auiHandle, bool abUnk, BSScrapArray<MergedBoundScript>& arScripts) const {
            GetBoundInfoImpl(auiHandle, abUnk, arScripts);
        }
    private:
        void GetBoundInfoImpl(uint64_t auiHandle, bool abUnk, BSScrapArray<MergedBoundScript>& arScripts) const; // 0x1426e4f60
    };
}



class ExtraDataList {
public:
    uint64_t unk00;
    BaseExtraList baseExtra; // 0x8 (size 0x18)
    BSReadWriteLock lock;    // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const; // 0x14008b660
};

struct InventoryEntry {
    uint64_t unk00;
    uint64_t unk08;
};

class BGSInventoryList {
public:
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryEntry* items;   // 0x58 (16 B elements)
    uint64_t unk60;
    uint32_t count;          // 0x68
    uint32_t unk6c;
    uint64_t unk70;
    BSReadWriteLock lock;    // 0x78

    struct SimpleIter {
        InventoryEntry* pCur;
        explicit SimpleIter(InventoryEntry* ap) : pCur(ap) {}
        InventoryEntry& operator*() const { return *pCur; }
        SimpleIter& operator++() { ++pCur; return *this; }
        bool operator!=(const SimpleIter& arOther) const { return pCur != arOther.pCur; }
    };

    SimpleIter begin() const { return SimpleIter(!count ? 0 : items); }
    SimpleIter end() const { return SimpleIter(!count ? 0 : items + count); }
};

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { if (pLock) pLock->LockForRead(); }
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        T* p = static_cast<T*>(QBuffer());
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arVal) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(T));
        if (idx != 0xffffffff) {
            T* slot = static_cast<T*>(QBuffer()) + idx;
            if (slot) {
                new (slot) T(arVal);
            }
        }
    }

    T& operator[](uint32_t auiIdx) { return static_cast<T*>(QBuffer())[auiIdx]; }

    struct iterator : public BSTArrayIteratorBase {
        T* pCur;
        explicit iterator(T* ap) : pCur(ap) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(QBuffer())); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(QBuffer()) + size); }
};

struct FormEntry {
    uint64_t key;
    TESForm* value;
    FormEntry* next;
};

struct FormTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormEntry* sentinel;
    uint64_t unk20;
    FormEntry* entries;

    static inline bool IsEmpty(const FormEntry* apCur, const FormEntry* apBound) {
        return apCur < apBound && apCur->next == 0;
    }

    struct iterator {
        FormEntry* pCur;
        FormEntry* pBound;
        iterator() : pCur(0), pBound(0) {}
        iterator(FormEntry* apFirst, FormEntry* apLast) : pCur(apFirst), pBound(apLast) {}
        void SkipEmpty() {
            while (IsEmpty(pCur, pBound)) {
                ++pCur;
            }
        }
        TESForm* operator*() const { return pCur ? pCur->value : 0; }
        iterator& operator++() {
            do {
                ++pCur;
            } while (IsEmpty(pCur, pBound));
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.pCur = entries;
            it.pBound = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    iterator end() {
        FormEntry* pEnd = entries ? entries + capacity : 0;
        return iterator(pEnd, pEnd);
    }
};

struct GameVM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pSinksA_pBuffer;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    BSScript::IVirtualMachine* vm;
};

struct FindRefFunctor {
    TESObjectREFR* refer;
    uint8_t found;
    uint32_t uiStackID;
};

struct DeferredContainerContext {
    void* scratch;
    FindRefFunctor* functor;
};

struct VMRefPtr {
    BSScript::IVirtualMachine* pPtr;
    explicit VMRefPtr(BSScript::IVirtualMachine* ap) : pPtr(0) {
        if (ap) {
            pPtr = ap;
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        }
    }
    ~VMRefPtr() {
        if (pPtr && (_InterlockedExchangeAdd(reinterpret_cast<long*>(&pPtr->uiRefCount), -1) - 1) == 0) {
            delete pPtr;
        }
    }
    BSScript::IVirtualMachine* operator->() const { return pPtr; }
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern FormTable* TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

bool TESForm_IsCreated(const TESForm* apForm);
bool Workshop_IsWorkshopItem(const TESObjectREFR* apRef);
bool TESObjectREFR_GetRefPersists(const TESObjectREFR* apRef);
bool ExtraLinkedRef_HasLinkedRef(const BSExtraData* apExtra, BGSKeyword* apKeyword);
bool TESObjectREFR_IsPromoted(const TESObjectREFR* apRef);

// The handle table.  src: PC_PDB_2019 (class name, Entry members)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    class Entry {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PC_PDB_2019 0x14000ac90
    // Q14: the engine's own body, defined so the caller knows what the out-of-line call may write
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits) {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != uiEntryIndex) {
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};


uint32_t TESObjectREFR_FindRefFunctor_operator_call(FindRefFunctor* apFunctor, void* apItem);
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_18238e6a(TESContainer* apContainer, DeferredContainerContext* apContext);
void BSScript_MergedBoundScript_dtor(BSScript::MergedBoundScript* apScript);
void TESObjectREFR_SetRefPersists(TESObjectREFR* apRef, bool abPersists);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* TESObjectREFR_GetHandle(TESObjectREFR* apRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apOut);
void DeferredDeleter_Add_BSPointerHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
void BGSDynamicPersistenceManager_DemoteReference(void* apMgr, TESObjectREFR* apRef, TESForm* apForm, bool abUnk);
void TESObjectREFR_SetWantsDelete(TESObjectREFR* apRef, bool abWantsDelete);

static inline bool IsFormDeleted(const TESForm* apForm) {
    return (apForm->iFormFlags >> 5) & 1;
}

// Q14: the form-type check as a small inline helper returning the reference or null
static inline TESObjectREFR* AsReference(TESForm* apForm) {
    return apForm->cFormType == 0x41 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

static inline bool IsFormFlagB(const TESForm* apForm) {
    return (apForm->iFormFlags >> 11) & 1;
}

// L0582: keep the handle resolver visible so the caller can track the output pointer.
static inline NiPointer<TESObjectREFR> Resolve(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle)
{
    NiPointer<TESObjectREFR> out;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, out);
    return out;
}

namespace {
// src: PC_PDB_2019 0x140cf3b20
void LoadGameCleanUp()
{
    VMRefPtr spVM(BSTSingletonSDMBase_pinstanceS_GameVM->vm);
    BSScrapArray<NiPointer<TESObjectREFR> > deletedrefsA;
    BSScrapArray<NiPointer<TESObjectREFR> > demoteRefsA;

    TESForm_AllFormsMapLock.LockForRead();

    // L0367: binding the global pointer by reference preserves the table and entry registers.
    FormTable* const& table = TESForm_pAllForms;
    FormTable::iterator start = table->begin();
    FormTable::iterator formiter;
    // Keep the cursor store separate from the bound, as in library entry 1423.
    (&formiter.pCur)[0] = start.pCur;
    formiter.pBound = start.pBound;
    FormTable::iterator formEnd = table->end();
    TESForm* findRef = 0;
    for (; formiter != formEnd; ) {
        if (formiter.pCur)
            findRef = formiter.pCur->value;
        ++formiter;
        if (findRef) {
            TESObjectREFR* rawRef = findRef->IsReference();
            if (rawRef) {
                NiPointer<TESObjectREFR> ref(rawRef);
                if (TESForm_IsCreated(ref)) {
                    if (Workshop_IsWorkshopItem(ref) && TESObjectREFR_GetRefPersists(ref)) {
                        BGSKeyword* keyword = WorkshopStackedItemParentObject_pForm;
                        if (keyword) {
                            ExtraDataList* extra = ref->spExtraList.pPtr;
                            BSExtraData* linked = 0;
                            {
                                BSAutoReadLock lock(extra->lock);
                                linked = extra->baseExtra.GetExtraData(0x50);
                            }
                            if (linked && ExtraLinkedRef_HasLinkedRef(linked, keyword)) {
                                demoteRefsA.push_back(ref);
                            }
                        }
                    } else {
                        if ((IsFormDeleted(ref) || (AsReference(ref) && IsFormFlagB(ref))) && !TESObjectREFR_IsPromoted(ref)) {
                        NiPointer<TESObjectREFR> spcontainer = Resolve(ref->spExtraList.pPtr->GetContainerReferenceHandle());

                        bool bAdd = true;
                        if (spcontainer) {
                            FindRefFunctor functor;
                            functor.refer = ref;
                            functor.found = 0;
                            functor.uiStackID = 0;

                            BGSInventoryList* invList = spcontainer->pInventoryList;
                            if (invList) {
                                BSAutoReadLock lock(invList->lock);
                                for (InventoryEntry& item : *invList) {
                                    if (TESObjectREFR_FindRefFunctor_operator_call(&functor, &item) != 1)
                                        break;
                                }
                            } else {
                                TESContainer* cont = TESObjectREFR_HasContainer(spcontainer);
                                if (cont) {
                                    DeferredContainerContext ctx;
                                    ctx.scratch = BGSInventoryItem_GetScratchItem();
                                    ctx.functor = &functor;
                                    TESContainer_ForEachContainerObject_lambda_18238e6a(cont, &ctx);
                                }
                            }
                            if (functor.found)
                                bAdd = false;
                        }
                        if (bAdd) {
                            if (!IsFormDeleted(ref)) {
                                BSScrapArray<BSScript::MergedBoundScript> scriptsA;
                                BSScript::IObjectHandlePolicy& policy = spVM->GetObjectHandlePolicy();
                                uint64_t objHandle = policy.GetHandleForObject(0x40, ref);
                                BSScript::ObjectBindPolicy& bindPolicy = spVM->GetObjectBindPolicy();
                                bindPolicy.CallGetBoundInfo(objHandle, false, scriptsA);
                                if (scriptsA.size == 0) {
                                    deletedrefsA.push_back(ref);
                                }
                            } else {
                                deletedrefsA.push_back(ref);
                            }
                        }
                        }
                    }
                }
            }
        }
    }

    TESForm_AllFormsMapLock.UnlockRead();

    for (uint32_t i = 0; i < deletedrefsA.size; ++i) {
        TESObjectREFR_SetWantsDelete(deletedrefsA[i], true);
    }

    // Q14: the elements read through the array's buffer member
    for (uint32_t i = 0; i < deletedrefsA.size; ++i) {
        if (TESObjectREFR_GetRefPersists(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i])) {
            TESObjectREFR_SetRefPersists(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i], false);
        }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
        DeferredDeleter_Add_BSPointerHandle(*TESObjectREFR_GetHandle(static_cast<NiPointer<TESObjectREFR>*>(deletedrefsA.data)[i], &h));
    }

    for (NiPointer<TESObjectREFR>& r : demoteRefsA) {
        if (r) {
            BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, r, r, false);
        }
    }
}
}
