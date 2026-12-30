// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"
#include <string.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/FormFactoryBase.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "BSHandleRefObject.h"
#include "TESFileContainer.h"
#include "types/ExtraDataList.h"
#include "types/BGSMusicType.h"
#include "types/TESFaction.h"
#include "types/TESFullName.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSEncounterZone.h"
#include "types/SpecialRefData.h"
#include "types/UniqueNPCData.h"
#include "types/BGSLocationRefType.h"
#include "types/SpecialRefMetaData.h"
#include "types/BGSKeyword.h"
#include "Actor.h"
#include "types/Calendar.h"
#include "types/BGSListForm.h"
#include "types/OverrideData.h"

// @f4 0x14037eb30  shared/tesforms/world/BGSLocation.cpp:730
namespace ns_BGSLocation_InitItemImpl {
class TESFile;
class TESObjectREFR;
class BGSLocationRefType;
class BGSLocation;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
  static TESForm *GetFormByNumericID(unsigned);
  bool HasFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
  TESObjectREFR *AsReference() {
    struct FormTable {
      void *slots[51];
      TESObjectREFR *(*AsReference)(TESForm *);
    };
    return (*reinterpret_cast<FormTable **>(this))->AsReference(this);
  }
};
class BGSLocationRefType : public TESForm {};
class TESNPC : public TESForm {};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned n = _InterlockedDecrement(&refCount);
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
  ExtraDataList *extraList;
  bool HasLocationRefType(BGSLocationRefType *) const;
};
struct RefPointer {
  TESObjectREFR *ptr;
  explicit RefPointer(TESObjectREFR *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~RefPointer() {
    if (ptr)
      ptr->Release();
  }
};
extern unsigned *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned *, TESObjectREFR *);
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern void TESForm_SetInitialized(TESForm *, bool);
struct LocRefFunctor {
  TESObjectREFR *&pref;
  bool &bremove;
  unsigned &lrtid;
};
extern void TESObjectREFR_ForEachLocRefType_lambda_05377137(TESObjectREFR *, LocRefFunctor *);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x68; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) {
    T *elements = static_cast<T *>(data);
    return elements[index];
  }
  void Remove(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
};
struct SpecialRefData {
  BGSLocationRefType *type;
  unsigned refID, parentSpaceID, cellKey;
};
struct UniqueNPCData {
  TESNPC *npc;
  unsigned refID;
  BGSLocation *editorLoc;
};
class BGSLocation : public TESForm {
public:
  char components[0x30];
  BGSLocation *pParentLoc;
  TESFaction *pUnreportedCrimeFaction;
  BGSMusicType *pMusicType;
  class BGSEncounterZone *pZone;
  unsigned hWorldLocMarker;
  float fWorldLocRadius, fActorFadeMult;
  unsigned hHorseLocMarker;
  LocationArray<SpecialRefData> SpecialRefsA;
  LocationArray<UniqueNPCData> UniqueNPCsA;
  virtual void InitItemImpl();
};
// src: PC_PDB_2019 0x14037eb30
void BGSLocation::InitItemImpl() {
  MemoryContext context;
  if (HasFlag(3))
    return;
  TESFile *file = GetFile(-1);
  unsigned uitempID;
  uitempID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pParentLoc));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pParentLoc = dynamic_cast<BGSLocation *>(GetFormByNumericID(uitempID));
  }
  uitempID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pMusicType));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pMusicType = dynamic_cast<BGSMusicType *>(GetFormByNumericID(uitempID));
  }
  uitempID = static_cast<unsigned>(
      reinterpret_cast<uintptr_t>(pUnreportedCrimeFaction));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pUnreportedCrimeFaction =
        dynamic_cast<TESFaction *>(GetFormByNumericID(uitempID));
  }
  if (hWorldLocMarker != BSUntypedPointerHandle_21_5_hNull) {
    unsigned itempint = hWorldLocMarker;
    AddCompileIndex(itempint, file);
    TESForm *form = GetFormByNumericID(itempint);
    TESObjectREFR *ref = form ? form->AsReference() : 0;
    if (ref) {
      RefPointer hold(ref);
      unsigned handle;
      hWorldLocMarker = *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    } else
      hWorldLocMarker = BSUntypedPointerHandle_21_5_hNull;
  }
  if (hHorseLocMarker != BSUntypedPointerHandle_21_5_hNull) {
    unsigned itempint = hHorseLocMarker;
    AddCompileIndex(itempint, file);
    TESForm *form = GetFormByNumericID(itempint);
    TESObjectREFR *ref = form ? form->AsReference() : 0;
    if (ref) {
      RefPointer hold(ref);
      unsigned handle;
      hHorseLocMarker = *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    } else
      hWorldLocMarker = BSUntypedPointerHandle_21_5_hNull;
  }
  for (unsigned i = 0, count = UniqueNPCsA.size; i < count; ++i) {
    if (!UniqueNPCsA[i].npc || UniqueNPCsA[i].npc->HasFlag(5)) {
      UniqueNPCsA.Remove(i);
      --i;
      --count;
    } else if (UniqueNPCsA[i].editorLoc) {
      unsigned uitempint = static_cast<unsigned>(
          reinterpret_cast<uintptr_t>(UniqueNPCsA[i].editorLoc));
      AddCompileIndex(uitempint, file);
      TESForm *form = GetFormByNumericID(uitempint);
      auto &npcs = UniqueNPCsA;
      if (form && form->formType == 0x6b)
        npcs[i].editorLoc = static_cast<BGSLocation *>(form);
      else
        npcs[i].editorLoc = 0;
    }
  }
  for (unsigned i = 0, count = SpecialRefsA.size; i < count; ++i) {
    bool bremove = false;
    if (!SpecialRefsA[i].type || SpecialRefsA[i].type->HasFlag(5))
      bremove = true;
    else {
      TESForm *form = GetFormByNumericID(SpecialRefsA[i].refID);
      if (form) {
        TESObjectREFR *pref = form->AsReference();
        if (!pref || pref->HasFlag(5))
          bremove = true;
        else if (!pref->HasFlag(3) && pref->extraList->HasLocationRefType(0)) {
          unsigned lrtid = SpecialRefsA[i].type->formID;
          bremove = true;
          LocRefFunctor checker = {pref, bremove, lrtid};
          TESObjectREFR_ForEachLocRefType_lambda_05377137(pref, &checker);
        } else
          bremove = !pref->HasLocationRefType(SpecialRefsA[i].type);
      }
    }
    if (bremove) {
      SpecialRefsA.Remove(i);
      --i;
      --count;
    }
  }
  TESForm_SetInitialized(this, true);
}
}   // namespace ns_BGSLocation_InitItemImpl

