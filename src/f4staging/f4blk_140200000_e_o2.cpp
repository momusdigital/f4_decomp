// src/f4staging/f4blk_140200000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14020e120
namespace f4m_14020e120 {
uint64_t FUN_1403fcb00(uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t FUN_14020e120(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    FUN_1403fcb00(value1, value3, 0, 1);
    return 1;
}
}   // namespace f4m_14020e120

// @f4 0x14020e150
namespace f4m_14020e150 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void* vf170(void*);
};

struct Object2
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
    void FUN_14020e150();
};

struct Object3
{
    int m0; // +0x0
};

extern int DAT_1438cce00;
extern uint32_t DAT_1458dfe3c;
extern unsigned char DAT_1438cc980[];
void* FUN_140153f00(Object*);
void FUN_1401f5900(int);
Object* FUN_1403eb590(void*);
Object3* FUN_140411410(Object*, void*);
void* FUN_141b0efd0(void*, int32_t, int, bool);
void* FUN_141b0f450(void*, void*);

void Object2::FUN_14020e150()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0efd0(DAT_1438cc980, 0x110, 0x10, 1);
    Object* value5;
    if (result2)
    {
        value5 = ((Object*)FUN_1403eb590(result2));
    }
    else
    {
        value5 = 0;
    }
    FUN_140153f00(value5);
    value5->vf170(this->me0);
    Object3* __restrict result6;
    {
        __int64 tmp;
        result6 = (Object3*)(FUN_140411410(value5, &tmp));
    }
    DAT_1458dfe3c = result6->m0;
    auto t1 = result6->m0;
    FUN_1401f5900(t1);
}
}   // namespace f4m_14020e150

// @f4 0x14020e260
namespace f4m_14020e260 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSComponent: its scrap item at 0x98)
class BGSComponent : public TESForm
{
public:
    char cData2[0x98 - 0x1b];
    TESForm* pScrapItem;
};

// A component and its count.  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, 16 bytes)
struct ComponentEntry
{
    TESForm* pComponent;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (TESObjectMISC: its components at 0x158)
class TESObjectMISC : public TESForm
{
public:
    char cData2[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

// src: PC_PDB_2019 (TESObjectREFR: data.objectReference at 0xe0)
class TESObjectREFR
{
public:
    char cData[0xe0];
    TESForm* pObjectReference;
};

// The lambda of ItemHasScrapComponents: notes a component that can be scrapped into an item.
struct HasScrapComponentFunctor
{
    explicit HasScrapComponentFunctor(bool& arbResult) : rbResult(arbResult) {}
    HasScrapComponentFunctor(const HasScrapComponentFunctor& arOther) : rbResult(arOther.rbResult) {}

    BSContainer::ForEachResult operator()(const ComponentEntry& arEntry) const
    {
        const TESForm* pComponent = arEntry.pComponent;
        if (pComponent->cFormType == 8 && static_cast<const BGSComponent*>(pComponent)->pScrapItem)
            rbResult = true;
        return BSContainer::Continue;
    }

    bool& rbResult;
};

namespace Workshop
{
    bool ItemHasScrapComponents(const TESObjectREFR& arRef);
}

// Whether the reference's base object is a misc object with a component that scraps into an item.
// src: PC_PDB_2019 0x14020e260
bool Workshop::ItemHasScrapComponents(const TESObjectREFR& arRef)
{
    bool result = false;
    TESForm* pBase = arRef.pObjectReference;
    TESObjectMISC* pMisc = pBase && pBase->cFormType == 0x23 ? static_cast<TESObjectMISC*>(pBase) : 0;
    if (pMisc)
    {
        BSTArray<ComponentEntry>* pComponents = pMisc->pComponents;
        if (pComponents)
            pComponents->ForEach(HasScrapComponentFunctor(result));
    }
    return result;
}
}   // namespace f4m_14020e260

// @f4 0x14020e2e0
namespace f4m_14020e2e0 {
void* FUN_14020e2e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14020e2e0

// @f4 0x14020e2f0
namespace f4m_14020e2f0 {
bool FUN_14020e2f0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value51 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
        if (!(value51 == 0)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value151) = 1;
        }
    }
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value211);
    return value261 == static_cast<uint8_t>(0);
}
}   // namespace f4m_14020e2f0

