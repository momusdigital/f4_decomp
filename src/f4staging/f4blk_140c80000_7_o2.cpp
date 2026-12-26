// src/f4staging/f4blk_140c80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x140c87010
namespace f4m_140c87010 {
typedef uint64_t vfunc_t(...);

class BSAudioManager;
class BSSoundHandle;
class NiAVObject;
class NiPoint3;
namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t FUN_140c87010(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle &, char const *, float, unsigned int, BSISoundDescriptor::ExtraResolutionData *);
    float GetListenerDistance(NiPoint3 const &) const;
};
class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject *);
};

extern int64_t DAT_1458d5150;

uint64_t FUN_141ac9a70();

struct SoundHandle {
    uint32_t id;
    uint8_t flag;
    uint8_t state;
    SoundHandle() : id(0xffffffff), flag(0), state(0) {}
};

uint32_t FUN_140c87010(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    int64_t *v1;
    int64_t v2;
    uint32_t v3;
    uint8_t *v4;
    uint8_t *v5;
    char *v6;
    float v7;

    v1 = *(int64_t **)(self + -0x30);
    if (v1 != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v1 + 8)))(v1,a1 + 8);
    }
    if (*(int64_t *)(a1 + 8) == DAT_1458d5150) {
        *(uint64_t *)(self + -0x30) = 0;
        self[0x38] = (uint8_t)0x1;
    }
    v4 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if (*(int64_t *)v4 == *(int64_t *)(a1 + 8)) {
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength();
        if (v3 != 0) {
            v2 = *(int64_t *)(self + 0x20);
            if (v2 != 0) {
                v5 = (uint8_t *)FUN_141ac9a70();
                v7 = ((BSAudioManager *)(v5))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v2 + 0xa0)));
            }
            else {
                v7 = 0.0f;
            }
            SoundHandle home_8;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QString()));
            v5 = (uint8_t *)FUN_141ac9a70();
            ((BSAudioManager *)(v5))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&home_8), (char const *)(v6), v7, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
            ((BSSoundHandle *)((uint8_t *)&home_8))->SetObjectToFollow((NiAVObject *)(*(uint8_t **)(self + 0x20)));
            ((BSSoundHandle *)((uint8_t *)&home_8))->Play();
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140c87010

// @f4 0x140c87140
namespace f4m_140c87140 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class NiAVObject : public NiRefObject {
public:
  char pad_0010[0x50];
  NiPoint3 kLocalTranslate;
};
class NiNode : public NiAVObject {};

template <class T> class NiPointer {
public:
  __forceinline NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class BGSArtObjectCloneTask {
public:
  virtual ~BGSArtObjectCloneTask();
  bool PollAvailableState() const;
  char pad_0008[0x28];
  long uiRefCount;
  char pad_0034[0x8c];
  NiPointer<NiNode> spClone;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
protected:
  void ClearAnimationGraphManager();
  bool SetAnimationGraphTargets(NiAVObject &arNodeToAnimate, bool abMapBonesC);
  void *pad_0008[2];
};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
  bool CreateBackgroundSimpleManager(NiAVObject &ar3DForInfo, IO_TASK_PRIORITY aePriority);
  bool HasAnimationLoadingTask() const;
  bool IsAnimationLoadingComplete() const;
  void ClearAnimationLoadingTask();
};
class BSAnimationGraphEventSink {
public:
  virtual ~BSAnimationGraphEventSink();
};
class ReferenceEffect {
public:
  virtual ~ReferenceEffect();
  char pad_0008[0x40];
};