// @f4 0x14037f3d0  shared/tesforms/world/BGSLocation.cpp:940
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSLocation_LoadPersistentRefChunk {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
  public:
    char fileState[0x2b8];
    unsigned uiChunkSize;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct UnloadedRefData {
    unsigned uiRefID, uiParentSpaceID, uiCellKey;
};
typedef BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefArray;
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor;
// Only the address of the removed ID set is passed to the membership test.
struct RemovedRefs {};
struct OverrideData {
    RefArray AddedDataA;
    RemovedRefs RemovedDataSet;
};
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
extern void ScrapHeap_Deallocate(ScrapHeap *, void *);
extern TESFile *TESForm_GetFile(const TESForm *, int);
extern TESFile *TESFile_GetThreadSafeFile(TESFile *, unsigned);
extern bool TESFile_FindForm(TESFile *, TESForm *);
extern CHUNK_ID TESFile_GetTESChunk(TESFile *);
extern bool TESFile_NextChunk(TESFile *);
extern bool TESFile_GetChunkData_uint(TESFile *, void *, unsigned);
// SetSize takes the output array as its receiver and the chunk record count.
extern bool BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize(RefArray *, unsigned);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
// GetIsElement takes the set following AddedDataA and a reference to the adjusted ID.
extern bool BSTSetBase_GetIsElement_uint(const RemovedRefs *, const unsigned &);

static inline unsigned GetSize(const BSTArrayBase &a) {
    return a.size;
}
static inline void Reserve(RefArray &array, unsigned count) {
    if (count > array.QAllocSize())
        array.SetAllocSize(Functor(&array), array.QAllocSize(), count, sizeof(UnloadedRefData));
}
static inline void Append(RefArray &array, const UnloadedRefData *entries, unsigned sourceIndex) {
    unsigned i = array.AddUninitialized(Functor(&array), array.QAllocSize(), sizeof(UnloadedRefData));
    if (i != ~0u)
        new (&static_cast<UnloadedRefData *>(array.data)[i]) UnloadedRefData(entries[sourceIndex]);
}

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
  public:
    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    ObjectRefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    ObjectRefHandle hHorseLocMarker;
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> SpecialRefsA;
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;
    OverrideData *pOverrideData;
    bool LoadPersistentRefChunk(RefArray &aOutArray);
};

// src: PC_PDB_2019 0x14037f3d0
bool BGSLocation::LoadPersistentRefChunk(RefArray &aOutArray) {
    MemoryContext context(0x68);
    if (aOutArray.data) {
        aOutArray.Deallocate();
        aOutArray.size = 0;
    }
    TESFile *file = TESForm_GetFile(this, 0);
    if (file && (file = TESFile_GetThreadSafeFile(file, 65536)) && TESFile_FindForm(file, this)) {
        for (CHUNK_ID chunk = TESFile_GetTESChunk(file); chunk; chunk = TESFile_GetTESChunk(file)) {
            if (chunk == 'RPCL') {
                unsigned count = file->uiChunkSize / sizeof(UnloadedRefData);
                if (count) {
                    UnloadedRefData *records = static_cast<UnloadedRefData *>(ScrapHeap_Allocate(
                        MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(UnloadedRefData), 8));
                    TESFile_GetChunkData_uint(file, records, count * sizeof(UnloadedRefData));
                    BSTArray_UnloadedRefData_BSTArrayHeapAllocator_SetSize(&aOutArray, count);
                    RemovedRefs *removed = 0;
                    if (pOverrideData)
                        removed = &pOverrideData->RemovedDataSet;
                    for (unsigned i = 0; i < count; ++i) {
                        UnloadedRefData &entry = records[i];
                        TESForm_AddCompileIndex(entry.uiRefID, file);
                        TESForm_AddCompileIndex(entry.uiParentSpaceID, file);
                        if (!removed || !BSTSetBase_GetIsElement_uint(removed, entry.uiRefID)) {
                            UnloadedRefData &dest = static_cast<UnloadedRefData *>(aOutArray.data)[i];
                            dest.uiRefID = records[i].uiRefID;
                            dest.uiParentSpaceID = records[i].uiParentSpaceID;
                            dest.uiCellKey = records[i].uiCellKey;
                        }
                    }
                    ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), records);
                }
            }
            if (!TESFile_NextChunk(file))
                break;
        }
    }
    if (pOverrideData) {
        Reserve(aOutArray, aOutArray.size + GetSize(pOverrideData->AddedDataA));
        for (unsigned i = 0; i < pOverrideData->AddedDataA.size; ++i)
            Append(aOutArray, static_cast<UnloadedRefData *>(pOverrideData->AddedDataA.data), i);
    }
    return GetSize(aOutArray) != 0;
}
}   // namespace ns_BGSLocation_LoadPersistentRefChunk
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14037f800  shared/tesforms/world/BGSLocation.cpp:1103
namespace ns_BGSLocation_HandleLocationLoad {
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BGSLocation;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};


class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESQuest : public TESForm
{
public:
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0;
    BGSLocation* pLocation;   // D8 (guessed name)

    void SetWantDormant(bool abWantDormant);
};

class IOTask
{
public:
    virtual ~IOTask();
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            delete this;
        return lRefCount;
    }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
    volatile long m_uiRefCount;   // 30
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    uint64_t uiUnknown38;                             // meaning unknown
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50;   // BSTArray
    uint64_t uiUnknown58, uiUnknown60, uiUnknown68;   // BSTArray
    TESForm* pForm;   // 70 (guessed name)
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask
{
public:
    explicit QueuedPromoteLocationReferencesTask(BGSLocation* apLocation);

    BGSLocation* pLocation;   // 78 (guessed name)

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};


void QueuedPromoteReferencesTask_QueueMe(QueuedPromoteReferencesTask* apTask);   // queues the task on BGSDynamicPersistenceManager


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class TESDataHandler
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler* pinstanceS

struct SpecialRefData;
struct UniqueNPCData;
class TESFaction;
class TESObjectREFR;

class BGSLocation
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // TESForm
    uint64_t uiUnknown20, uiUnknown28;                             // TESFullName
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;   // BGSKeywordForm
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    uint32_t hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    uint32_t hHorseLocMarker;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90;   // SpecialRefsA
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8;   // UniqueNPCsA
    OverrideData* pOverrideData;
    uint64_t uiUnknownB8, uiUnknownC0, uiUnknownC8;
    uint64_t uiUnknownD0, uiUnknownD8, uiUnknownE0;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;

    void HandleLocationLoad();
};

