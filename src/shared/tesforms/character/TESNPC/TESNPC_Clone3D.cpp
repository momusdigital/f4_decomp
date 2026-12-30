#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"

class NiAVObject : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* pObject;
    void clear() {
        T* old = pObject;
        if (old) {
            pObject = 0;
            old->DecRefCount();
        }
    }
};
class NiCamera;
struct NiUpdateData {
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class BipedAnim {
public:
    long refCount;
    char animationData[0x1e54];
    BipedAnim(TESObjectREFR*, bool) throw();
    ~BipedAnim() throw();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* mem) { MemoryManager::Instance().Deallocate(mem, false); }
    void InitRoot(const TESObjectREFR&, NiAVObject&) throw();
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
class BipedOwner : public BipedPtr {
public:
    BipedOwner(const BipedPtr& source) {
        pPtr = source.pPtr;
        if (source.pPtr) _InterlockedIncrement(&source.pPtr->refCount);
    }
    void reset(BipedAnim* next) {
        BipedAnim* old = pPtr;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->refCount);
            pPtr = next;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
    void release() {
        BipedAnim* old = pPtr;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
struct ReferenceMethods {
    void* beforeGetBiped[162];
    const BipedPtr& (*GetBiped)(TESObjectREFR*);
    void* getFirstPersonBiped;
    void (*SetBiped)(TESObjectREFR*, const BipedPtr&);
    static const ReferenceMethods& Get(const TESObjectREFR* ref) {
        return **reinterpret_cast<const ReferenceMethods* const*>(ref);
    }
};
class TESBoundObject : public TESForm {
public:
    char boundData[0x48];
    struct Methods {
        void* beforeClone3D[94];
        void (*Clone3D)(TESBoundObject*, TESObjectREFR*, NiPointer<NiAVObject>&);
    };
    void CloneReference(TESObjectREFR* ref, NiPointer<NiAVObject>& node) {
        (*reinterpret_cast<Methods**>(this))->Clone3D(this, ref, node);
    }
};
class TESActorBaseData {
public:
    bool GetUsesLeveledTemplate(unsigned) const;
    void CalcTemplateForRef(TESObjectREFR*, bool);
};
class TESNPC : public TESBoundObject, public TESActorBaseData {
public:
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&);
};
extern bool TESObjectREFR_HasLeveledCreatureCalced(const TESObjectREFR*);
extern void TESBoundObject_Clone3D_bool(TESBoundObject*, TESObjectREFR*, NiPointer<NiAVObject>&, bool);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);

// src: PC_PDB_2019 0x1405b8af0
void TESNPC::Clone3D(TESObjectREFR* apRef, NiPointer<NiAVObject>& arsp3d) {
    TESObjectREFR* ref = apRef;
    arsp3d.clear();
    if (GetUsesLeveledTemplate(~0u)) {
        if (!ref) return;
        if (!TESObjectREFR_HasLeveledCreatureCalced(ref)) {
            TESBoundObject* previous = ref->data.pObjectReference;
            CalcTemplateForRef(ref, false);
            if (previous != ref->data.pObjectReference)
                ref->data.pObjectReference->CloneReference(ref, arsp3d);
        }
    }
    if (!ref) return;
    BipedOwner spBipedAnim(ReferenceMethods::Get(ref).GetBiped(ref));
    if (!spBipedAnim.pPtr) {
        spBipedAnim.reset(new BipedAnim(ref, false));
        ReferenceMethods::Get(ref).SetBiped(ref, spBipedAnim);
    }
    TESBoundObject_Clone3D_bool(this, ref, arsp3d, false);
    if (arsp3d.pObject) {
        spBipedAnim.pPtr->InitRoot(*ref, *arsp3d.pObject);
        NiUpdateData UpdateData;
        NiAVObject_Update(arsp3d.pObject, UpdateData);
    }
    spBipedAnim.release();
}