class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSAnimationGraphEventSink {
protected:
  bool CheckArtReady();
public:
  void *pArtObject;
  NiPoint3 FixedLocation;
  NiPointer<NiAVObject> spArtObject3D;
  void *LoadedDataSubBuffer;
  BGSArtObjectCloneTask *spCloneTask;
  bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c87140
bool SummonPlacementEffect::CheckArtReady() {
  bool bReady = !spCloneTask && spArtObject3D;
  if (spCloneTask && spCloneTask->PollAvailableState()) {
    if (!HasAnimationLoadingTask()) {
      if (spCloneTask->spClone) {
        ClearAnimationGraphManager();
        if (CreateBackgroundSimpleManager(*spCloneTask->spClone, IO_TASK_PRIORITY_DEFAULT))
          return bReady;
      } else {
        return bReady;
      }
    } else {
      if (!HasAnimationLoadingTask() || !IsAnimationLoadingComplete())
        return bReady;
      if (spCloneTask->spClone)
        SetAnimationGraphTargets(*spCloneTask->spClone, true);
    }
    spArtObject3D = spCloneTask->spClone;
    spArtObject3D->kLocalTranslate = FixedLocation;
    ClearAnimationLoadingTask();
    BGSArtObjectCloneTask *pTask = spCloneTask;
    if (pTask) {
      spCloneTask = 0;
      if (_InterlockedDecrement(&pTask->uiRefCount) == 0)
        delete pTask;
    }
    return true;
  }
  return bReady;
}
}   // namespace f4m_140c87140

// @f4 0x140c872d0
namespace f4m_140c872d0 {
struct BSAnimationGraphEvent;
template<class T> class BSTEventSink { public: virtual void ProcessEvent(const T&); };
template<class T> class BSTEventSource { public: void RegisterSink(BSTEventSink<T>* sink); };

struct BShkbAnimationGraph {
    char pad[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};
template<class T> struct BSTSmartPointer { T* pPtr; };

struct ReferenceEffect { virtual void r0(); char pad[0x40]; };
struct SimpleAnimationGraphManagerHolder {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
    char pad[0x10];
};

struct SummonPlacementEffect : ReferenceEffect, SimpleAnimationGraphManagerHolder, BSTEventSink<BSAnimationGraphEvent> {
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph);
};

// src: PC_PDB_2019 0x140c872d0
bool SummonPlacementEffect::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& arspAnimGraph)
{
    BShkbAnimationGraph* graph = arspAnimGraph.pPtr;
    if (graph) {
        graph->eventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace f4m_140c872d0

// @f4 0x140c87320
namespace f4m_140c87320 {
// What an update pass hands to the scene graph.  src: modding community (NiUpdateData)
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), unk10(0), flags(0) {}
    float time;
    void* camera;
    uint64_t unk10;
    uint32_t flags;
};

class NiAVObject;
void FUN_141ba3be0(NiAVObject* object, NiUpdateData& data);
void FUN_140d589f0(void* manager, NiAVObject* object, void* target, bool first, bool second);

extern void* DAT_145ac64f0;

struct NodeOwner;

// Returns the scene node of owner.
inline NiAVObject* GetNode(NodeOwner* owner) {
    return *reinterpret_cast<NiAVObject**>(reinterpret_cast<char*>(owner) + 0x80);
}

// Updates owner's node, then hands it with target to the manager.
void FUN_140c87320(NodeOwner* owner, void* target) {
    if (owner && target) {
        NiUpdateData data;
        FUN_141ba3be0(GetNode(owner), data);
        FUN_140d589f0(DAT_145ac64f0, GetNode(owner), target, true, false);
    }
}
}   // namespace f4m_140c87320

// @f4 0x140c873b0
namespace f4m_140c873b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c873b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c873b0