// src: PC_PDB_2019 0x14037f800
void BGSLocation::HandleLocationLoad()
{
    spPromoteRefsTask = new QueuedPromoteLocationReferencesTask(this);
    QueuedPromoteReferencesTask_QueueMe(spPromoteRefsTask);

    BSTArray<TESForm*>& quests = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[80];
    for (BSTArray<TESForm*>::iterator it = quests.begin(), end = quests.end(); it != end; ++it) {
        TESQuest* pQuest = static_cast<TESQuest*>(*it);
        if (pQuest && pQuest->pLocation == this)
            pQuest->SetWantDormant(false);
    }
}
}   // namespace ns_BGSLocation_HandleLocationLoad

// @f4 0x14037f900  shared/tesforms/world/BGSLocation.cpp:1128
namespace ns_BGSLocation_UnloadLocation {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_LOCATION = 0x68 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    char pad08[0x28];
    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    void operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pPrevious = pObject;
            pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
    }
    operator T*() const { return pObject; }

    T* pObject;
};

class IOManager
{
public:
    void CancelTask(IOTask* apTask, void* apUserData);
};

extern IOManager* pIOManager_2;


template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual TESObjectREFR* AsReference();

    char pad08[0x18];
};

class BGSLocation;

class BGSDynamicPersistenceManager
{
public:
    void DemoteReferences(const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apReferences, TESForm* apOwner);
    bool DemoteReference(TESObjectREFR* apReference, TESForm* apOwner, bool abForce);
};

extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

class TESQuest : public TESForm
{
public:
    void SetWantDormant(bool abWant);

    char pad20[0xd8 - 0x20];
    BGSLocation* pLocation;
};

class TESDataHandler
{
public:
    char pad00[0x7e8];
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QuestArray;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSLocation : public TESForm
{
public:
    void UnloadLocation();

    char pad20[0x50 - 0x20];
    BGSLocation* pParentLocation;
    char pad58[0xb8 - 0x58];
    BSTArray<uint32_t, BSTArrayHeapAllocator> PersistentRefs;
    char padd0[0xe8 - 0xd0];
    BSTSmartPointer<IOTask> spLoadTask;
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> PromotedRefs;
    volatile int iLoadedCount;
    char pad10c[0x128 - 0x10c];
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x14037f900
void BGSLocation::UnloadLocation()
{
    AutoMemContext context(MEM_CONTEXT_LOCATION);
    BSAutoLock<BSSpinLock> lock(Lock);
    if (--iLoadedCount == 0)
    {
        if (spLoadTask)
        {
            pIOManager_2->CancelTask(spLoadTask, 0);
            spLoadTask = 0;
        }
        if (PromotedRefs.size)
        {
            BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReferences(&PromotedRefs, this);
            if (PromotedRefs.data)
            {
                PromotedRefs.Deallocate();
                PromotedRefs.size = 0;
            }
        }
        for (uint32_t& uiFormID : PersistentRefs)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            if (pForm && pForm->AsReference())
                BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReference((TESObjectREFR*)pForm, this, false);
        }
        for (TESQuest*& pQuest : BSTSingletonSDMBase_pinstanceS_TESDataHandler->QuestArray)
        {
            if (pQuest && pQuest->pLocation == this)
                pQuest->SetWantDormant(true);
        }
    }
    if (pParentLocation)
        pParentLocation->UnloadLocation();
}
}   // namespace ns_BGSLocation_UnloadLocation

// @f4 0x14037fb30  shared/tesforms/world/BGSLocation.cpp:1184
namespace ns_BGSLocation_FinishLoadingLocation {
class BGSLocation;

// Files the allocations made in a scope under one memory context and restores the previous one afterwards.
// The thread's current context is etMemContextS (declared with the settings).
enum MEM_CONTEXT
{
    MEM_CONTEXT_LOCATION = 0x68
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext) { ePrevious = etMemContextS; etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = ePrevious; }

private:
    uint32_t ePrevious;   // 0x0
};

// The handles of the references a location has promoted.
struct RefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// BSTArray<BSPointerHandle<TESObjectREFR> >::CopyTo
bool BSTArray_CopyTo_BGSLocation(const RefHandleArray* apThis, RefHandleArray& arDest);

// A background task; released through its own reference count and deleted when the last reference goes.
class IOTask
{
public:
    virtual ~IOTask();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef()
    {
        unsigned int uiCount = _InterlockedDecrement(&uiRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned char pad_0008[0x28];
    long uiRefCount;   // 0x30
};

class QueuedPromoteLocationReferencesTask : public IOTask
{
public:
    unsigned char pad_0038[0x20];
    RefHandleArray PromotedRefs;   // 0x58
};

// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRef(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRef(); }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            if (m_pObject) m_pObject->IncRef();
            if (pOld) pOld->DecRef();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;   // 0x0
};

// The story manager's event for a location that has finished loading.
struct BGSLocationLoadedStoryEvent
{
    BGSLocation* pLocation;   // 0x0
};

// BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent
BGSLocationLoadedStoryEvent* BGSLocationLoadedStoryEvent_ctor(BGSLocationLoadedStoryEvent* apThis, BGSLocation* apLocation);

// The global event for the same thing.
struct BGSLocationLoadedEvent
{
    BGSLocation* pLocation;   // 0x0
};

// Sends a BGSLocationLoadedEvent to its global event source.
void TESObjectREFR_Events_SendLocationLoaded(const BGSLocationLoadedEvent& arEvent);

extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;   // the story manager's index for BGSLocationLoadedStoryEvent


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(BGSLocationLoadedStoryEvent_uiIndex, &arEvent); }

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

class BGSLocation
{
public:
    void FinishLoadingLocation();

    unsigned char pad_0000[0xe8];
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;   // 0xe8
    RefHandleArray PromotedRefsArray;                                   // 0xf0
};

// src: PC_PDB_2019 0x14037fb30
void BGSLocation::FinishLoadingLocation()
{
    if (spPromoteRefsTask)
    {
        AutoMemContext context(MEM_CONTEXT_LOCATION);

        // Take over the references the task promoted, then let the task go.
        BSTArray_CopyTo_BGSLocation(&spPromoteRefsTask->PromotedRefs, PromotedRefsArray);
        spPromoteRefsTask = 0;

        BGSLocationLoadedStoryEvent loadedStoryEvent;
        BGSLocationLoadedStoryEvent_ctor(&loadedStoryEvent, this);
        BGSStoryEventManager::QInstance().AddEvent(loadedStoryEvent);

        BGSLocationLoadedEvent loadedEvent;
        loadedEvent.pLocation = this;
        TESObjectREFR_Events_SendLocationLoaded(loadedEvent);
    }
}
}   // namespace ns_BGSLocation_FinishLoadingLocation

