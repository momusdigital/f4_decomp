// src/f4staging/f4blk_140420000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140421290
namespace f4m_140421290 {
// src: PC_PDB_2019 0x140421290
class BSReadWriteLock { public: void LockForRead(); void UnlockRead(); };
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& l) : lock(&l) { l.LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class BaseExtraList { public: char listState[24]; BSExtraData* GetExtraData(unsigned char) const; };
class LinkedRefs : public BSExtraData { public: char refs; };
struct Callback;
struct Visitor { const Callback& callback; LinkedRefs* record; bool& continued; };
void FUN_14041be80(void*,const Visitor&);
class ExtraDataList {
    void* state; BaseExtraList base; mutable BSReadWriteLock lock;
public:
    void FUN_140421290(const Callback& callback) const;
};
void ExtraDataList::FUN_140421290(const Callback& callback) const {
    LinkedRefs* record;
    {
        ReadGuard guard(lock);
        record=static_cast<LinkedRefs*>(base.GetExtraData(0x50));
    }
    if (record) {
        bool continued = true;
        Visitor visitor = {callback,record,continued};
        FUN_14041be80(&record->refs,visitor);
    }
}
}   // namespace f4m_140421290

// @f4 0x140421a10
namespace f4m_140421a10 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
enum SEX { SEX_MALE, SEX_FEMALE };

class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class TESRace;
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char data[0x46];
    unsigned short usIndex;
  };
  char armoData[0x2a6 - sizeof(TESForm)];
  unsigned short usIndex;
  static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &arArmor,
                         TESRace *apRace,
                         const BSTSmartPointer<BipedAnim> &aspBiped, SEX aeSex,
                         unsigned short auiIndex);
};
class TESNPC : public TESForm {
public:
  char npcData[0x70 - sizeof(TESForm)];
  unsigned int uiActorBaseFlags;
  char npcData2[0x1b8 - 0x74];
  TESRace *pRace;
  SEX GetSex() const { return (SEX)(uiActorBaseFlags & 1); }
};
class TESObjectREFR {
public:
  char refData[0xe0];
  TESForm *pBaseObject;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    long refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };
  TESForm *pObject;
  Stack *spStackData;
  template <class F>
  BSContainer::ForEachResult ForEachStack(F &arFunctor) const;
};

class InitWornFunctor;
struct WeaponWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
struct LightWornLambda {
  BGSObjectInstance *pInstance;
  InitWornFunctor *pFunctor;
};
extern void FUN_14041f340(const unsigned int &auiSlots,
                          const WeaponWornLambda &arFunc);
extern void FUN_14041f5b0(const unsigned int &auiSlots,
                          const LightWornLambda &arFunc);

class InitWornFunctor {
public:
  TESObjectREFR *pRef;
  const BSTSmartPointer<BipedAnim> &spBiped;
  unsigned int uiUnk10;
  int eFormType;
  TESForm *pObject;
  bool bUnk20;
  bool bArmorAdded;
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack *apStack) {
    BGSObjectInstance instance(pObject, apStack->spExtra->GetInstanceData());
    switch (eFormType) {
    case 0x2b: {
      WeaponWornLambda func = {&instance, this};
      FUN_14041f340(apStack->usFlags & 7, func);
    } break;
    case 0x22: {
      LightWornLambda func = {&instance, this};
      FUN_14041f5b0(apStack->usFlags & 7, func);
    } break;
    case 0x1d:
      if (apStack->usFlags & 7) {
        TESNPC *npc = static_cast<TESNPC *>(pRef->pBaseObject);
        BGSObjectInstanceT<TESObjectARMO> armor(
            pObject, apStack->spExtra->GetInstanceData());
        unsigned short index =
            armor.pInstanceData
                ? static_cast<TESObjectARMO::InstanceData *>(
                      armor.pInstanceData)->usIndex
                : static_cast<TESObjectARMO *>(armor.pObject)->usIndex;
        TESObjectARMO::AddToBiped(armor, npc->pRace, spBiped, npc->GetSex(),
                                  index);
        bArmorAdded = true;
      }
      break;
    }
    return BSContainer::Continue;
  }
};

template <>
// src: PC_PDB_2019 0x140421a10
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack<InitWornFunctor>(InitWornFunctor &arFunctor) const {
  BSContainer::ForEachResult result = BSContainer::Continue;
  const Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = arFunctor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}
}   // namespace f4m_140421a10

// @f4 0x140421d80
namespace f4m_140421d80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSReadWriteLock_140421d80
{
    void FUN_141b109b0() throw();   // LockForWrite
    void FUN_141b10c00() throw();   // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140421d80
{
    explicit BSAutoWriteLock_140421d80(BSReadWriteLock_140421d80* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140421d80() throw()
    {
        if (lock)
            lock->FUN_141b10c00();
    }

    BSReadWriteLock_140421d80* lock;
};

struct BSFixedString;
struct NiExtraData;

struct NiExtraDataContainer
{
    NiExtraData** data;                 // 0x00
    char pad08[0x10];
    BSReadWriteLock_140421d80 Lock;     // 0x18

    NiExtraData* FUN_140421d80(const BSFixedString& arKey);
};

int FUN_141b969f0(NiExtraDataContainer* self, const BSFixedString& key);       // FindIndex
void FUN_141b96e80(NiExtraDataContainer* self);                                // CheckLargeSize
void FUN_1401cd450(NiExtraDataContainer* self, NiExtraData* item);             // BSTArray::Add
NiExtraData* FUN_141cade80(void* memory, int flags);                           // BSXFlags::BSXFlags

NiExtraData* NiExtraDataContainer::FUN_140421d80(const BSFixedString& arKey)
{
    BSAutoWriteLock_140421d80 guard(&Lock);
    NiExtraData* result;
    int index = FUN_141b969f0(this, arKey);
    if (index >= 0)
    {
        result = data[(uint32_t)index];
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        result = memory ? FUN_141cade80(memory, 2) : 0;
        if (result)
        {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_140421d80

// @f4 0x140421e40
namespace f4m_140421e40 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock_140421e40
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_140421e40(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_140421e40()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* FUN_141cade40(void* memory);

struct Map_1401cd540_140421e40
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* FUN_140421e40(const void* key);
};

int FUN_141b969f0(Map_1401cd540_140421e40* map, const void* key);
void FUN_1401cd450(Map_1401cd540_140421e40* map, Entry_1401cd540* entry);
void FUN_141b96e80(Map_1401cd540_140421e40* map);

Entry_1401cd540* Map_1401cd540_140421e40::FUN_140421e40(const void* key)
{
    BSAutoWriteLock_140421e40 locker(&lock);
    Entry_1401cd540* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)FUN_141cade40(memory) : 0;
        if (result) {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_140421e40
