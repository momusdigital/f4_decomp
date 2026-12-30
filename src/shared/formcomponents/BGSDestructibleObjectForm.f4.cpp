// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "CHUNK_ID.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/DFALL.h"
#include "shared/IOTask.h"
#include "shared/HandleManager.h"
#include "shared/TESModel.h"
#include "shared/NiTMapItem.h"
#include "types/TaskQueueInterface.h"
#include "types/TESObject.h"
#include "types/DestructibleObjectData.h"

// @f4 0x140139650  shared/formcomponents/BGSDestructibleObjectForm.cpp:1956
namespace ns_BGSDestructibleObjectForm_LoadChunk {
class TESFile {
public:
    char fileState[0x2b8];
    unsigned m_actualChunkSize;
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool GetChunkData(char*);
    bool NextChunk();
};
class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;
    virtual void SetModel(const char*);
    static void LoadModelChildDataChunk(TESModel*, TESFile*);
};
class BGSModelMaterialSwap : public TESModel {
public:
    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap*, TESFile*);
    static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap*, TESFile*);
};
class BGSExplosion;
class BGSDebris;
class DestructibleObjectStage {
public:
    unsigned char cModelDamageStage, cHealthPercentage, cFlags;
    int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequence;
    void CreateReplacementModel();
};
class DamageTypeArray;
class DestructibleObjectData {
public:
    unsigned iHealth;
    unsigned char cNumStages, cFlags;
    DestructibleObjectStage** pStagesArray;
    DamageTypeArray* pDamageTypesA;
};
extern void BGSTypedFormValuePair_Clear(DamageTypeArray*&);
extern void BGSTypedFormValuePair_Load(DamageTypeArray*&, TESFile*);
extern BSFixedString& BSFixedString_operator_shl(BSFixedString*, const char*);
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;
protected:
    void CreateData();
    void RemoveData();
public:
    DestructibleObjectStage** AllocateStages(unsigned char);
    static void LoadChunk(BGSDestructibleObjectForm*, TESFile*);
};

struct DestructibleSaveData {
    unsigned health;
    unsigned char stages, flags;
    DestructibleSaveData() : health(0), stages(0), flags(0) {}
};
struct StageSaveData {
    unsigned char healthPercent, index, modelStage, flags;
    int selfDamage;
    unsigned explosionID, debrisID;
    int debrisCount;
};

enum DestructionChunk {
    DAMC = 'CMAD', DSTD = 'DTSD', DEST = 'TSED', DMDL = 'LDMD',
    DSTA = 'ATSD', DMDC = 'CDMD', DSTF = 'FTSD', DMDS = 'SDMD', DMDT = 'TDMD'
};

// src: PC_PDB_2019 0x140139650
void BGSDestructibleObjectForm::LoadChunk(BGSDestructibleObjectForm* apDestruct, TESFile* apFile) {
    if (!apFile || !apDestruct) return;
    int chunk = apFile->GetTESChunk();
    apDestruct->CreateData();
    DestructibleObjectData* data = apDestruct->pData;
    switch (chunk) {
    case DEST: {
        DestructibleSaveData saveData;
        if (apFile->m_actualChunkSize != sizeof(saveData)) {
            apDestruct->RemoveData();
            break;
        }
        apFile->GetChunkData(&saveData, sizeof(saveData));
        data->iHealth = saveData.health;
        data->cNumStages = saveData.stages;
        data->cFlags = saveData.flags;
        if (data->cNumStages)
            data->pStagesArray = apDestruct->AllocateStages(data->cNumStages);
        BGSTypedFormValuePair_Clear(data->pDamageTypesA);
        break;
    }
    case DAMC:
        BGSTypedFormValuePair_Load(data->pDamageTypesA, apFile);
        break;
    case DSTD: {
        StageSaveData stageSaveData = {};
        apFile->GetChunkData(&stageSaveData, sizeof(stageSaveData));
        unsigned char index = stageSaveData.index;
        if (index >= data->cNumStages) break;
        data->pStagesArray[index]->cModelDamageStage = stageSaveData.modelStage;
        data->pStagesArray[index]->cHealthPercentage = stageSaveData.healthPercent;
        data->pStagesArray[index]->cFlags = stageSaveData.flags;
        data->pStagesArray[index]->iSelfDamagePerSecond = stageSaveData.selfDamage;
        data->pStagesArray[index]->pExplosion = reinterpret_cast<BGSExplosion*>(static_cast<uintptr_t>(stageSaveData.explosionID));
        data->pStagesArray[index]->pDebris = reinterpret_cast<BGSDebris*>(static_cast<uintptr_t>(stageSaveData.debrisID));
        data->pStagesArray[index]->iDebrisCount = stageSaveData.debrisCount;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case DMDL: {
                data->pStagesArray[index]->CreateReplacementModel();
                MemoryManager::AutoScrapBuffer messageBuffer(apFile->m_actualChunkSize, 8);
                char* model = static_cast<char*>(messageBuffer.pPtr);
                apFile->GetChunkData(model);
                data->pStagesArray[index]->pReplacementModel->SetModel(model);
                break;
            }
            case DMDT:
                data->pStagesArray[index]->CreateReplacementModel();
                TESModel::LoadModelChildDataChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DMDS:
                data->pStagesArray[index]->CreateReplacementModel();
                BGSModelMaterialSwap::LoadModelMaterialSwapChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DMDC:
                data->pStagesArray[index]->CreateReplacementModel();
                BGSModelMaterialSwap::LoadColorRemappingIndexChunk(data->pStagesArray[index]->pReplacementModel, apFile);
                break;
            case DSTA: {
                char csequence[260];
                apFile->GetChunkData(csequence, sizeof(csequence));
                BSFixedString_operator_shl(&data->pStagesArray[index]->cSequence, csequence);
                break;
            }
            case DSTF:
                return;
            }
            if (!apFile->NextChunk()) break;
        }
        break;
    }
    }
}
}   // namespace ns_BGSDestructibleObjectForm_LoadChunk