// @f4 0x1403800f0  shared/tesforms/world/BGSLocation.cpp:1598
namespace ns_BGSLocation_AddSpecialRef {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~Unknown_ContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// The base of every form.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (GetFile)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A position in a BSTArray<BGSLocationRefType*>.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSLocationRefType* const* item) : item(item) {}
    BGSLocationRefType* const*& Get() { return item; }
    BGSLocationRefType* const& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSLocationRefType* const* item;
};

// A BSTArray<BGSLocationRefType*> on the heap allocator.
class Unknown_RefTypeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        BGSLocationRefType* const* first = nullptr;
        if (size) {
            first = static_cast<BGSLocationRefType* const*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        BGSLocationRefType* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSLocationRefType* const*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A reference.  src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    bool HasLocationRefType(BGSLocationRefType* apType) const;
    BGSLocationRefType* GetBaseLocationRefType() const;
};

// TESObjectREFR::GetLocRefTypeArray.  src: f4decomp_symbols.json
const Unknown_RefTypeArray* TESObjectREFR_GetLocRefTypeArray(const TESObjectREFR* apRef);

// Whether a file is a master file.  src: f4decomp_symbols.json (folded)
bool TESFile_GetMaster(TESFile* apFile);

// Where an unloaded reference is.  src: PC_PDB_2019 UnloadedRefData
struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}

    uint32_t iRefID;
    uint32_t iParentSpaceID;
    uint32_t uiCellKey;
};

// A special reference of a location.  src: PC_PDB_2019 SpecialRefData
struct SpecialRefData {
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

// Matches the special references of one reference.
struct Unknown_IsRef {
    TESObjectREFR** ppRef;
};

// A BSTArray<SpecialRefData> on the heap allocator.
class Unknown_SpecialRefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Push(const SpecialRefData& arData)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SpecialRefData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            SpecialRefData* slot = static_cast<SpecialRefData*>(data) + index;
            if (slot) {
                *slot = arData;
            }
        }
    }
};

// The special references of a location.  src: f4decomp_symbols.json (SpecialRefDataArray::Add)
class SpecialRefDataArray : public Unknown_SpecialRefArray {
public:
    uint32_t Add(const SpecialRefData& arData);
};

// BSTArray<SpecialRefData>::ConditionalRemove.  src: PC_PDB_2019 0x140383e10
void BSTArray_ConditionalRemove_SpecialRefData(SpecialRefDataArray* apArray, const Unknown_IsRef& arPredicate, bool abAll);

// A location.  src: PC_PDB_2019 BGSLocation
class BGSLocation {
public:
    static void FillUnloadedRefDataForRef(TESObjectREFR* apRef, UnloadedRefData& arData);
    void AddSpecialRef(TESObjectREFR* apRef);

    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* pFullNameVtable;
    void* sFullName;
    void* pKeywordFormVtable;
    void* pKeywordFormBaseVtable;
    void* pKeywords;
    uint32_t uiNumKeywords;
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    uint32_t hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    uint32_t hHorseLocMarker;
    SpecialRefDataArray SpecialRefsA;
};

// Adds the special references of a reference to the location, first dropping the ones it had.
// src: PC_PDB_2019 0x1403800f0
void BGSLocation::AddSpecialRef(TESObjectREFR* apRef)
{
    Unknown_ContextScope context(0x68);
    if (apRef) {
        if (apRef->GetFile(0) && TESFile_GetMaster(apRef->GetFile(0))) {
            Unknown_IsRef isRef = { &apRef };
            BSTArray_ConditionalRemove_SpecialRefData(&SpecialRefsA, isRef, true);
        }
        if (!apRef->IsDeleted() && apRef->HasLocationRefType(nullptr)) {
            const Unknown_RefTypeArray* pTypes = TESObjectREFR_GetLocRefTypeArray(apRef);
            if (pTypes) {
                for (auto pType : *pTypes) {
                    SpecialRefData refdata;
                    refdata.pType = pType;
                    FillUnloadedRefDataForRef(apRef, refdata.RefData);
                    SpecialRefsA.Push(refdata);
                }
            } else if (apRef->GetBaseLocationRefType()) {
                SpecialRefData refdata;
                refdata.pType = apRef->GetBaseLocationRefType();
                FillUnloadedRefDataForRef(apRef, refdata.RefData);
                SpecialRefsA.Add(refdata);
            }
        }
    }
}
}   // namespace ns_BGSLocation_AddSpecialRef

// @f4 0x140380600  shared/tesforms/world/BGSLocation.cpp:1736
namespace ns_BGSLocation_IsRefDisabled {
extern BSReadWriteLock MetaMapLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
struct Handle {
  unsigned id;
  Handle() : id(0) {}
};
struct ParentData {
  Handle parent;
  bool opposite;
  ParentData &operator=(const ParentData &value) {
    parent = value.parent;
    opposite = value.opposite;
    return *this;
  }
};
class TESObjectREFR {
public:
  char formHeader[0x10];
  unsigned flags;
  char formTail[12];
  struct HandleRef {
    virtual ~HandleRef();
    virtual void DeleteThis();
    long count;
    void release() {
      if (!(_InterlockedDecrement(&count) & 0x3ff))
        DeleteThis();
    }
  } handle;
};
struct RefrPtr {
  TESObjectREFR *ptr;
  RefrPtr() : ptr(0) {}
  ~RefrPtr() {
    if (ptr)
      ptr->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &, RefrPtr &);
template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  Slot<T> *find(unsigned key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};
struct RefFlags {
  unsigned flags, referenceState;
};
extern Table<ParentData> BGSLocation_EnableParentMap_at_8;
extern Table<RefFlags> BGSLocation_MetaDataMap_at_8;
extern Table<bool> BGSLocation_InitDisableMap_at_8;
class BGSLocation {
public:
  static bool IsRefDisabled(unsigned);
};
// src: PC_PDB_2019 0x140380600
bool BGSLocation::IsRefDisabled(unsigned auiRefID) {
  bool disabled = false;
  ParentData parentdata;
  if (BGSLocation_EnableParentMap_at_8.get(auiRefID, parentdata)) {
    RefrPtr spparent;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(parentdata.parent, spparent);
    if (spparent.ptr) {
      disabled = parentdata.opposite ? !((spparent.ptr->flags >> 11) & 1)
                                     : ((spparent.ptr->flags >> 11) & 1) != 0;
    }
  } else {
    BSReadWriteLock_LockForRead(&MetaMapLock);
    Slot<RefFlags> *entry = BGSLocation_MetaDataMap_at_8.find(auiRefID);
    bool found = entry != 0;
    unsigned flags = 0;
    if (found)
      flags = entry->value.flags;
    BSReadWriteLock_UnlockRead(&MetaMapLock);
    if (found)
      disabled = ((flags >> 1) & 1) != 0;
    else
      BGSLocation_InitDisableMap_at_8.get(auiRefID, disabled);
  }
  return disabled;
}
}   // namespace ns_BGSLocation_IsRefDisabled

// @f4 0x140380a10  shared/tesforms/world/BGSLocation.cpp:1815
namespace ns_BGSLocation_ClearCreatedRef {
extern "C" __declspec(dllimport) int __cdecl
memcpy_s(void *dst, size_t dstSize, const void *src, size_t count) throw();

extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();


class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) {
    pLock->LockForWrite();
  }
  ~BSAutoWriteLock() throw() {
    if (pLock) {
      pLock->UnlockWrite();
    }
  }

