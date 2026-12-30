// src/f4staging/f4blk_140db0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140db6830
namespace f4m_140db6830 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old) {
        unsigned remaining = _InterlockedDecrement(&old->refCount);
        if (!remaining)
          delete old;
      }
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority,
                                 QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  T *operator->() {
    if (!spCollection.ptr) {
      T *handles = new T(ePriority, pParent);
      if (handles) {
        _InterlockedIncrement(&handles->refCount);
        spCollection.ptr = handles;
      }
    }
    return spCollection.ptr;
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
          performProcess : 1, createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true,
               bool aFaceGen = false, bool aErrorMarker = true,
               bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare),
            faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
            performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
  BSFixedString cModel;
  char resourceState[0x20];
};
namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  char collectionData[0xd0 - sizeof(QueuedFile)];
  TESQueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  void AddRequest(TESModel *, const BSModelDB::DBTraits::ArgsType &);
};
} // namespace TESModelDB
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {};
} // namespace BShkbHkxDB
enum SEX { MALE, FEMALE };
class TESObjectARMA {
public:
  TESModel *GetBipedTESModel(SEX);
};
class TESObjectARMO {
public:
  struct ArmorAddon {
    unsigned short index;
    TESObjectARMA *armorAddon;
  };
  struct Addons : BSTArrayHeapAllocator, BSTArrayBase {
    ArmorAddon &operator[](unsigned i) {
      return static_cast<ArmorAddon *>(data)[i];
    }
  };
  char armorState[0x2a8];
  Addons ModelArray;
};
class TESRace {
public:
  char raceForm[0x60];
  TESObjectARMO *pFormSkin;
  char raceData[0x2e8 - 0x68];
  TESModel pBehaviorGraph[2];
};
class ExtraRaceData : public BSExtraData {
public:
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spParent;
  ExtraRaceData();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) {
    lock->LockForWrite();
  }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  void *entries[3];
  bool RemoveExtra(unsigned char acType) throw();
  BSExtraData *AddExtra(BSExtraData *);
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;

  void AddExtra(BSExtraData *extra) {
    BSAutoWriteLock write(ExtraRWLock);
    ExtraData.AddExtra(extra);
  }
  void RemoveExtra(unsigned char acType) throw() {
    BSAutoWriteLock write(ExtraRWLock);
    ExtraData.RemoveExtra(acType);
  }
};

class TESNPC {
public:
  SEX GetSex();
};
class Actor {
public:
  char referenceData[0xe0];
  TESNPC *pObjectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  void PreloadRaceData(TESRace *apRace);
};
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
class LocalFixedString : public BSFixedString {
public:
  LocalFixedString() { FUN_141b41ca0(this); }
  ~LocalFixedString() { FUN_141b41e60(this); }
};
namespace AnimationSystemUtils {
bool QueueAnimationsForProject(
    const char *, BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &,
    BSFixedString &);
}

// src: PC_PDB_2019 0x140db6830
void Actor::PreloadRaceData(TESRace *apRace) {
  spExtraList->RemoveExtra(0xb1);
  SEX sex = pObjectReference->GetSex();
  ExtraRaceData *extra = new ExtraRaceData();
  extra->spParent = new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true);
  BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> queuedAnim(
      IO_TASK_PRIORITY_DEFAULT, extra->spParent.ptr);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModel(
      IO_TASK_PRIORITY_DEFAULT, extra->spParent.ptr);
  TESObjectARMO::Addons *addons =
      apRace->pFormSkin ? &apRace->pFormSkin->ModelArray : 0;
  if (addons) {
    for (unsigned i = 0; i < addons->size; ++i) {
      TESObjectARMA *addon = (*addons)[i].armorAddon;
      if (addon) {
        TESModel *model = addon->GetBipedTESModel(sex);
        if (model)
          queuedModel->AddRequest(model, BSModelDB::DBTraits::ArgsType());
      }
    }
  }
  LocalFixedString fixedStringProjectName;
  AnimationSystemUtils::QueueAnimationsForProject(
      apRace->pBehaviorGraph[sex].GetModel(), queuedAnim,
      fixedStringProjectName);
  spExtraList->AddExtra(extra);
}
}   // namespace f4m_140db6830

// @f4 0x140db6b50
namespace f4m_140db6b50 {
// src: Bethesda's BSReadWriteLock (UnlockWrite is a named function)
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint8_t unk00[8];
};

void FUN_141b109b0(BSReadWriteLock* lock); // LockForWrite
void FUN_1400804c0(void* list, uint8_t flags);

// Holds a write lock for its lifetime.
struct WriteLocker_140db6b50
{
    WriteLocker_140db6b50(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~WriteLocker_140db6b50()
    {
        if (lock)
        {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Data_140db6b50
{
    void*           unk00;
    uint8_t         list[0x18]; // 0x08
    BSReadWriteLock lock;       // 0x20
};

struct Object_140db6b50
{
    void FUN_140db6b50();

    uint8_t    unk000[0x100];
    Data_140db6b50*   data; // 0x100
};

void Object_140db6b50::FUN_140db6b50()
{
    Data_140db6b50* d = data;
    WriteLocker_140db6b50 locker(&d->lock);
    FUN_1400804c0(d->list, 0xb1);
}
}   // namespace f4m_140db6b50
