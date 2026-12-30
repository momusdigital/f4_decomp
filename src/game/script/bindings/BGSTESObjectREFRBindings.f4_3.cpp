// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSReadWriteLock.h"
#include "BSExtraData.h"

// @f4 0x141403c20  game/script/bindings/BGSTESObjectREFRBindings.cpp:4079
#pragma push_macro("VF_PAD")
#pragma push_macro("VF_PAD10")
// src: PC_PDB_2019 0x141403c20


template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    Handle handle;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;
    BSExtraData* pHead;
    void* ppTail;
};

class ExtraDataList {
public:
    char pHead[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;

    void SetAttachRef(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
    void AddAttachRefChild(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
};

class TESForm {
public:
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf28();
    virtual void vf30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int arg);
#define VF_PAD(n) virtual void p##n()
#define VF_PAD10(p) VF_PAD(p##0); VF_PAD(p##1); VF_PAD(p##2); VF_PAD(p##3); VF_PAD(p##4); VF_PAD(p##5); VF_PAD(p##6); VF_PAD(p##7); VF_PAD(p##8); VF_PAD(p##9)
    VF_PAD10(a); VF_PAD10(b); VF_PAD10(c); VF_PAD10(d); VF_PAD10(e); VF_PAD10(f);
    VF_PAD10(g); VF_PAD10(h); VF_PAD10(i); VF_PAD10(j); VF_PAD10(k); VF_PAD10(l);
    VF_PAD(m0); VF_PAD(m1); VF_PAD(m2); VF_PAD(m3); VF_PAD(m4); VF_PAD(m5);
    virtual void* vf460();

    bool IsCreated() const;
    void SetInGameFormFlags(unsigned short flags, bool set);
};

class TESObjectREFR : public TESForm {
public:
    char ppTail[0xf8];
    ExtraDataList* extraList;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void StoreRefAttachNodeInitialPosition();
    void UnregisterFromPrecomputedVisibility() const;
    void AttachToParentRef3D();
};

extern unsigned char bUseAttachRefController_uValue_str;

void AttachRefHelper(TESObjectREFR* arAttachParent, TESObjectREFR* arAttachChild) {
    if (!arAttachChild->IsCreated()) {
        return;
    }

    arAttachChild->AddChange(0x40000000);
    ExtraDataList* childExtra = arAttachChild->extraList;
    childExtra->SetAttachRef(arAttachParent->GetHandle());
    arAttachChild->SetInGameFormFlags(4, true);
    arAttachParent->SetInGameFormFlags(4, true);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hchildRef = arAttachChild->GetHandle();
    do {
        if (arAttachParent->vf460()) {
            bool has = false;
            {
                ExtraDataList* extra = arAttachParent->extraList;
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
                has = extra->list.HasExtra(0xad);
            }
            if (!has) {
                arAttachParent->extraList->AddAttachRefChild(hchildRef);
                arAttachParent->StoreRefAttachNodeInitialPosition();
                break;
            }
        }
        arAttachParent->extraList->AddAttachRefChild(hchildRef);
    } while (false);

    if (arAttachChild->vf460()) {
        if (!bUseAttachRefController_uValue_str) {
            arAttachChild->UnregisterFromPrecomputedVisibility();
        }
        arAttachChild->AttachToParentRef3D();
    }
}
#pragma pop_macro("VF_PAD")
#pragma pop_macro("VF_PAD10")
