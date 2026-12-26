// src/f4staging/f4blk_140f50000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"

// @f4 0x140f57660
namespace f4m_140f57660 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor;
class ExtraDataList;
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->iRefCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->iRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template<class T>
NiPointer<T> Resolve(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle) {
    NiPointer<T> ref;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, ref);
    return ref;
}
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};
class PatrolActorPackageData {
public:
    virtual ~PatrolActorPackageData();
    int eState;
    float fCurrentTimeAtReference;
    ActorHandle hActor;
    BSTArray<RefHandle> References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
    bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
};
extern bool FUN_140f58190(PatrolActorPackageData *self, unsigned int aiRefIndex, bool abWaitForOccupiedPoints);
extern bool FUN_140094320(ExtraDataList *self, const TESObjectREFR *apUser);

// src: PC_PDB_2019 0x140f57660
bool PatrolActorPackageData::SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints)
{
    unsigned inextReference = iCurrentReference;
    bool bkeepPatrolling = true;
    if (bPatrolDirection) {
        if (++inextReference == References.size) {
            if (abRepeatable) {
                if (bCircularArray)
                    inextReference = iLoopAroundIndex;
                else {
                    inextReference = References.size == 1 ? 0 : inextReference - 2;
                    bPatrolDirection = false;
                }
            } else {
                inextReference = iCurrentReference;
                bkeepPatrolling = false;
            }
        }
    } else if (--inextReference == static_cast<unsigned>(-1)) {
        if (abRepeatable) {
            if (bCircularArray)
                bkeepPatrolling = false;
            else {
                inextReference = References.size == 1 ? 0 : 1;
                bPatrolDirection = true;
            }
        } else {
            inextReference = 0;
            bkeepPatrolling = false;
        }
    }
    if (abWaitForOccupiedPoints) {
        if (inextReference != iCurrentReference && !FUN_140f58190(this, inextReference, abWaitForOccupiedPoints)) {
            unsigned isize = References.size;
            unsigned iavailable = isize - 1;
            for (unsigned i = 0; i < isize; ++i) {
                NiPointer<TESObjectREFR> spref = Resolve(References[i]);
                if (spref.ptr) {
                    if (i == iCurrentReference)
                        continue;
                    if (!spref.ptr || !FUN_140094320(spref.ptr->extraList, Resolve(hActor).ptr))
                        --iavailable;
                }
            }
            if (!iavailable)
                return SetNextReferenceForPatrol(abRepeatable, false);
        }
    } else
        iCurrentReference = inextReference;
    return bkeepPatrolling;
}
}   // namespace f4m_140f57660