// @f4 0x14013c3d0  shared/formcomponents/BGSDestructibleObjectForm.cpp:1153
namespace ns_BGSDestructibleObjectForm_UpdateDestructibleObjects {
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
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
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
struct MapItem {
  MapItem *next;
  RefHandle key;
  unsigned value;
};
class DestructibleMap {
public:
  virtual ~DestructibleMap();
  virtual unsigned KeyToHashIndex(RefHandle key) const;
  unsigned size;
  MapItem **buckets;
  MapItem *GetFirstPos() const {
    for (unsigned i = 0; i < size; ++i)
      if (buckets[i])
        return buckets[i];
    return 0;
  }
  void GetNext(MapItem *&pos, RefHandle &key, unsigned &value) const {
    MapItem *entry = pos;
    key = entry->key;
    value = entry->value;
    if (entry->next) {
      pos = entry->next;
      return;
    }
    unsigned i = KeyToHashIndex(entry->key);
    for (++i; i < size; ++i) {
      entry = buckets[i];
      if (entry) {
        pos = entry;
        return;
      }
    }
    pos = 0;
  }
};
class ActorValueInfo;
extern void *Destructible_QDestructibleObjects();
extern void TaskQueueInterface_QueueUpdateDestructibleObject(TaskQueueInterface *, TESObjectREFR *, float,
                          const ActorValueInfo *, bool);
extern bool NiTMapBase_RemoveAt_DFALL(DestructibleMap *, RefHandle);
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float appTimer_fDelta;

class BGSDestructibleObjectForm {
public:
  static void UpdateDestructibleObjects();
};

// src: PC_PDB_2019 0x14013c3d0
void BGSDestructibleObjectForm::UpdateDestructibleObjects() {
  float seconds = appTimer_fDelta;
  MapItem *it = static_cast<DestructibleMap *>(Destructible_QDestructibleObjects())->GetFirstPos();
  while (it) {
    RefHandle href;
    unsigned rate;
    static_cast<DestructibleMap *>(Destructible_QDestructibleObjects())->GetNext(it, href, rate);
    NiPointer<TESObjectREFR> spref;
    RefManager::GetSmartPointer(href, spref);
    TESObjectREFR *ref = spref.ptr;
    if (ref && !ref->HasFlag(11) && !ref->HasFlag(5)) {
      TaskQueueInterface_QueueUpdateDestructibleObject(TaskQueueInterface_pInstance, ref, rate * seconds, 0, true);
    } else {
      NiTMapBase_RemoveAt_DFALL(static_cast<DestructibleMap *>(Destructible_QDestructibleObjects()), href);
    }
  }
}
}   // namespace ns_BGSDestructibleObjectForm_UpdateDestructibleObjects

// @f4 0x14013c700  shared/formcomponents/BGSDestructibleObjectForm.cpp:1244
namespace ns_BGSDestructibleObjectForm_QueueFiles {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class QueuedFile : public IOTask {
public:
    void DeleteThis() { delete this; }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    void QueueMe();
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject) {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pObject) {
            T* pOld = pObject;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pObject = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

enum ENUM_LOD_MULT {
    LOD_MULT_NONE
};


class TESBoundObject : public TESObject {
};

class TES {
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};


namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType(ENUM_LOD_MULT aeLODMult, uint32_t auiFlags) : eLODMult(aeLODMult), uiFlags(auiFlags) {
                bUnk0 = true;
                bUnk1 = false;
                bUnk2 = true;
                bUnk3 = true;
                bUnk4 = false;
                bUnk5 = true;
            }

            ENUM_LOD_MULT eLODMult;
            uint32_t uiFlags;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
        };
    };
}