  BSReadWriteLock *pLock;
};

class BGSLocation;

class ExtraDataList {
public:
  BGSLocation *GetLocation() const throw();
};

class TESFileArray;
class TESForm {
public:
  bool IsCreated() const throw();

  void *vtable;
  TESFileArray* pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
};

class TESObjectREFR : public TESForm {
public:
  char pad018[0x100 - 0x18];
  ExtraDataList *pExtraList;
};

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

// A scatter table keyed by form ID.
template <class T> struct BSTHashMap {
  struct Entry {
    unsigned int key;
    T value;
    Entry *next;
  };
  void *pad00;
  unsigned int pad08;
  unsigned int capacity;
  unsigned int freeCount;
  unsigned int lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline void Remove(unsigned int key) throw() {
    unsigned int hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    if (!entries)
      return;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
  }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator : public BSTArrayIteratorBase {
    iterator(T *apItem) : pItem(apItem) {}
    T *operator->() const { return pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const {
      return pItem != arOther.pItem;
    }
    T *pItem;
  };

  T *GetData() { return static_cast<T *>(data); }
  __forceinline iterator begin() {
    if (!size)
      return iterator(0);
    return iterator(GetData());
  }
  __forceinline iterator end() {
    if (!size)
      return iterator(0);
    return iterator(GetData() + size);
  }
  __forceinline iterator RemoveFast(iterator aWhere) {
    unsigned int index = static_cast<unsigned int>(aWhere.pItem - GetData());
    unsigned int remaining = size - index - 1;
    unsigned int moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(GetData() + index);
  }
};

class BGSLocation {
public:
  static void ClearCreatedRef(TESObjectREFR &arRef);

  char pad000[0xd0];
  BSTArray<BSTTuple<BGSLocationRefType *, unsigned int> > NewSpecialRefsA;
};

extern BSReadWriteLock MetaMapLock;
extern BSTHashMap<void *> BGSLocation_MetaDataMap;

// src: PC_PDB_2019 0x140380a10
void BGSLocation::ClearCreatedRef(TESObjectREFR &arRef) {
  if (arRef.IsCreated()) {
    BSAutoWriteLock lock(MetaMapLock);
    BGSLocation_MetaDataMap.Remove(arRef.iFormID);
    BGSLocation *pLocation = arRef.pExtraList->GetLocation();
    if (pLocation) {
      BSTArray<BSTTuple<BGSLocationRefType *, unsigned int> >::iterator it =
          pLocation->NewSpecialRefsA.begin();
      while (pLocation && it != pLocation->NewSpecialRefsA.end()) {
        if (it->second == arRef.iFormID) {
          it = pLocation->NewSpecialRefsA.RemoveFast(it);
        } else {
          ++it;
        }
      }
    }
  }
}
}   // namespace ns_BGSLocation_ClearCreatedRef

// @f4 0x140380be0  shared/tesforms/world/BGSLocation.cpp:1838
namespace ns_BGSLocation_SetRefMetaData {
class BSReadWriteLock
{
public:
    __declspec(noalias) void LockForWrite();
    __declspec(noalias) void UnlockWrite();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

struct BSWriteLockGuard
{
    BSReadWriteLock* pLock;
    BSWriteLockGuard(BSReadWriteLock* p) : pLock(p) { pLock->LockForWrite(); }
    ~BSWriteLockGuard() { pLock->UnlockWrite(); }
};

struct MemoryContextGuard
{
    uint32_t uiPrev;
    MemoryContextGuard(uint32_t c) : uiPrev(etMemContextS) { etMemContextS = c; }
    ~MemoryContextGuard() { etMemContextS = uiPrev; }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


struct SpecialRefMetaEntry;

bool BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(void* pTable, SpecialRefMetaEntry* pEntries, unsigned int uiHash, const unsigned int& arKey, const SpecialRefMetaData& arValue, NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_SpecialRefMetaData(void* pTable);

extern unsigned char BGSLocation_MetaDataMap_at_8[];
extern SpecialRefMetaEntry* BGSLocation_MetaDataMap_pTable;
extern BSReadWriteLock MetaMapLock;

class BGSLocation
{
public:
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arData);
};

// src: PC_PDB_2019 0x140380be0
void BGSLocation::SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arData)
{
    MemoryContextGuard context(0x68);
    BSWriteLockGuard locker(&MetaMapLock);
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiRefID, 0);
    const unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_SpecialRefMetaData_NoOpPreviousValueFunctor(BGSLocation_MetaDataMap_at_8, BGSLocation_MetaDataMap_pTable, hash, auiRefID, arData, functor))
        BSTScatterTableBase_Rehash_SpecialRefMetaData(BGSLocation_MetaDataMap_at_8);
}
}   // namespace ns_BGSLocation_SetRefMetaData