// @f4 0x140c87430
namespace f4m_140c87430 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c87430(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c87430

// @f4 0x140c874b0
namespace f4m_140c874b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c874b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c874b0

// @f4 0x140c87540
namespace f4m_140c87540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c87540(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c87540

// @f4 0x140c87590
namespace f4m_140c87590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c87590(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c87590

// @f4 0x140c87610
namespace f4m_140c87610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c87610(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c87610

// @f4 0x140c87630
namespace f4m_140c87630 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c87630(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c87630

// @f4 0x140c87660
namespace f4m_140c87660 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c87660(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c87660

// @f4 0x140c876b0
namespace f4m_140c876b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c876b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c876b0

// @f4 0x140c87790
namespace f4m_140c87790 {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add (callee of this comparer).
void FUN_140011500(void* array, const void* item);

// An instance-data object begins with the array it belongs to.  // src: reasoned
struct EquippedInstanceData {
    void* pArray;
};

// The two fields of an equipped item this comparer reads.  // src: PDB 1.10.155
struct ComparableForm {
    unsigned char vtableLowByte;   // low byte of the form's vtable pointer
    unsigned char pad[0x19];
    unsigned char cFormType;       // offset 0x1a
};

struct ComparableItem {
    const ComparableForm* pObject;
    const EquippedInstanceData* pInstanceData;
};

// Form-type comparer for equipped items.  // src: PDB 1.10.155
__int64 FUN_140c87790(const ComparableItem* a1, const ComparableItem* a2)
{
    const ComparableForm* form1 = a1->pObject;
    const ComparableForm* form2 = a2->pObject;
    if (form2->cFormType == form1->vtableLowByte)
        FUN_140011500(a1->pInstanceData->pArray, a2);
    return 1;
}
}   // namespace f4m_140c87790

// @f4 0x140c877d0
namespace f4m_140c877d0 {
void FUN_1400115b0(void* apArg1);

int FUN_140c877d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c877d0

// @f4 0x140c87810
namespace f4m_140c87810 {
struct Form_140c87810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c87810
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140c87810** form);

struct Functor_140c87810
{
    const uint8_t* formType;
    Collector_140c87810** collector;

    uint32_t operator()(Form_140c87810** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140c87810(Functor_140c87810* self, Form_140c87810** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c87810

// @f4 0x140c87850
namespace f4m_140c87850 {
void FUN_14072e470(uint8_t kind, void* object);
extern char DAT_142d32f68[];

// src: reasoned name (a constructor body written out: stores the vtable DAT_142d32f68, then registers the object with
// FUN_14072e470 under kind 11).
void** FUN_140c87850(void** object)
{
    object[0] = DAT_142d32f68;
    FUN_14072e470(11, object);
    return object;
}
}   // namespace f4m_140c87850

// @f4 0x140c878c0
namespace f4m_140c878c0 {
void FUN_1408216e0(char*);
void FUN_140c7ba00(char*);
extern char DAT_142d32c28[];
extern char DAT_142d32e58[];
extern char DAT_142d32f38[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c878c0(char* arg0)
{
    FUN_140c7ba00(arg0);
    FUN_1408216e0((arg0 + 0x48));
    *reinterpret_cast<char**>(arg0) = DAT_142d32c28;
    *reinterpret_cast<char**>((arg0 + 0x48)) = DAT_142d32e58;
    *reinterpret_cast<char**>((arg0 + 0x60)) = DAT_142d32f38;
    *reinterpret_cast<char**>((arg0 + 0x68)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x80)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x88)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x90)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x98)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace f4m_140c878c0

// @f4 0x140c87930
namespace f4m_140c87930 {
uint64_t FUN_14072e4d0(uint8_t);

extern unsigned char DAT_142d32f68[];
extern unsigned char DAT_142c5afb8[];

uint64_t FUN_140c87930(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d32f68);
    FUN_14072e4d0(11);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140c87930

// @f4 0x140c879a0
namespace f4m_140c879a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140c879a0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140c879a0

// @f4 0x140c87a20
namespace f4m_140c87a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32f68[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(unsigned char, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c87a20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d32f68;
    FUN_14072e4d0(0xb, apArg2);
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c87a20

// @f4 0x140c87a90
namespace f4m_140c87a90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (slot 0 of BSPathing::CheckLineOfSightFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSPathing::CheckLineOfSightFilter* object, unsigned int flags)
{
    object->BSPathing::CheckLineOfSightFilter::~CheckLineOfSightFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87a90

// @f4 0x140c87ae0
namespace f4m_140c87ae0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUCheckLineOfSightFilter@BSPathing@@)
class BSPathing {
public:
    struct CheckLineOfSightFilter {
    public:
        virtual ~CheckLineOfSightFilter() {}
    };
};

// src: RTTI (.?AUCheckLineOfSightFilterMisc@@)
struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter {
public:
    virtual ~CheckLineOfSightFilterMisc() {}
};

// src: RTTI (slot 0 of CheckLineOfSightFilterMisc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckLineOfSightFilterMisc* object, unsigned int flags)
{
    object->CheckLineOfSightFilterMisc::~CheckLineOfSightFilterMisc();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87ae0

// @f4 0x140c87b30
namespace f4m_140c87b30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class RefObject_140c87b30
{
public:
    virtual ~RefObject_140c87b30();
    virtual void DeleteThis();

    uint32_t refCount;      // 0x08
};

class Handle_140c87b30
{
public:
    ~Handle_140c87b30() throw()
    {
        RefObject_140c87b30* p = object;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->DeleteThis();
    }

    RefObject_140c87b30* object;
};

class Base_FUN_140c4e550
{
public:
    virtual ~Base_FUN_140c4e550() throw();

    char pad08[0xb8 - 0x8];
};

class SummonCreatureEffect : public Base_FUN_140c4e550
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    virtual ~SummonCreatureEffect() throw();
    void FUN_140c50020() throw();
    void* FUN_140c87b30(uint32_t flags);

    Handle_140c87b30 object;    // 0xb8
};

inline SummonCreatureEffect::~SummonCreatureEffect() throw()
{
    FUN_140c50020();
}

void* SummonCreatureEffect::FUN_140c87b30(uint32_t flags)
{
    this->SummonCreatureEffect::~SummonCreatureEffect();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140c87b30

// @f4 0x140c87bb0
namespace f4m_140c87bb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SummonPlacementEffect;

void FUN_140c869a0(SummonPlacementEffect* object);  // SummonPlacementEffect's destructor

// src: RTTI (slot 0 of SummonPlacementEffect's vtable, .?AVSummonPlacementEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SummonPlacementEffect* object, unsigned int flags)
{
    FUN_140c869a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c87bb0

// @f4 0x140c87c20
namespace f4m_140c87c20 {
struct Data24 {
	uint32_t data0;
	uint32_t data4;
	uint32_t data8;
	uint32_t dataC;
	uint32_t data10;
	uint32_t data14;
	uint32_t data18;
	uint32_t data1C;
	uint32_t data20;
};

struct Array24 {
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

uint32_t FUN_140c87c20(Array24* array, Data24* element)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
	uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x24);
	Data24* dest = (Data24*)array->allocator.data + index;
	if (dest) {
		*dest = *element;
	}
	return index;
}
}   // namespace f4m_140c87c20

// @f4 0x140c87cb0
namespace f4m_140c87cb0 {
class MemoryManager;
class SummonPlacementEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern SummonPlacementEffect* FUN_140c878c0(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual SummonPlacementEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
SummonPlacementEffect* ConcreteTempEffectFactory<SummonPlacementEffect, static_cast<TEMP_EFFECT_TYPE>(11)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xa0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140c878c0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140c87cb0

// @f4 0x140c87d00
namespace f4m_140c87d00 {
struct NiRTTI;
extern const NiRTTI DAT_145a6af40;

class SummonPlacementEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SummonPlacementEffect::GetRTTI() const
{
    return &DAT_145a6af40;
}
}   // namespace f4m_140c87d00

// @f4 0x140c87d10
namespace f4m_140c87d10 {
class SummonPlacementEffect;

unsigned int FUN_140c87d10(const SummonPlacementEffect*)
{
    return 0xbu;
}
}   // namespace f4m_140c87d10

// @f4 0x140c87d20
namespace f4m_140c87d20 {
struct Object_140c87d20
{
    uint8_t FUN_140c87d20() const;

    uint8_t unk00[0x98];
    uint8_t value; // 0x98
};

// Returns the field at 0x98.
uint8_t Object_140c87d20::FUN_140c87d20() const
{
    return value;
}
}   // namespace f4m_140c87d20

// @f4 0x140c87d30
namespace f4m_140c87d30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140c87d30(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c87d30

// @f4 0x140c87d40
namespace f4m_140c87d40 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_140c87d40(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c87d40

// @f4 0x140c87d50
namespace f4m_140c87d50 {
// FUN_140c87d50: returns the 32-bit handle at +0xB0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c87d50 {
    Handle_140c87d50(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c87d50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t handle;  // B0

    Handle_140c87d50 FUN_140c87d50();
};

Handle_140c87d50 Object_140c87d50::FUN_140c87d50()
{
    return Handle_140c87d50(handle);
}
}   // namespace f4m_140c87d50

// @f4 0x140c87d60
namespace f4m_140c87d60 {
// FUN_140c87d60: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140c87d60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140c87d60 {
    uint64_t unk00;  // 00

    void FUN_140c87d60(Inner_140c87d60* a_object);
};

void Object_140c87d60::FUN_140c87d60(Inner_140c87d60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140c87d60

// @f4 0x140c87d80
namespace f4m_140c87d80 {
// src: REASONED copies the observed fields in order.
void CopyDword0To98And4To9CAnd8ToA0(uint32_t* dest, const uint32_t* src) {
    dest[38] = src[0];
    dest[39] = src[1];
    dest[40] = src[2];
}
}   // namespace f4m_140c87d80

// @f4 0x140c87da0
namespace f4m_140c87da0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c87da0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c87da0

// @f4 0x140c87dc0
namespace f4m_140c87dc0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c87dc0(void **item);
};

bool HolderStub::FUN_140c87dc0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c87dc0

// @f4 0x140c87e00
namespace f4m_140c87e00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c87e00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c87e00

// @f4 0x140c87e10
namespace f4m_140c87e10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c87e10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c87e10

// @f4 0x140c87e60
namespace f4m_140c87e60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c87e60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c87e60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c87e60* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c87e60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c87e60(void* context, Entry140c87e60** item)
{
    EntryManager140c87e60* manager = DAT_1458cd0a0;
    Entry140c87e60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c87e60

// @f4 0x140c87eb0
namespace f4m_140c87eb0 {
extern void *AllocateDefaultAlignedBytes(size_t);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct Context {
  unsigned previous;
  Context(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct MagicTarget;
struct MagicItem;
enum Archetype {
  Demoralize = 7,
  TurnUndead = 24,
  Rally = 38,
  Calm = 6,
  Frenzy = 8,
  Banish = 42
};
struct EffectSetting {
  char formAndData[0xd0];
  Archetype archetype;
};
struct EffectItem {
  float magnitude;
  unsigned area, duration;
  EffectSetting *setting;
};
struct DispatchTable;
extern const DispatchTable DAT_142d332e8;
extern const DispatchTable DAT_142d33408;
extern const DispatchTable DAT_142d331c8;
extern const DispatchTable DAT_142d33648;
extern const DispatchTable DAT_142d33768;
extern const DispatchTable DAT_142d33528;
struct ValueModifierEffect {
  const DispatchTable *dispatch;
  unsigned char activeEffectState[0x90];
  void *actorValue;
  float value;
  static void *operator new(size_t size) {
    return AllocateDefaultAlignedBytes(size);
  }
  ValueModifierEffect(MagicTarget *target, MagicItem *spell, EffectItem *item) {
    FUN_140c8a820(target, spell, item);
  }
  void FUN_140c8a820(MagicTarget *, MagicItem *, EffectItem *) throw();
};
struct DemoralizeEffect : ValueModifierEffect {
  DemoralizeEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d332e8;
  }
};
struct TurnUndeadEffect : ValueModifierEffect {
  TurnUndeadEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d33408;
  }
};
struct RallyEffect : ValueModifierEffect {
  RallyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d331c8;
  }
};
struct CalmEffect : ValueModifierEffect {
  CalmEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d33648;
  }
};
struct FrenzyEffect : ValueModifierEffect {
  FrenzyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d33768;
  }
};
struct BanishEffect : ValueModifierEffect {
  BanishEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DAT_142d33528;
  }
};

ValueModifierEffect *FUN_140c87eb0(MagicTarget *target, MagicItem *spell,
                                   EffectItem *item) {
  Context context(0x5c);
  ValueModifierEffect *result = 0;
  if (item) {
    switch (item->setting->archetype) {
    case Demoralize:
      result = new DemoralizeEffect(target, spell, item);
      break;
    case TurnUndead:
      result = new TurnUndeadEffect(target, spell, item);
      break;
    case Rally:
      result = new RallyEffect(target, spell, item);
      break;
    case Calm:
      result = new CalmEffect(target, spell, item);
      break;
    case Frenzy:
      result = new FrenzyEffect(target, spell, item);
      break;
    case Banish:
      result = new BanishEffect(target, spell, item);
      break;
    }
  }
  context.restore();
  return result;
}
}   // namespace f4m_140c87eb0