namespace TESModelDB {
    class TESQueuedHandles : public QueuedFile {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils {
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {
    public:
        TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

        uint8_t pad40[0xa0];
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spQueue) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spQueue = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spQueue;
}

typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelAndAnimCollection;

class BGSPreloadable {
public:
    virtual ~BGSPreloadable();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void QueueFiles(ModelAndAnimCollection& arCollection, IO_TASK_PRIORITY aePriority, QueuedFile* apParent, void* apExtra);
};

class BGSExplosionBase {
public:
    virtual ~BGSExplosionBase();
    uint8_t pad08[0xb8];
};

class BGSExplosion : public BGSExplosionBase, public BGSPreloadable {
};

class BGSDebrisBase {
public:
    virtual ~BGSDebrisBase();
    uint8_t pad08[0x18];
};

class BGSDebris : public BGSDebrisBase, public BGSPreloadable {
};

struct DestructibleObjectStage {
    uint8_t pad00[8];
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    uint8_t pad18[8];
    TESModel* pReplacementModel;
};

struct DestructibleObjectData {
    uint32_t uiHealth;
    uint8_t ucNumStages;
    uint8_t pad05[3];
    DestructibleObjectStage** ppStages;
};


class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    void QueueFiles(TESBoundObject* apObject, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x14013c700
void BGSDestructibleObjectForm::QueueFiles(TESBoundObject* apObject, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (pData) {
        ModelAndAnimCollection queuedWithAnim(aePriority, apParent);
        for (uint32_t i = 0; i < pData->ucNumStages; ++i) {
            if (pData->ppStages[i]->pReplacementModel)
                queuedWithAnim->AddRequest(pData->ppStages[i]->pReplacementModel, BSModelDB::DBTraits::ArgsType(TES::GetLODMult(apObject), ModelLoader_uiTextureLoadLevel));
            if (pData->ppStages[i]->pExplosion)
                pData->ppStages[i]->pExplosion->QueueFiles(queuedWithAnim, aePriority, apParent, 0);
            if (pData->ppStages[i]->pDebris)
                pData->ppStages[i]->pDebris->QueueFiles(queuedWithAnim, aePriority, apParent, 0);
        }
    }
}
}   // namespace ns_BGSDestructibleObjectForm_QueueFiles

// @f4 0x14013d180  shared/formcomponents/BGSDestructibleObjectForm.cpp:1803
namespace ns_BGSDestructibleObjectForm_SetSelfDamage {
class BSHandleRefObject : public NiRefObject {
public:
    enum { kRefCountMask = 0x3FF };

    virtual ~BSHandleRefObject();

    uint32_t QRefCount() const { return m_uiRefCount & kRefCountMask; }
};

template <uint32_t T_BITS, uint32_t T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

class TESObjectREFR;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) {
        m_kHandle.m_uiHandle = arOther.m_kHandle.m_uiHandle;
    }
    explicit BSPointerHandle(uint32_t auiHandle) {
        m_kHandle.m_uiHandle = auiHandle;
    }

    Handle m_kHandle;
};


template <class ObjectType, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> > CreateHandle(ObjectType* apObject);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    __forceinline BSPointerHandle<TESObjectREFR> GetHandle() {
        if (this && QRefCount() == 0) {
            return BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        }
        BSPointerHandle<TESObjectREFR> tmp = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
        return BSPointerHandle<TESObjectREFR>(tmp.m_kHandle.m_uiHandle);
    }

    void* refrState[28];
};


template <class Allocator, class Key, class Value>
class NiTMapBase {
public:
    virtual ~NiTMapBase();
    bool RemoveAt(Key aKey);
    void SetAt(Key aKey, Value aVal);
};

template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value> {};

namespace Destructible {
    NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>& QDestructibleObjects();
}

enum MEM_CONTEXT : int32_t {
    kMemContextDestructible = 0x56
};

class AutoMemContext {
public:
    __forceinline explicit AutoMemContext(uint32_t aeContext)
        : m_uiPrevContext(etMemContextS) {
        etMemContextS = aeContext;
    }
    __forceinline ~AutoMemContext() {
        etMemContextS = m_uiPrevContext;
    }

    uint32_t m_uiPrevContext;
};


class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;

    static void SetSelfDamage(TESObjectREFR* apRef, unsigned int aiSelfDamage);
};

// src: PC_PDB_2019 0x14013d180
void BGSDestructibleObjectForm::SetSelfDamage(TESObjectREFR* apRef, unsigned int aiSelfDamage) {
    AutoMemContext context(kMemContextDestructible);
    BSPointerHandle<TESObjectREFR> href = apRef->GetHandle();
    if (aiSelfDamage == 0) {
        Destructible::QDestructibleObjects().RemoveAt(href);
    } else {
        Destructible::QDestructibleObjects().SetAt(href, aiSelfDamage);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_SetSelfDamage