// @f4 0x1403810b0  shared/tesforms/world/BGSLocation.cpp:1954
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSLocation_AddLocationLink {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T1, class T2>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    bool operator==(const BSTTuple& other) const { return first == other.first && second == other.second; }

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Find(const T& item) const
    {
        uint32_t count = this->size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                index = i;
        }
        return index;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140386720
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class BGSLocation;

namespace LocationLinked {
struct Event {
    Event(const BGSLocation* loc1, const BGSLocation* loc2, const BGSKeyword* key, bool added)
        : pLoc1(loc1), pLoc2(loc2), pKeyword(key), bAdded(added)
    {
    }

    const BGSLocation* pLoc1;
    const BGSLocation* pLoc2;
    const BGSKeyword* pKeyword;
    bool bAdded;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// the location-link event source (a function-local static in an anonymous namespace)
BSTEventSource<LocationLinked::Event>* LocationLinked_QEventSource();

typedef BSTTuple<unsigned int, unsigned int> LocationLink;
typedef BSTArray<LocationLink, BSTArrayHeapAllocator> LocationLinkArray;

// links between locations, by keyword form ID
extern BSTHashMap<unsigned int, LocationLinkArray*, BSTDefaultScatterTable> BGSLocation_LocLinkMap;

class BGSLocation : public TESForm {
public:
    static void AddLocationLink(const BGSLocation& arLoc1, const BGSLocation& arLoc2, const BGSKeyword& arKey);
};

// src: PC_PDB_2019 0x1403810b0
// Records that two locations are linked by a keyword (higher form ID first) and announces it.
void BGSLocation::AddLocationLink(const BGSLocation& arLoc1, const BGSLocation& arLoc2, const BGSKeyword& arKey)
{
    unsigned int uiID1 = arLoc1.iFormID;
    unsigned int uiID2 = arLoc2.iFormID;
    LocationLink link;
    if (uiID1 > uiID2) {
        link.first = uiID1;
        link.second = uiID2;
    } else {
        link.first = uiID2;
        link.second = uiID1;
    }

    LocationLinkArray* pcurrdata = 0;
    bool bAdd = true;
    if (BGSLocation_LocLinkMap.GetAt(arKey.GetFormID(), pcurrdata) && pcurrdata) {
        bAdd = pcurrdata->Find(link) == 0xffffffff;
    } else {
        pcurrdata = new LocationLinkArray;
        BGSLocation_LocLinkMap.SetAt(arKey.GetFormID(), pcurrdata);
    }
    if (bAdd)
        pcurrdata->Add(link);
    LocationLinked_QEventSource()->Notify(LocationLinked::Event(&arLoc1, &arLoc2, &arKey, true));
}
}   // namespace ns_BGSLocation_AddLocationLink
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140381630  shared/tesforms/world/BGSLocation.cpp:2031
namespace ns_BGSLocation_CollectLinkedLocations {
// src: PC_PDB_2019 0x140381630

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    BSTScatterTableKernel() {}
    BSTScatterTableKernel(char* marker) : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<typename Traits::Entry*>(marker)) {}

    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    __forceinline bool SetAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
__forceinline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase(char* marker) : Kernel(marker) { this->entries = 0; }

    __forceinline void Insert(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, functor))
            Rehash();
    }

protected:
    ~BSTScatterTableBase();

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    BSTScatterTable(char* marker) : BSTScatterTableBase<Traits>(marker) {}
};

template <class K>
class BSTSet {
public:
    typedef BSTScatterTable<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > Table;

    BSTSet() : table(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy) {}

    unsigned int size() const { return table.size - table.freeCount; }
    __forceinline void insert(const K& key) { table.Insert(key); }

    uint64_t unk00;
    Table table;
};

template <class K, class V>
struct BSTHashMapEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    BSTHashMapEntry* GetNext() const { return next; }

    K first;
    V second;
    BSTHashMapEntry* next;
};

template <class K, class V>
struct BSTHashMapTraitsLocal {
    typedef K Key;
    typedef V Value;
    typedef BSTHashMapEntry<K, V> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> Hasher;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTHashMapTraitsLocal<K, V> Traits;

    bool GetAt(const K& key, V& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Traits::Entry* entry = kernel.Find(entries, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    uint64_t unk00;
    BSTScatterTableKernel<Traits> kernel;
    uint64_t unk18;
    typename Traits::Entry* entries;
};



class BGSLocation;

template <class T>
class BSScrapArray;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArray;

typedef BSTArray<BSTTuple<unsigned int, unsigned int> > KeywordArray;

class BGSLocation : public TESForm {
public:
    static void CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray);
};

struct LinkVisitor {
    BSTSet<unsigned int>* pSet;
};

struct CollectContext {
    const BGSLocation* pLoc;
    BSScrapArray<BGSLocation*>* pOutArray;
};

struct CollectVisitor {
    CollectContext* pContext;
};

void BSTArray_ForEach_lambda_91538c64(KeywordArray* apArray, LinkVisitor& arVisitor);
void BSTScatterTableBase_ForEachImpl_lambda_af5c56db(BSTSet<unsigned int>::Table* apTable, CollectVisitor& arVisitor);

extern BSTHashMap<unsigned int, KeywordArray*> BGSLocation_LocLinkMap;

void BGSLocation::CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray)
{
    KeywordArray* pLinks;
    if (BGSLocation_LocLinkMap.GetAt(arKey.GetFormID(), pLinks) && pLinks) {
        BSTSet<unsigned int> chainGang;
        chainGang.insert(arLoc.GetFormID());
        {
            // Q14: the size is read before the visitor is built
            unsigned int uiSize = chainGang.size();
            LinkVisitor kLink = {&chainGang};
            unsigned int uiCount;
            do {
                uiCount = uiSize;
                BSTArray_ForEach_lambda_91538c64(pLinks, kLink);
                uiSize = chainGang.size();
            } while (uiSize > uiCount);
        }
        {
            CollectContext kContext = {&arLoc, &arOutArray};
            CollectVisitor kCollect = {&kContext};
            BSTScatterTableBase_ForEachImpl_lambda_af5c56db(&chainGang.table, kCollect);
        }
    }
}
}   // namespace ns_BGSLocation_CollectLinkedLocations

// @f4 0x1403824d0  shared/tesforms/world/BGSLocation.cpp:2353
namespace ns_BGSLocation_Revert {
struct MemoryContextGuard {
    uint32_t previous;
    explicit MemoryContextGuard(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextGuard() { etMemContextS = previous; }
};

template <class T>
struct ArrayT : BSTArrayHeapAllocator, BSTArrayBase {
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSLoadFormBuffer {
public:
    uint8_t pad00[0x44];
    uint32_t uiFlags;
    bool IsResetting() const { return ((uiFlags >> 30) & 1) != 0; }
};

class TESForm {
public:
    virtual ~TESForm();
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    uint8_t pad08[0x18];
};

struct SpecialRefData;
struct UniqueNPCData;
struct KEYWORD_DATA;
struct RefTypeTuple;

class BGSLocation : public TESForm {
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    uint8_t pad20[0xb8 - 0x20];
    ArrayT<uint32_t> NewUnloadedRefsA;
    ArrayT<RefTypeTuple> NewSpecialRefsA;
    uint8_t padE8[0x110 - 0xe8];
    ArrayT<KEYWORD_DATA> KeywordDataA;
    uint8_t pad128[0x134 - 0x128];
    bool bCleared;
    bool bEverCleared;
};

// src: PC_PDB_2019 0x1403824d0
void BGSLocation::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextGuard guard(0x68);
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->uiFlags & 0x80000000) {
        bCleared = false;
        bEverCleared = false;
    }
    if (apLoadGameBuffer->IsResetting()) {
        KeywordDataA.clear();
    }
    NewUnloadedRefsA.clear();
    NewSpecialRefsA.clear();
}
}   // namespace ns_BGSLocation_Revert