// @f4 0x14020e320
namespace f4m_14020e320 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t data[2];
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct HandleArray
{
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

uint32_t FUN_14021f080(HandleArray& arArray, const BSPointerHandle<TESObjectREFR>& arHandle);

extern BSReadWriteLock DAT_1458e0770;
extern HandleArray DAT_1458e0778;
extern float DAT_1458df618;
extern float DAT_1436dc158;

namespace Workshop {
void QueueResourceRecalculation(TESObjectREFR& arWorkshop);

// src: PC_PDB_2019 0x14020e320
void QueueResourceRecalculation(TESObjectREFR& arWorkshop)
{
    DAT_1458e0770.LockForWrite();
    if (DAT_1458e0778.uiSize == 0)
        DAT_1458df618 = DAT_1436dc158;
    FUN_14021f080(DAT_1458e0778, arWorkshop.GetHandle());
    DAT_1458e0770.UnlockWrite();
}
}
}   // namespace f4m_14020e320

// @f4 0x14020e4d0
namespace f4m_14020e4d0 {
// Minimal game layouts used by this function.  src: PDB 1.10.155
struct TESBoundObject {
    char pad[0x14];
    unsigned int formID; // 0x14
};

struct OBJ_REFR {
    char pad[0x20];
    TESBoundObject* pObjectReference; // 0x20
};

class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char cFormType; // 0x1a
    char pad1[0xa5];
    OBJ_REFR data; // 0xc0
};

// A hash-table entry: the key and the next entry in the bucket chain.
struct ScatterEntry {
    unsigned int key; // 0x00
    char pad[4];
    ScatterEntry* next; // 0x08
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, unsigned int value, unsigned int seed);
}

void* ResolveExtraOrBaseReferenceData(const void* reference);

extern "C" unsigned DAT_1436dbd84;
extern "C" unsigned __int64 DAT_1436dbd90;
extern "C" unsigned __int64 DAT_1436dbda0;
extern "C" unsigned DAT_1436dbdb4;
extern "C" unsigned __int64 DAT_1436dbdc0;
extern "C" unsigned __int64 DAT_1436dbdd0;

namespace Workshop {

bool ItemHasScrapComponents(const TESObjectREFR& arItem);

static __forceinline bool InScrappableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(DAT_1436dbda0);
    ScatterEntry* entry = table ? &table[hash & (DAT_1436dbd84 - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(DAT_1436dbd90);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

static __forceinline bool InBuildableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(DAT_1436dbdd0);
    ScatterEntry* entry = table ? &table[hash & (DAT_1436dbdb4 - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(DAT_1436dbdc0);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

bool ItemCanBeMoved(TESObjectREFR& arItem) // src: PC_PDB_2019 0x14020e4d0
{
    TESObjectREFR* ref = (arItem.cFormType == 0x41) ? &arItem : nullptr;

    TESBoundObject* original = ref ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(&arItem))
                                   : arItem.data.pObjectReference;

    unsigned int formID = original->formID;

    return InScrappableMap(formID) || InBuildableMap(formID) || ItemHasScrapComponents(arItem);
}

} // namespace Workshop
}   // namespace f4m_14020e4d0

// @f4 0x14020eaa0
namespace f4m_14020eaa0 {
template <uint32_t Bits, uint32_t Mask>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct StackedItemData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint32_t itemHandle;
    uint32_t field64;
    uint64_t field68;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern StackedItemData* DAT_1458e07b0;
extern uint32_t DAT_1458e07c0;

static inline bool EqualHandle(RefHandle handle, uint32_t itemHandle)
{
    return itemHandle == (&handle.handle.handle)[0];
}

static inline uint32_t FindStackedItem(const RefHandle& arHandle)
{
    uint32_t count = DAT_1458e07c0;
    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFFu; ++i) {
        if (EqualHandle(arHandle, DAT_1458e07b0[i].itemHandle)) {
            index = i;
        }
    }
    return index;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020eaa0
bool IsMovingStackedItem(TESObjectREFR& arItem)
{
    return FindStackedItem(arItem.GetHandle()) < 0xFFFFFFFFu;
}
}
}   // namespace f4m_14020eaa0

// @f4 0x14020eb00
namespace f4m_14020eb00 {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Element;

extern BSTArray<Element*> DAT_1458e07b0;

// Frees the global array's block at shutdown.
void FUN_14020eb00()
{
    if (DAT_1458e07b0.data) {
        DAT_1458e07b0.Deallocate();
        DAT_1458e07b0.size = 0;
    }
}
}   // namespace f4m_14020eb00

// @f4 0x14020ecf0
namespace f4m_14020ecf0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class NiTransform {
public:
  __declspec(align(16)) float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  char data[0x18];
};

class ExtraDataList {
public:
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList* spExtraList;
  bool HasGameFlag(unsigned bit) const {
    unsigned char flags = static_cast<unsigned char>(sInGameFormFlags >> bit);
    return (flags & 1) != 0;
  }
  void GetTransform(NiTransform&) const;
  void RegisterWithPrecomputedVisibility() const;
  void StoreRefAttachNodeInitialPosition();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T& object) : ptr(&object) { _InterlockedIncrement(&object.refCount); }
  void ReleaseHeld() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  T* begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return first;
  }
  T* end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  NiTransform childTransform;
  RefHandle hItem;
};
extern HeapArray<MovingStackedItem> DAT_1458e07b0;
extern HeapArray<RefHandle> DAT_1458e07c8;
class Actor : public TESObjectREFR {};
class DynamicNavmesh {
public:
  void UpdateNavmeshTransformsForObject(const TESObjectREFR* const, const NiTransform&, unsigned char);
};
extern DynamicNavmesh* DAT_1458e0ae8;
namespace Workshop {
struct ContextData;
class ExtraData : public BSExtraData {};
void MakeReferenceStatic(TESObjectREFR&);
void SetFurnitureUsed(TESObjectREFR&, bool);
unsigned char GetNavmeshLayer(TESObjectREFR* const);
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spItem;
  ItemMovedEvent(TESObjectREFR& workshop, TESObjectREFR& item) : spWorkshop(workshop), spItem(item) {}
};
}
template<class T> class BSTEventSource {
public:
  void Notify(const T&);
};
namespace Workshop {
template<class T> BSTEventSource<T>& QSource();
}
namespace PowerUtils { void UpdateMovingWirelessItem(TESObjectREFR&, Workshop::ExtraData&); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData*, TESObjectREFR&); }
extern void FUN_140207b10(const Workshop::ContextData&, NiPointer<TESObjectREFR>&, bool, bool, bool);
namespace Workshop {
// src: PC_PDB_2019 0x14020ecf0
void CommitMovingStackedItems(const ContextData& arContext, TESObjectREFR& arWorkshop) {
  ExtraData* extra = static_cast<ExtraData*>(arWorkshop.spExtraList->GetByType(0xbf));
  for (BSTArrayIterator<MovingStackedItem> cursor(DAT_1458e07b0.begin()), end(DAT_1458e07b0.end()); cursor != end; ++cursor) {
    MovingStackedItem& item = *cursor;
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      TESObjectREFR* ref = spitemRef.ptr;
      MakeReferenceStatic(*ref);
      SetFurnitureUsed(*ref, false);
      Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
      if (!actor) {
        NiTransform parentXF;
        ref->GetTransform(parentXF);
        DynamicNavmesh* navmesh = DAT_1458e0ae8;
        navmesh->UpdateNavmeshTransformsForObject(ref, parentXF, GetNavmeshLayer(ref));
      }
      ref->RegisterWithPrecomputedVisibility();
      if (ref->HasGameFlag(2))
        ref->StoreRefAttachNodeInitialPosition();
      {
        ItemMovedEvent event(arWorkshop, *spitemRef);
        QSource<ItemMovedEvent>().Notify(event);
        event.spItem.ReleaseHeld();
        event.spWorkshop.ReleaseHeld();
      }
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(*spitemRef, *extra);
      spitemRef.ReleaseHeld();
    }
  }
  DAT_1458e07b0.Clear();
  for (BSTArrayIterator<RefHandle> cursor(DAT_1458e07c8.begin()), end(DAT_1458e07c8.end()); cursor != end; ++cursor) {
    RefHandle& handle = *cursor;
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    TESObjectREFR* spline = spitem.ptr;
    if (spline) {
      spline->Enable(true);
      if (!SplineUtils::UpdateSpline(&arContext, *spline))
        FUN_140207b10(arContext, spitem, true, false, true);
      spline->Release();
    }
  }
  DAT_1458e07c8.Clear();
}
}
}   // namespace f4m_14020ecf0