// @f4 0x140f57e80
namespace f4m_140f57e80 {
struct BGSInventoryList;
struct BGSKeyword;
struct BSStringPool__Entry;
struct BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_;
struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_;
struct ExtraDataList;
struct LOADED_REF_DATA;
struct NiPoint3A;
struct OBJ_REFR;
struct PackageLocation;
struct TESBoundObject;
struct TESFileArray;
struct TESFileContainer;
struct TESForm;
struct TESObjectCELL;
struct TESObjectREFR;
struct TESFileContainer {
    TESFileArray *pArray;
};
static_assert(sizeof(TESFileContainer) == 8, "size of TESFileContainer");
static_assert(offsetof(TESFileContainer, pArray) == 0, "pArray offset");
static_assert(sizeof(BSFixedString) == 8, "size of BSFixedString");
static_assert(offsetof(BSFixedString, pData) == 0, "pData offset");
struct BGSKeyword {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    BSFixedString cFormEditorID;
};
static_assert(sizeof(BGSKeyword) == 40, "size of BGSKeyword");
static_assert(offsetof(BGSKeyword, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(BGSKeyword, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(BGSKeyword, iFormID) == 20, "iFormID offset");
static_assert(offsetof(BGSKeyword, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(BGSKeyword, cFormType) == 26, "cFormType offset");
static_assert(offsetof(BGSKeyword, cFormEditorID) == 32, "cFormEditorID offset");
struct BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
static_assert(sizeof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_) == 24, "size of BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_");
static_assert(offsetof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_, base_BSTArrayHeapAllocator) == 0, "base_BSTArrayHeapAllocator offset");
static_assert(offsetof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_, base_BSTArrayBase) == 16, "base_BSTArrayBase offset");
struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_ {
    ExtraDataList *pPtr;
};
static_assert(sizeof(BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_) == 8, "size of BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_");
static_assert(offsetof(BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_, pPtr) == 0, "pPtr offset");
struct NiPoint3A {
    float x;
    float y;
    float z;
    uint8_t pad_c[4];
};
static_assert(sizeof(NiPoint3A) == 16, "size of NiPoint3A");
static_assert(offsetof(NiPoint3A, x) == 0, "x offset");
static_assert(offsetof(NiPoint3A, y) == 4, "y offset");
static_assert(offsetof(NiPoint3A, z) == 8, "z offset");
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
    uint8_t pad_28[8];
};
static_assert(sizeof(OBJ_REFR) == 48, "size of OBJ_REFR");
static_assert(offsetof(OBJ_REFR, Angle) == 0, "Angle offset");
static_assert(offsetof(OBJ_REFR, Location) == 16, "Location offset");
static_assert(offsetof(OBJ_REFR, pObjectReference) == 32, "pObjectReference offset");
struct PackageLocation {
    uint8_t pad_0[8];
    char eLocType;
    uint8_t pad_9[3];
    uint32_t iRad;
    uint32_t uiRefCollectionIndex;
    uint8_t pad_14[4];
    TESForm *pObject;
};
static_assert(sizeof(PackageLocation) == 32, "size of PackageLocation");
static_assert(offsetof(PackageLocation, eLocType) == 8, "eLocType offset");
static_assert(offsetof(PackageLocation, iRad) == 12, "iRad offset");
static_assert(offsetof(PackageLocation, uiRefCollectionIndex) == 16, "uiRefCollectionIndex offset");
static_assert(offsetof(PackageLocation, pObject) == 24, "pObject offset");
struct TESObjectREFR {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[13];
    uint32_t m_uiRefCount;
    uint8_t pad_2c[52];
    BSSpinLock mLock;
    BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_ pSinksA;
    BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_ pPendingRegistersA;
    BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_ pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad_b1[7];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA *pLoadedData;
    BGSInventoryList *pInventoryList;
    BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_ spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
    uint8_t pad_10c[4];
};
static_assert(sizeof(TESObjectREFR) == 272, "size of TESObjectREFR");
static_assert(offsetof(TESObjectREFR, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESObjectREFR, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESObjectREFR, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESObjectREFR, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESObjectREFR, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESObjectREFR, m_uiRefCount) == 40, "m_uiRefCount offset");
static_assert(offsetof(TESObjectREFR, mLock) == 96, "mLock offset");
static_assert(offsetof(TESObjectREFR, pSinksA) == 104, "pSinksA offset");
static_assert(offsetof(TESObjectREFR, pPendingRegistersA) == 128, "pPendingRegistersA offset");
static_assert(offsetof(TESObjectREFR, pPendingUnregistersA) == 152, "pPendingUnregistersA offset");
static_assert(offsetof(TESObjectREFR, cNotifying) == 176, "cNotifying offset");
static_assert(offsetof(TESObjectREFR, pParentCell) == 184, "pParentCell offset");
static_assert(offsetof(TESObjectREFR, data) == 192, "data offset");
static_assert(offsetof(TESObjectREFR, pLoadedData) == 240, "pLoadedData offset");
static_assert(offsetof(TESObjectREFR, pInventoryList) == 248, "pInventoryList offset");
static_assert(offsetof(TESObjectREFR, spExtraList) == 256, "spExtraList offset");
static_assert(offsetof(TESObjectREFR, usRefScale) == 264, "usRefScale offset");
static_assert(offsetof(TESObjectREFR, eModelState) == 266, "eModelState offset");
static_assert(offsetof(TESObjectREFR, bPredestroyed) == 267, "bPredestroyed offset");

struct ScopedRefPtr {
    TESObjectREFR *p;
    ScopedRefPtr() : p(0) {}
    ~ScopedRefPtr() {
        if (p) {
            ((BSHandleRefObject *)((char *)p + 0x20))->DecRefCount();
        }
    }
    ScopedRefPtr &operator=(TESObjectREFR *rhs) {
        if (p != rhs) {
            if (rhs) {
                ((BSHandleRefObject *)((char *)rhs + 0x20))->IncRefCount();
            }
            if (p) {
                ((BSHandleRefObject *)((char *)p + 0x20))->DecRefCount();
            }
            p = rhs;
        }
        return *this;
    }
};

extern uint64_t FUN_140411410(uint64_t, uint64_t);
extern TESObjectREFR* FUN_140481000(TESObjectREFR*, BGSKeyword*);
extern TESObjectREFR* FUN_140726700(PackageLocation*);

uint32_t * FUN_140f57e80(uint32_t *argument1,TESObjectREFR *argument2,int64_t argument3)
{
  ScopedRefPtr ref;
  uint32_t *value4;
  uint8_t buffer8 [8];

  *argument1 = 0;
  if (*(PackageLocation **)(argument3 + 0x38) != (PackageLocation *)0x0) {
    ref = FUN_140726700(*(PackageLocation **)(argument3 + 0x38));
  }
  if (ref.p == (TESObjectREFR *)0x0) {
    ref = FUN_140481000(argument2, (BGSKeyword *)0x0);
  }
  if (ref.p != (TESObjectREFR *)0x0) {
    value4 = (uint32_t *)FUN_140411410((uint64_t)(ref.p), (uint64_t)(buffer8));
    *argument1 = *value4;
  }
  return argument1;
}
}   // namespace f4m_140f57e80