// @f4 0x140382bb0  shared/tesforms/world/BGSLocation.cpp:1358
namespace ns_IsRefMetaDataDead {

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct SpecialRefMetaData {
    enum FLAG {
        FLAG_0 = 0
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    bool TestFlag(FLAG aeFlag) const { return (uiFlags & (1 << aeFlag)) != 0; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};



class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiHours, unsigned int auiLastSeen, bool abForce);
};


extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

inline Actor* ToActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

// src: PC_PDB_2019 0x140382bb0
bool IsRefMetaDataDead(unsigned int auiRefID, const SpecialRefMetaData& arMetaData)
{
    bool bdead = false;
    if (arMetaData.TestFlag(SpecialRefMetaData::FLAG_0)) {
        TESForm* pform = TESForm_GetFormByNumericID(auiRefID);
        if (pform) {
            NiPointer<TESObjectREFR> spref(pform->IsReference() ? static_cast<TESObjectREFR*>(pform) : 0);
            if (spref && ToActor(spref.m_pObject)) {
                if (!spref->GetRefRespawns() || !ToActor(spref.m_pObject)->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false))
                    bdead = true;
            }
        } else {
            if (arMetaData.uiLastSeenTime != 0xffffffff)
                bdead = !TESObjectCELL::CheckShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), arMetaData.uiLastSeenTime, true);
            else
                bdead = true;
        }
    }
    return bdead;
}
}   // namespace ns_IsRefMetaDataDead

// @f4 0x140383260  shared/tesforms/world/BGSLocation.cpp:2245
namespace ns_BGSLocation_lambda_15106a3c_operator_call {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Removes items, keeping the order (the body of the kept copy BSTArray<unsigned int>::Remove 0x14024a470).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The index of the first item equal to the given one, or -1 (the shape of the kept copy 0x14018d660).
    int GetItemIndex(const T& aItem, uint32_t auiStartIndex = 0) const
    {
        int iIndex = -1;
        for (uint32_t i = auiStartIndex; i < size && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

class TESFile;


// A reference the location keeps while it is unloaded (16 bytes; only the form ID is used here, names inferred).
struct UnloadedRefData
{
    uint64_t uiData;
    uint32_t uiRefID;
    uint32_t uiExtra;
};

// Only the members used here (names inferred).
class BGSLocation : public TESForm
{
public:
    uint8_t pad_0020[0x98];
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewRefIDA;               // 0xb8
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> UnloadedRefA;     // 0xd0
    uint8_t pad_00e8[0x20];
    volatile uint32_t uiLoadedCount;                                   // 0x108; LoadLocation and UnloadLocation
                                                                       // step it and read it back from memory
};

class BGSDynamicPersistenceManager
{
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abForce);
};
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;   // BGSDynamicPersistenceManager::pInstanceS (the PDB's name; not bound in the shared map)

// The inner functor that marks the reference's unloaded entries (a lambda in the source; name inferred).
struct RemoveRefFunctor
{
    BSContainer::ForEachResult operator()(const UnloadedRefData& arData, bool& abShouldDelete) const
    {
        if (arData.uiRefID == rRef.iFormID)
            abShouldDelete = true;
        return BSContainer::kContinue;
    }

    TESObjectREFR& rRef;
};

// The visitor BGSLocation::RemoveNewRefFromInvalidLocations hands to each location: every location but the reference's
// own forgets it.  src: PC_PDB_2019 (<lambda_15106a3c1d8b865cc749c66cef9b00d1>; capture names inferred)
struct lambda_15106a3c1d8b865cc749c66cef9b00d1
{
    BSContainer::ForEachResult operator()(BGSLocation* apLoc) const;

    BGSLocation*& rpValidLocation;
    TESObjectREFR& rRef;
};

// src: PC_PDB_2019 0x140383260
BSContainer::ForEachResult lambda_15106a3c1d8b865cc749c66cef9b00d1::operator()(BGSLocation* apLoc) const
{
    if (apLoc != rpValidLocation)
    {
        RemoveRefFunctor functor = { rRef };
        apLoc->UnloadedRefA.ConditionalRemove(functor, false);

        int iIndex = apLoc->NewRefIDA.GetItemIndex(rRef.GetFormID());
        if (iIndex != -1)
        {
            apLoc->NewRefIDA.Remove(iIndex, 1);
            if (apLoc->uiLoadedCount)
                BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReference(&rRef, apLoc, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSLocation_lambda_15106a3c_operator_call

// @f4 0x1403839f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1f551a50 {
struct Elem { uint64_t pad0; uint32_t id; uint32_t pad1; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose secondary identifier matches the context.
// src: PC_PDB_2019 0x1403839f0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1f551a50

// @f4 0x140383b40  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_51263bd0 {
struct Obj { uint8_t pad00[0x14]; uint32_t id; };
struct Elem { uint64_t pad00; uint32_t id; uint32_t pad0c; };
struct Ctx {
    Obj* obj;
    bool* outFound;
    int operator()(const Elem& e, bool& remove) const {
        int r = 1;
        if (e.id == obj->id) {
            *outFound = true;
            remove = true;
            r = 0;
        }
        return r;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates 16-byte array entries, flags a match on the target form ID, and removes it.
// src: PC_PDB_2019 0x140383b40
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_51263bd0

// @f4 0x140383cc0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ad5697cd {
struct Elem { uint64_t pad0; uint32_t id; uint32_t pad1; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements whose secondary identifier matches the context.
// src: PC_PDB_2019 0x140383cc0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ad5697cd

// @f4 0x140385570  shared/tesforms/world/TESObjectREFR.h:1362
namespace ns_TESObjectREFR_ForEachLocRefType_lambda_05377137 {
// src: PC_PDB_2019 0x140385570


template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESFile;

class TESForm {
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
};

class BSExtraData {
public:
    char pHead[0x18];
    char unk18[0x08];
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;
    void* ppTail;
};

struct ExtraDataList {
    char pHead[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

struct LocRefFunctor {
    TESForm** ppForm;
    bool* pStop;
    unsigned int* pTargetID;
};

extern "C" void BSTArray_ForEach_lambda_05377137(void* unk18, LocRefFunctor* functor);

class TESObjectREFR {
public:
    char pHead[0x100];
    ExtraDataList* extraList;

    BGSLocationRefType* GetBaseLocationRefType() const;
    void ForEachLocRefType(LocRefFunctor* functor);
};

void TESObjectREFR::ForEachLocRefType(LocRefFunctor* arFunc) {
    BGSLocationRefType* type = GetBaseLocationRefType();
    if (type) {
        unsigned int id = static_cast<unsigned int>(reinterpret_cast<unsigned long long>(type));
        TESFile* file = (*arFunc->ppForm)->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        *arFunc->pStop = (id != *arFunc->pTargetID);
        if (!*arFunc->pStop) {
            return;
        }
    }

    ExtraDataList* extra = extraList;
    BSExtraData* data;
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
        data = extra->list.GetExtraData(0x8b);
    }
    if (data) {
        BSTArray_ForEach_lambda_05377137(data->unk18, arFunc);
    }
}
}   // namespace ns_TESObjectREFR_ForEachLocRefType_lambda_05377137

// @f4 0x140386890  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor {
struct EnableParentData { uint32_t a; uint8_t b; EnableParentData(const EnableParentData& o) : a(o.a), b(o.b) {} EnableParentData& operator=(const EnableParentData& o) { a = o.a; b = o.b; return *this; } };

struct ScatterEntry {
    uint32_t key;
    EnableParentData value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const EnableParentData& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_EnableParentData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const EnableParentData* value);
};

// src: PC_PDB_2019 0x140386890
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const EnableParentData* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_EnableParentData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_EnableParentData_NoOpPreviousValueFunctor

// @f4 0x140387960  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_ctor {
// The constructor of ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 107 (0x6b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLocation;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_ctor

// @f4 0x140388460
namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_dtor {
// The destructor of ConcreteFormFactory<BGSLocation, 107>: clears the factory slot of form type 107 (0x6b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSLocation;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSLocation_107_71_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSLocation_107_71_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSLocation, 107>::ConcreteObjectFormFactory_BGSLocation_107_71_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSLocation_107_71_7_dtor

// @f4 0x140388a30  shared/tesforms/world/BGSLocation.cpp:1402
namespace ns_RefTypeFlagCheckCounter_operator_call {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class BGSLocation {
public:
    static bool IsRefDisabled(unsigned int auiRefID);
};


namespace BSContainer {
enum ForEachResult {
    STOP,
    CONTINUE
};
}

struct UnloadedRefData {
    unsigned int iRefID;
    unsigned int iParentSpaceID;
    unsigned int uiCellKey;
};

struct SpecialRefData {
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

struct SpecialRefMetaData {
    enum FLAG {
        FLAG_0 = 0
    };

    SpecialRefMetaData() : uiFlags(0), uiLastSeenTime(0) {}
    SpecialRefMetaData& operator=(const SpecialRefMetaData& other)
    {
        uiFlags = other.uiFlags;
        uiLastSeenTime = other.uiLastSeenTime;
        return *this;
    }
    bool TestFlag(FLAG aeFlag) const { return (uiFlags & (1 << aeFlag)) != 0; }

    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetRefRespawns() const;
};


class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiHours, unsigned int auiLastSeen, bool abForce);
};

class Calendar {
public:
    unsigned int GetHoursPassed() const;
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

inline Actor* ToActor(TESForm* apForm) { return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0; }

// @f4-second-body 0x140382bb0
inline bool IsRefMetaDataDead(unsigned int auiRefID, const SpecialRefMetaData& arMetaData)
{
    bool bdead = false;
    if (arMetaData.TestFlag(SpecialRefMetaData::FLAG_0)) {
        TESForm* pform = TESForm_GetFormByNumericID(auiRefID);
        if (pform) {
            NiPointer<TESObjectREFR> spref(pform->IsReference() ? static_cast<TESObjectREFR*>(pform) : 0);
            if (spref && ToActor(spref.m_pObject)) {
                if (!spref->GetRefRespawns() || !ToActor(spref.m_pObject)->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false))
                    bdead = true;
            }
        } else {
            if (arMetaData.uiLastSeenTime != 0xffffffff)
                bdead = !TESObjectCELL::CheckShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), arMetaData.uiLastSeenTime, true);
            else
                bdead = true;
        }
    }
    return bdead;
}

extern BSReadWriteLock MetaMapLock;
extern BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> BGSLocation_MetaDataMap;

static inline bool GetMetaData(unsigned int auiRefID, SpecialRefMetaData& aMetaData)
{
    BSAutoReadLock lock(MetaMapLock);
    return BGSLocation_MetaDataMap.GetAt(auiRefID, aMetaData);
}

class RefTypeFlagCheckCounter {
public:
    BSContainer::ForEachResult operator()(const SpecialRefData& aData);

    BGSLocation* pOwnerLoc;
    BGSListForm* pSearchList;
    BGSLocationRefType* pSearchType;
    SpecialRefMetaData::FLAG eSearchFlag;
    bool bSearchValue;
    bool bIgnoreDisabled;
    unsigned int uiFoundCount;
    unsigned int uiTotalCount;
};

// src: PC_PDB_2019 0x140388a30
BSContainer::ForEachResult RefTypeFlagCheckCounter::operator()(const SpecialRefData& aData)
{
    if ((pSearchList && pSearchList->GetItemIndex(aData.pType) >= 0) || (pSearchType && pSearchType == aData.pType)) {
        bool bmatches = false;
        bool bdisabled = false;
        if (bIgnoreDisabled)
            bdisabled = BGSLocation::IsRefDisabled(aData.RefData.iRefID);
        if (!bdisabled) {
            SpecialRefMetaData metadata;
            if (GetMetaData(aData.RefData.iRefID, metadata)) {
                bool bset = metadata.TestFlag(eSearchFlag);
                if (bset && eSearchFlag == SpecialRefMetaData::FLAG_0)
                    bset = IsRefMetaDataDead(aData.RefData.iRefID, metadata);
                bmatches = bset == bSearchValue;
            } else if (!bSearchValue)
                bmatches = true;

            ++uiTotalCount;
            if (bmatches)
                ++uiFoundCount;
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_RefTypeFlagCheckCounter_operator_call

// @f4 0x142b68550
namespace ns_atexit_sLocationFactory {
// Destroys the global ConcreteFormFactory<BGSLocation, 107>: clears the factory slot of form type 107 (0x6b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSLocation;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSLocation (form type 107).
extern ConcreteFormFactory<BGSLocation, 107> sLocationFactory;

// Destroys the global factory at shutdown.
void atexit_sLocationFactory()
{
    sLocationFactory.ConcreteFormFactory<BGSLocation, 107>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLocationFactory
