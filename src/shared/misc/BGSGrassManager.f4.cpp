// Functions of shared/misc/BGSGrassManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/QueuedFile.h"
#include "shared/BSTAtomicValue.h"
#include "types/BSGeometry.h"
#include "types/AddCellGrassTask.h"
#include "types/BSIOStreamTraits.h"
#include "types/NiNode.h"
#include "types/GrassType.h"
#include "NiAVObject.h"
#include "types/BSInstanceTriShape.h"
#include "types/ExtraDataList.h"
#include "enums/ENUM_LOD_MULT.h"

// @f4 0x14018f8e0  shared/misc/BGSGrassManager.cpp:126
namespace ns_BGSQueuedGrassModelHandles_AddRequest {

class NiNode;


template <class T, class Policy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()      { Policy::ReleaseReader(pObject); }
    T& operator*() const    { return *pObject; }

    T* pObject;
};

namespace BSModelDB
{
    enum ENUM_LOD_MULT
    {
        LOD_MULT_FULL
    };

    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0,
        ERROR_NOT_FOUND = 1,
        ERROR_INVALID = 2,
        ERROR_MEMORY = 3,
        ERROR_IO = 4,
        ERROR_BAD_SIZE = 5,
        ERROR_BUSY = 6
    };

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID(const char* apName);
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir)
            : FileID(auiFile, auiExt), uiDir(auiDir) { }

        unsigned int uiDir;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiLength,
        const char* apName, const char* apPrefix);

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            REQUEST_NONE = 0,
            REQUEST_QUEUE = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& areAction,
            unsigned int auiFlags) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);

        struct Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            unsigned long long unk00;
        };
    };

    template <class DataT, class ArgsT>
    class Entry : public EntryBase
    {
    public:
        Entry<DataT, ArgsT>* pNext;
        DataT Data;
        unsigned int UserFlags;
    };

    template <class EntryT>
    struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS>
    struct EntryBucketQueue
    {
        void Push(EntryT* apEntry)
        {
            unsigned int index = uiStep + (BUCKETS / 2U);
            index += (BUCKETS / 2U - 1U);
            index &= (BUCKETS - 1U);
            Buckets[index].Push(apEntry);
        }

        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;
        unsigned long long unkTail[15];
    };

    struct DAP
    {
        unsigned long long unk00;
    };

    template <class DataT, class ArgsT, class PolicyT, unsigned int BUCKETS>
    struct EntryCacheTraits
    {
        unsigned long long unk00;
    };

    template <class CacheTraits>
    class REntryCache
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        EntryType* AcquireIfExist(ID const& arID);
        template <class FunctorT>
        EntryType* Acquire(ID const& arID, FunctorT const& arFunctor);

        unsigned int Ctrl;
        EntryType** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned int unk24;
        unsigned long long unk28[11];
    };

    template <class EntryT, class DB>
    class RHandleType;

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry,
            unsigned int auiFlags,
            BSModelDB::DBTraits::ArgsType const& arArgs);

        unsigned long long unkTraits[14];
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits,
            EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> > ECache;
        unsigned long long unkStreamer[69792];
        EntryBucketQueue<EntryType, 512> ReleaseQueue;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        unsigned long long unkIEntryDB[32];
        EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > Base;
    };

    namespace SDirectory2
    {
        class Cursor;

        class HandlePolicy
        {
        public:
            static void ReleaseReader(Cursor* apCursor);
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, ID const& arID);
    }
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern unsigned int CellGrassDir_uiDir;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSResource
{
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType(EntryT* apEntry) : pEntry(apEntry) { }
        RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) { arOther.pEntry = 0; }
        ~RHandleType()
        {
            if (pEntry != 0)
            {
                EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->Base.ReleaseQueue.Push(pEntry);
                }
            }
        }

        EntryT* pEntry;
    };
}


class BSQueuedResourceCollectionBase : public QueuedFile
{
};

template <class T, class Alloc>
class BSTArray
{
public:
    unsigned int Add(T&& arElem);
    unsigned int uiFlags;
    unsigned int pad04;
    T* pData;
    unsigned int pad10[10];
};

template <unsigned int BYTES>
class BSTSmallArrayHeapAllocator
{
};

template <class DB, unsigned int SLOTS>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef BSResource::Entry<NiPointer<NiNode>,
        typename BSResource::EntryDBTraits<BSModelDB::DBTraits, DB>::CArgs> EntryType;

    struct HandleEntry
    {
        HandleEntry(BSResource::RHandleType<EntryType, DB>&& arHandle, BSFixedString&& arName)
            : Handle(static_cast<BSResource::RHandleType<EntryType, DB>&&>(arHandle))
            , Name(static_cast<BSFixedString&&>(arName))
            , iNext(-1)
        {}

        BSResource::RHandleType<EntryType, DB> Handle;
        BSFixedString Name;
        int iNext;
    };

    void Add(BSResource::RHandleType<EntryType, DB>&& arHandle, bool abBusy,
        BSFixedString&& arName);

    uint8_t unk00[0x78];
    unsigned int uiBusyCount;
    uint8_t unk7c[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<0x30> > Entries;
    int iFirstBusy;
};

class TESModel
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual const char* GetModel();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class TESBoundObject
{
public:
    virtual void Unk000();

    unsigned long long unk008[12];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    unsigned long long unk070[4];
    unsigned long long Data[4];
};

namespace TESModelDB
{
    void QueueTextureSet(TESModel* apModel, QueuedFile* apQueuedFile,
        unsigned int auiLoadLevel);
}

class lambda_94f3b8e40301ab4a3ff1ae6b97e1f822
{
public:
    lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : pReader(&arReader) { }

    BSTSmartPointer<BSResource::SDirectory2::Cursor,
        BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

namespace
{
    struct NameContext
    {
        NameContext(const char* apName)
        {
            pFullName = BSResource::PrepareName(cName,
                static_cast<unsigned int>(sizeof(cName)), apName, "meshes\\");
        }

        char cName[260];
        const char* pFullName;
    };
}

class BGSQueuedGrassModelHandles :
    public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
{
public:
    void AddRequest(TESGrass* apGrass, BSModelDB::DBTraits::ArgsType const& arArgs);
};


// @f4-second-body 0x1401961c0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::Add(
    BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&& arHandle,
    bool abBusy,
    BSFixedString&& arName)
{
    if (arHandle.pEntry != 0)
    {
        HandleEntry entry(static_cast<BSResource::RHandleType<EntryType, BSResource::EntryDB<BSModelDB::DBTraits> >&&>(arHandle),
            static_cast<BSFixedString&&>(arName));
        unsigned int uiIdx = Entries.Add(static_cast<HandleEntry&&>(entry));
        if (abBusy)
        {
            ++uiBusyCount;
            HandleEntry* pData = (Entries.uiFlags & 0x80000000) ? reinterpret_cast<HandleEntry*>(&Entries.pData) : Entries.pData;
            pData[uiIdx].iNext = iFirstBusy;
            iFirstBusy = static_cast<int>(uiIdx);
        }
    }
}

// src: PC_PDB_2019 0x14018f8e0
void BGSQueuedGrassModelHandles::AddRequest(TESGrass* apGrass,
    BSModelDB::DBTraits::ArgsType const& arArgs)
{
    typedef BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<BSModelDB::DBTraits,
            BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType,
        BSResource::EntryDB<BSModelDB::DBTraits> > HandleType;

    TESModelDB::QueueTextureSet(apGrass, this, arArgs.uiLoadLevel);

    NameContext ctx(apGrass->GetModel());
    BSResource::ID grassID(ctx.pFullName);
    BSResource::ID cellGrassID(grassID.uiFile, grassID.uiExt, CellGrassDir_uiDir);

    BSResource::EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    EntryType* pEntry = pDB->Base.ECache.AcquireIfExist(cellGrassID);
    if (pEntry == 0)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor,
            BSResource::SDirectory2::ReaderHandlePolicy> reader =
            BSResource::SDirectory2::GetReader();
        if (BSResource::SDirectory2::Exists(*reader, cellGrassID))
        {
            pEntry = pDB->Base.ECache.Acquire(cellGrassID,
                lambda_94f3b8e40301ab4a3ff1ae6b97e1f822(reader));
        }
    }

    if (pEntry != 0)
    {
        BSResource::EntryDBBaseUtil::RequestAction action =
            BSResource::EntryDBBaseUtil::REQUEST_NONE;
        BSResource::ErrorCode eError = pDB->Base.RequestEntryAction(pEntry, action, 1);
        HandleType handle(pEntry);
        if (action == BSResource::EntryDBBaseUtil::REQUEST_QUEUE)
        {
            eError = pDB->Base.QueueToStreamer(0, pEntry, 1, arArgs);
        }

        if (eError == BSResource::ERROR_BUSY)
        {
            (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
        }

        switch (eError)
        {
        case BSResource::ERROR_NONE:
        case BSResource::ERROR_BUSY:
            Add(static_cast<HandleType&&>(handle), eError == BSResource::ERROR_BUSY,
                BSFixedString());
            break;

        default:
            break;
        }
    }
}
}   // namespace ns_BGSQueuedGrassModelHandles_AddRequest

// @f4 0x14018ff20  shared/misc/BGSGrassManager.cpp:486
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD16")
#pragma push_macro("VPAD2")
#pragma push_macro("VPAD32")
#pragma push_macro("VPAD4")
#pragma push_macro("VPAD64")
#pragma push_macro("VPAD8")
namespace ns_BGSGrassManager_AddCellGrass {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
  unsigned uiPrevious;
};

extern bool BSMultiStreamInstanceTriShape_bQueuedGroupAttach;     // grass groups are queued instead of added at once
extern bool bAllowLoadGrass_uValue_str;     // setting: load grass from the cell's saved data
extern bool bAllowCreateGrass_uValue_str;     // setting: generate grass
extern unsigned NUM_FLOATS_PER_INSTANCE; // floats per grass instance

extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);                 // BSsprintf

template <class T> static inline unsigned GetSize(const BSTArray<T, BSTArrayHeapAllocator> &items) { return items.size; }
template <class T> static inline T &At(BSTArray<T, BSTArrayHeapAllocator> &items, unsigned index) { return static_cast<T *>(items.data)[index]; }
template <class T> static inline void Append(BSTArray<T, BSTArrayHeapAllocator> &items, const T &item) {
  unsigned current = items.capacity;
  unsigned index = items.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&items), current, sizeof(T));
  if (index != ~0u)
    new (static_cast<T *>(items.data) + index) T(item);
}

// Unnamed vtable slots: only the slot numbers matter here.
#define VPAD1(p) virtual void p();
#define VPAD2(p) VPAD1(p##a) VPAD1(p##b)
#define VPAD4(p) VPAD2(p##a) VPAD2(p##b)
#define VPAD8(p) VPAD4(p##a) VPAD4(p##b)
#define VPAD16(p) VPAD8(p##a) VPAD8(p##b)
#define VPAD32(p) VPAD16(p##a) VPAD16(p##b)
#define VPAD64(p) VPAD32(p##a) VPAD32(p##b)

class BSShaderProperty {
public:
  char pad00[0x30];
  unsigned __int64 ulFlags; // 0x30
  char pad38[0xbc];
  float fWavePeriod; // 0xf4
};

class BSOStream;
class BSInstanceTriShape : public NiRefObject {
public:
  VPAD64(Slot2)                                                          // slots 2 to 65
  virtual void BeginQueue(unsigned auiFloatsPerInstance);                // slot 66 (+0x210)
  virtual void UpdateInstance(unsigned auiHandle, unsigned short *apData); // slot 67 (+0x218)
  virtual void FlushQueue(BSTArray<unsigned, BSTArrayHeapAllocator> &arHandles);                // slot 68 (+0x220)
  virtual bool IsQueued();                                               // slot 69 (+0x228)
  char pad10[0x128];
  BSShaderProperty *spShaderProperty; // 0x138
};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
  void SaveGroup(unsigned auiIndex, BSOStream *apOStream, unsigned auiFloatsPerInstance, bool abEndianSwap);
};

struct CellGrassData {
  unsigned __int64 uiGrassTypeKey;
  BSFixedString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  // The cell updates both reference counts inline when it changes the shape.
  __forceinline void SetTriShape(BSInstanceTriShape *shape) { pTriShape = shape; }
  BSTArray<unsigned, BSTArrayHeapAllocator> HandleA;
  // Cell creation inlines the allocation, memory manager lookup and initialization.
  __forceinline CellGrassData() {}
  __forceinline void *operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange, fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam();
};
struct GrassAreaData {
  char data[0x28];
};
class TESGrassAreaParam : public GrassParam {
public:
  GrassAreaData Area; // 0x28
};

class TESObjectLAND {
public:
  bool ShouldQuadBeCulled(unsigned auiQuad, bool abAllowAttaching) const;
  BSGeometry *GetGeometry(unsigned auiBlock);
  void GetVertexLocation(unsigned aiBlock, unsigned aiVertIndex, int *apCellX, int *apCellY, NiPoint3 &arReturn) const;
  int GetGrassParameters(int aiBlock, int aiVertIndex, TESGrassAreaParam *apParam, unsigned auiSize) const;
};

class TESWorldSpace {
public:
  VPAD32(SlotA) VPAD16(SlotB) VPAD8(SlotC) VPAD2(SlotD) // slots 0 to 57
  virtual const char *GetFormEditorID();                // slot 58 (+0x1d0)
};

class TESGrass {
public:
  struct Virtuals {
    void *formMethods[105];
    unsigned char (*GetMinSlope)(const TESGrass *);
    void *setMinSlope;
    unsigned char (*GetMaxSlope)(const TESGrass *);
    void *slopeMethods[3];
    unsigned short (*GetDistanceFromWaterLevel)(const TESGrass *);
    void *setWaterDistance;
    int (*GetUnderwaterState)(const TESGrass *);
  } *vtable;
};
// The form lookup is used only for grass here. The four calls dispatch through grass slots 105 through 113.
extern TESGrass *TESForm_GetFormByNumericID(unsigned);

class ExtraDataList {
public:
  BSTArray<CellGrassData *, BSTArrayHeapAllocator> *GetGrassHandleArray(bool abMustExist);
};
class TESObjectCELL {
public:
  char pad00[0x30];
  BSSpinLock GrassCreateLock; // 0x30
  BSSpinLock GrassTaskLock;   // 0x38
  unsigned char cellFlags;    // 0x40
  ExtraDataList *spExtraList; // 0x48
  char pad50[0x78];
  TESWorldSpace *pWorldSpace; // 0xc8
  TESWorldSpace *GetWorldSpace() const { return cellFlags & 1 ? 0 : pWorldSpace; }
  void GetDataXandY(int &arX, int &arY) const;
  TESObjectLAND *GetLand();
  CellGrassData *GetGrassData(BSInstanceTriShape *apTriShape);
  float GetExteriorWaterHeight();
  void SetAddGrassTask(AddCellGrassTask *apAddGrassTask);
};

namespace BSResource {
enum ErrorCode : int;
class Location {
public:
  Location() : bMounted(false) {}
  virtual ~Location() {
    if (bMounted)
      Unmount();
  }
  void Unmount() { DoUnmount(); }
  virtual void DoMount() = 0;
  virtual void DoUnmount() = 0;
  bool bMounted; // 0x8
};
class LooseFileLocation : public Location {
public:
  LooseFileLocation(const char *apPrefix) : Prefix(apPrefix), uiMinimumAsyncPacketSize(0x10000), bAsyncSupported(false) {}
  virtual ~LooseFileLocation() {}
  virtual void DoMount();
  virtual void DoUnmount();
  ErrorCode DeleteFileA(const char *apSourcePath);
  BSFixedString Prefix;                // 0x10
  unsigned uiMinimumAsyncPacketSize; // 0x18
  bool bAsyncSupported;              // 0x1c
};
} // namespace BSResource

class BSOStream {
public:
  BSOStream(const char *apFileName, BSResource::Location *apLocation);
  virtual ~BSOStream();
  template <class T> void Put(const T &aValue) { traits.Write(&aValue, sizeof(T)); }
  BSIOStreamTraits traits; // 0x8
};

struct CreateGrassParams {
  int iCellX;                   // 0x00
  int iCellY;                   // 0x04
  unsigned uiQuad;              // 0x08
  TESObjectLAND *pLand;         // 0x10
  NiPoint3 *pCenter;            // 0x18
  GrassParam *pParam;           // 0x20
  GrassAreaData *pArea;         // 0x28
  float fWaterRange;               // 0x30
  int iWaterState;                // 0x34
  float fWaterLevel;           // 0x38
  unsigned uiMinSlope;    // 0x3c
  unsigned uiMaxSlope;    // 0x40
  int iSeed;                    // 0x44
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
  void AddCellGrass(TESObjectCELL &arCell, volatile bool *abCancel);
  bool AddCellGrassFromBuffer(TESObjectCELL &arCell);
  bool AddCellGrassFromFile(TESObjectCELL &arCell);

private:
  BSInstanceTriShape *LoadGrassType(GrassParam *apParam, int aiGrassX, int aiGrassY, unsigned __int64 &auiKey,
                                    BSFixedString &aGrassName);
  unsigned CreateGrass(const CreateGrassParams &arParams);

public:
  bool bSavingData;                // 0x01
  void *GrassTypeMap[6];          // 0x08
  BSNonReentrantSpinLock GrassTypeMapLock;       // 0x38
  BSNonReentrantSpinLock AttachQueueLock;        // 0x3c
  BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;           // 0x40
  float fGrassRadius;              // 0x58
  NiPointer<NiNode> spGrassNode;               // 0x60
  int iGrassEvalRadius;            // 0x68
  int iGrassEvalSquared;           // 0x6c
  unsigned uiEvalChunkRadius;      // 0x70
  unsigned short *pInstanceData;   // 0x78
  bool bEnabled;                   // 0x80
};

// src: PC_PDB_2019 0x14018ff20
void BGSGrassManager::AddCellGrass(TESObjectCELL &arCell, volatile bool *abCancel) {
  BSMemoryContextScope context(0x20);
  if (!*abCancel) {
    BSAutoLock<BSSpinLock> createLock(arCell.GrassCreateLock);
    if (!*abCancel) {
      bool bloaded = false;
      if (bEnabled && bAllowLoadGrass_uValue_str) {
        bloaded = AddCellGrassFromBuffer(arCell);
        if (!bloaded)
          bloaded = AddCellGrassFromFile(arCell);
      }
      if (bEnabled && !bloaded && bAllowCreateGrass_uValue_str) {
        int icellx = 0;
        int icelly = 0;
        arCell.GetDataXandY(icellx, icelly);
        const int igrassx = icellx / 12;
        const int igrassy = icelly / 12;
        const int istep = iGrassEvalRadius * 2;
        TESObjectLAND *pland = arCell.GetLand();
        BSTArray<CellGrassData *, BSTArrayHeapAllocator> *pgrassdata = arCell.spExtraList->GetGrassHandleArray(true);
        TESGrassAreaParam pparam[16];
        const int iseed = icellx * icelly;
        for (unsigned uiquad = 0; uiquad < 4; ++uiquad) {
          if (*abCancel)
            break;
          if (arCell.GetLand() && !arCell.GetLand()->ShouldQuadBeCulled(uiquad, true) &&
              arCell.GetLand()->GetGeometry(uiquad)) {
            for (int ix = iGrassEvalRadius; ix < 16; ix += istep) {
              if (*abCancel)
                break;
              for (int iy = iGrassEvalRadius; iy < 16; iy += istep) {
                if (*abCancel)
                  break;
                const int ivert = iy * 17 + ix;
                NiPoint3 centcoord;
                pland->GetVertexLocation(uiquad, ivert, 0, 0, centcoord);
                centcoord.x -= static_cast<float>(uiEvalChunkRadius);
                centcoord.y -= static_cast<float>(uiEvalChunkRadius);
                centcoord.z = 0.0f;
                const int icount = pland->GetGrassParameters(uiquad, ivert, pparam, 16);
                for (int i = 0; i < icount; ++i) {
                  BSFixedString grassName;
                  unsigned __int64 uitypekey;
                  BSInstanceTriShape *pshape = LoadGrassType(&pparam[i], igrassx, igrassy, uitypekey, grassName);
                  if (pshape) {
                    if (!pshape->IsQueued())
                      pshape->BeginQueue(NUM_FLOATS_PER_INSTANCE);
                    CellGrassData *pdata = arCell.GetGrassData(pshape);
                    if (!pdata) {
                      pdata = new CellGrassData;
                      pdata->SetTriShape(pshape);
                      pdata->uiGrassTypeKey = uitypekey;
                      pdata->GrassModelKey = grassName;
                      Append(*pgrassdata, pdata);
                    }
                    CreateGrassParams params;
                    params.iCellX = icellx;
                    params.iCellY = icelly;
                    params.uiQuad = uiquad;
                    params.pLand = pland;
                    params.pCenter = &centcoord;
                    params.pParam = &pparam[i];
                    params.pArea = &pparam[i].Area;
                    params.fWaterRange = 0.0f;
                    params.iWaterState = 8;
                    params.fWaterLevel = arCell.GetExteriorWaterHeight();
                    params.uiMinSlope = 0;
                    params.uiMaxSlope = 0;
                    params.iSeed = iseed;
                    TESGrass *pgrass = TESForm_GetFormByNumericID(pparam[i].iGrassID);
                    if (pgrass) {
                      unsigned short distance = pgrass->vtable->GetDistanceFromWaterLevel(pgrass);
                      const TESGrass::Virtuals *water = pgrass->vtable;
                      params.fWaterRange = static_cast<float>(distance);
                      int state = water->GetUnderwaterState(pgrass);
                      const TESGrass::Virtuals *slope = pgrass->vtable;
                      params.iWaterState = state;
                      params.uiMinSlope = slope->GetMinSlope(pgrass);
                      params.uiMaxSlope = pgrass->vtable->GetMaxSlope(pgrass);
                    }
                    unsigned uihandle = CreateGrass(params);
                    if (uihandle)
                      pshape->UpdateInstance(uihandle, pInstanceData);
                  }
                }
              }
            }
          }
          BSMultiStreamInstanceTriShape_bQueuedGroupAttach = bSavingData ? false : BSMultiStreamInstanceTriShape_bQueuedGroupAttach;
          for (unsigned i = 0; i < pgrassdata->size; ++i) {
            if (At(*pgrassdata, i)->pTriShape->IsQueued())
              At(*pgrassdata, i)->pTriShape->FlushQueue(At(*pgrassdata, i)->HandleA);
          }
        }
        if (bSavingData && pgrassdata->size > 0) {
          {
            char pfilename[260];
            TESWorldSpace *pworld = arCell.GetWorldSpace();
            BSsprintf_char_uint64(pfilename, sizeof(pfilename), "Grass\\%sx%04dy%04d.gid", pworld->GetFormEditorID(),
                          icellx, icelly);
            BSResource::LooseFileLocation location("data\\");
            location.DeleteFileA(pfilename);
            BSOStream os(pfilename, 0);
            if (os.traits.bValid) {
              os.Put<unsigned>(GetSize(*pgrassdata));
              for (unsigned i = 0; i < pgrassdata->size; ++i) {
                const char *pname = At(*pgrassdata, i)->GrassModelKey.QString() + 7;
                unsigned uimodelfilenamelen = static_cast<unsigned>(strlen(pname)) + 1;
                BSMultiStreamInstanceTriShape *pshape =
                    static_cast<BSMultiStreamInstanceTriShape *>(At(*pgrassdata, i)->pTriShape.operator->());
                BSShaderProperty *pproperty = pshape->spShaderProperty;
                os.traits.Write(&uimodelfilenamelen, 4);
                os.traits.Write(pname, uimodelfilenamelen);
                float fwaveperiod = pproperty->fWavePeriod;
                os.traits.Write(&fwaveperiod, 4);
                os.Put<unsigned>(static_cast<unsigned>(At(*pgrassdata, i)->uiGrassTypeKey));
                os.Put<bool>((pproperty->ulFlags & 0x100000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x80000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x40000000000ui64) > 0);
                os.Put<unsigned>(GetSize(At(*pgrassdata, i)->HandleA));
                for (unsigned j = 0; j < At(*pgrassdata, i)->HandleA.size; ++j)
                  pshape->SaveGroup(At(At(*pgrassdata, i)->HandleA, j), &os, NUM_FLOATS_PER_INSTANCE, false);
              }
            }
          }
          {
            char pfilename[260];
            TESWorldSpace *pworld = arCell.GetWorldSpace();
            BSsprintf_char_uint64(pfilename, sizeof(pfilename), "GrassConsole\\%sx%04dy%04d.gid",
                          pworld->GetFormEditorID(), icellx, icelly);
            BSResource::LooseFileLocation location("data\\");
            location.DeleteFileA(pfilename);
            BSOStream os(pfilename, 0);
            if (os.traits.bValid) {
              unsigned uiendiandata = pgrassdata->size;
              os.traits.Write(&uiendiandata, 4);
              for (unsigned i = 0; i < pgrassdata->size; ++i) {
                const char *pname = At(*pgrassdata, i)->GrassModelKey.QString() + 7;
                unsigned uimodelfilenamelen = static_cast<unsigned>(strlen(pname)) + 1;
                BSMultiStreamInstanceTriShape *pshape =
                    static_cast<BSMultiStreamInstanceTriShape *>(At(*pgrassdata, i)->pTriShape.operator->());
                BSShaderProperty *pproperty = pshape->spShaderProperty;
                uiendiandata = uimodelfilenamelen;
                os.traits.Write(&uiendiandata, 4);
                os.traits.Write(pname, uimodelfilenamelen);
                float fwaveperiod = pproperty->fWavePeriod;
                os.traits.Write(&fwaveperiod, 4);
                uiendiandata = static_cast<unsigned>(At(*pgrassdata, i)->uiGrassTypeKey);
                os.traits.Write(&uiendiandata, 4);
                os.Put<bool>((pproperty->ulFlags & 0x100000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x80000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x40000000000ui64) > 0);
                uiendiandata = At(*pgrassdata, i)->HandleA.size;
                os.traits.Write(&uiendiandata, 4);
                for (unsigned j = 0; j < At(*pgrassdata, i)->HandleA.size; ++j)
                  pshape->SaveGroup(At(At(*pgrassdata, i)->HandleA, j), &os, NUM_FLOATS_PER_INSTANCE, true);
              }
            }
          }
        }
      }
      BSAutoLock<BSSpinLock> taskLock(arCell.GrassTaskLock);
      arCell.SetAddGrassTask(0);
    }
  }
}
}   // namespace ns_BGSGrassManager_AddCellGrass
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD16")
#pragma pop_macro("VPAD2")
#pragma pop_macro("VPAD32")
#pragma pop_macro("VPAD4")
#pragma pop_macro("VPAD64")
#pragma pop_macro("VPAD8")

// @f4 0x1401915b0  shared/misc/BGSGrassManager.cpp:899
namespace ns_BGSGrassManager_RemoveCellGrass {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS;

static inline void freeGrassMemory(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
}

template <class T>
static __forceinline void eraseSwap(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned j) {
    unsigned remaining = array.size - j - 1;
    unsigned count = 1;
    if (remaining < count)
        count = remaining;
    static_cast<T *>(array.data)[j].~T();
    array.MoveItems(array.data, j, array.size - count, count, sizeof(T));
    --array.size;
}

struct CellGrassData {
    unsigned __int64 key;
    char instanceData[16];
    BSTArray<unsigned, BSTArrayHeapAllocator> handles;
};

extern BSTArray<CellGrassData *, BSTArrayHeapAllocator> *ExtraDataList_GetGrassHandleArray(ExtraDataList *, bool);
extern void ExtraDataList_ClearGrassHandleArray(ExtraDataList *);
// The per-cell record is destroyed before its storage is freed.
extern void CellGrassData_dtor(CellGrassData *);
extern void BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_BSTArray(BSTArray<unsigned, BSTArrayHeapAllocator> *apHandles);

class TESObjectCELL : public TESForm {
  public:
    char fullName[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

class NiAVObject : public NiRefObject {};
class BSInstanceTriShape : public NiAVObject {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
  public:
    char geometry[0x198];
    unsigned instanceCount;
    void removeHandle(unsigned handle) {
        struct Methods {
            void *geometryMethods[71];
            void (*removeHandle)(BSMultiStreamInstanceTriShape *, unsigned);
        };
        (*reinterpret_cast<Methods **>(this))->removeHandle(this, handle);
    }
};
extern void BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue(BSMultiStreamInstanceTriShape *);
struct ModelEntry;
struct GrassType {
    BSMultiStreamInstanceTriShape *shape;
    ModelEntry *modelEntry;
    ~GrassType();
    static void operator delete(void *p) { freeGrassMemory(p); }
};
class NiNode : public NiAVObject {
  public:
    void DetachChild(NiAVObject *child) {
        struct Methods {
            void *nodeMethods[61];
            void (*detach)(NiNode *, NiAVObject *);
        };
        (*reinterpret_cast<Methods **>(this))->detach(this, child);
    }
};

struct ModelEntryQueue {
    BSNonReentrantSpinLock Lock;
    ModelEntry *pHead, **ppTail;
};
// The queue and release action share the same model entry pointer.
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry *apEntry);
extern void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue *self, ModelEntry *apEntry);
struct ReleaseQueue {
    ModelEntryQueue buckets[512];
    volatile unsigned step;
    void Push(ModelEntry *entry, unsigned delay) {
        delay += step;
        BSResource_EntryQueue_Push_NiNode(&buckets[delay % 512], entry);
    }
};
struct ModelDatabase {
    char modelData[0x88700];
    ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);

inline GrassType::~GrassType() {
    ModelEntry *entry = modelEntry;
    if (entry) {
        ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
            db->queue.Push(entry, 511);
    }
}

struct GrassMap {
    struct Entry {
        unsigned __int64 key;
        GrassType *value;
        Entry *next;
    };
    void *allocator;
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *tableAllocator;
    Entry *entries;

    bool get(const unsigned __int64 &key, GrassType **out) const {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != 0;
        if (present && out)
            *out = found->value;
        return present;
    }
    __forceinline void remove(const unsigned __int64 &key, GrassType **out) {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        if (!entries)
            return;
        Entry *entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
        if (!entry->next)
            return;
        Entry *previous = 0;
        do {
            if (entry->key != key) {
                previous = entry;
                entry = entry->next;
            } else {
                if (out)
                    *out = entry->value;
                Entry *following = entry->next;
                if (following == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), following, sizeof(Entry));
                    following->next = 0;
                }
                ++freeCount;
                return;
            }
        } while (entry != sentinel);
    }
};

template <class T> struct QueueLockPolicy {
    static void Lock(T &lock) {
        struct SpinWait {
            unsigned spins;
            SpinWait() : spins(0) {}
            void wait() {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else
                    Sleep(1);
            }
        } spin;
        while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
            spin.wait();
        }
        _mm_mfence();
    }
    static void Unlock(T &lock) {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
    }
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};


class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
    bool bSavingData;
    GrassMap GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock, AttachQueueLock;
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;

  public:
    void RemoveCellGrass(TESObjectCELL &arCell);
};

// src: PC_PDB_2019 0x1401915b0
void BGSGrassManager::RemoveCellGrass(TESObjectCELL &arCell) {
    MemoryContext context(32);
    BSAutoLock<BSSpinLock> cellLock(arCell.GrassCreateLock);
    BSTArray<CellGrassData *, BSTArrayHeapAllocator> *records =
        ExtraDataList_GetGrassHandleArray(arCell.spExtraList.pPtr, false);
    if (records) {
        for (unsigned i = 0; i < records->size; ++i) {
            CellGrassData *record = static_cast<CellGrassData **>(records->data)[i];
            GrassType *ptype = 0;
            if (GrassTypeMap.get(record->key, &ptype)) {
                BSMultiStreamInstanceTriShape *shape = ptype->shape;
                if (shape) {
                    for (unsigned j = 0; j < record->handles.size; ++j)
                        shape->removeHandle(static_cast<unsigned *>(record->handles.data)[j]);
                    if (!shape->instanceCount) {
                        {
                            BSAutoLock<BSNonReentrantSpinLock, QueueLockPolicy> guard(
                                AttachQueueLock);
                            spGrassNode->DetachChild(shape);
                            for (unsigned j = 0; j < AttachQueue.size; ++j) {
                                if (static_cast<NiPointer<BSInstanceTriShape> *>(
                                        AttachQueue.data)[j] == shape) {
                                    eraseSwap(AttachQueue, j);
                                    --j; // Recheck the element moved in from the end.
                                }
                            }
                        }
                        BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue(shape);
                        GrassTypeMap.remove(record->key, &ptype);
                        delete ptype;
                    }
                }
            }
            BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_BSTArray(&record->handles);
            CellGrassData_dtor(record);
            freeGrassMemory(record);
        }
        ExtraDataList_ClearGrassHandleArray(arCell.spExtraList.pPtr);
    }
}
}   // namespace ns_BGSGrassManager_RemoveCellGrass

// @f4 0x140191b20  shared/misc/BGSGrassManager.cpp:987
namespace ns_BGSGrassManager_Clear {
extern __declspec(thread) int32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


void GrassType_scalar_deleting_dtor(GrassType* apGrassType, unsigned int auiFlags);

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitState);

public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    static void Free(void* apMemory)
    {
        GetSingleton()->Deallocate(apMemory, false);
    }
};

struct AllocationContextScope
{
    int32_t iOldContext;

    explicit AllocationContextScope(int32_t aiNewContext)
        : iOldContext(etMemContextS)
    {
        etMemContextS = aiNewContext;
    }

    ~AllocationContextScope()
    {
        etMemContextS = iOldContext;
    }
};

struct GrassTypeMapEntry
{
    uint64_t key;
    GrassType* value;
    GrassTypeMapEntry* pNext;
};

struct GrassTypeMapTable
{
    uint8_t pad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const GrassTypeMapEntry* pSentinel;
    uint64_t uiAllocatorPad;
    GrassTypeMapEntry* pEntries;
};

struct AttachQueueArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BGSGrassManager
{
public:
    void Clear();

    uint8_t bSingletonPad;
    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    AttachQueueArray AttachQueue;
    float fGrassRadius;
    NiNode* spGrassNode;
};

// src: PC_PDB_2019 0x140191b20
void BGSGrassManager::Clear()
{
    AllocationContextScope scope(0x20);

    spGrassNode->DetachAllChildren();

    GrassTypeMapEntry* pEntries = GrassTypeMap.pEntries;
    if (pEntries)
    {
        uint32_t uiRemaining = GrassTypeMap.uiSize;
        if (uiRemaining)
        {
            GrassTypeMapEntry* pEntry = pEntries;
            do
            {
                --uiRemaining;
                if (pEntry->pNext)
                {
                    GrassType* pGrass = pEntry->value;
                    if (pGrass)
                    {
                        GrassType_scalar_deleting_dtor(pGrass, 1);
                    }
                    pEntry->pNext = 0;
                }
                ++pEntry;
            } while (uiRemaining);
        }
        MemoryManager::Free(GrassTypeMap.pEntries);
        GrassTypeMap.pEntries = 0;
        GrassTypeMap.uiSize = 0;
    }
    else
    {
        GrassTypeMap.uiSize = 0;
    }

    GrassTypeMap.uiFreeCount = 0;
    GrassTypeMap.uiFreeOffset = 0;
}
}   // namespace ns_BGSGrassManager_Clear

// @f4 0x140191c10  shared/misc/BGSGrassManager.cpp:1171
namespace ns_BGSGrassManager_ProcessAttachQueue {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // Windows API




class BSMultiStreamInstanceTriShape {
public:
    static void ProcessGroupAttachQueue();
};


template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};

// src: PC_PDB_2019 class layouts BSTHashMap / BSTHashMapBase / BSTScatterTable / BSTScatterTableBase / BSTScatterTableKernel
// (empty traits, hash policy and allocator bases; the kernel's counters and the table pointer)
template <class K, class V> struct BSTScatterTableEntry;
struct BSTScatterTableTraitsBase {};          // src: reasoned (empty traits base)
struct BSTScatterTableDefaultHashPolicyBase {};   // src: reasoned (empty hash policy base)
struct BSTScatterTableHeapAllocatorBase {};   // src: reasoned (empty allocator base)
template <class K, class V>
struct BSTScatterTableKernel : BSTScatterTableTraitsBase, BSTScatterTableDefaultHashPolicyBase {
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    BSTScatterTableEntry<K, V>* pTerminator;    // 0x10
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V>, BSTScatterTableHeapAllocatorBase {
    BSTScatterTableEntry<K, V>* pTable;         // 0x20
};
struct BSTHashMapTraitsBase {};               // src: reasoned (empty traits base)
template <class K, class V>
struct BSTHashMap : BSTHashMapTraitsBase, BSTScatterTableBase<K, V> {};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void ProcessAttachQueue();

    bool bSavingData;                                 // 0x01
    BSTHashMap<unsigned __int64, GrassType*> GrassTypeMap;   // 0x08
    BSNonReentrantSpinLock GrassTypeMapLock;          // 0x38
    BSNonReentrantSpinLock AttachQueueLock;           // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;   // 0x40
    float fGrassRadius;                               // 0x58
    NiPointer<NiNode> spGrassNode;                    // 0x60
    int iGrassEvalRadius;                             // 0x68
    int iGrassEvalSquared;                            // 0x6c
    unsigned int uiEvalChunkRadius;                   // 0x70
    unsigned short* pInstanceData;                    // 0x78
    bool bEnabled;                                    // 0x80
};


// BSNonReentrantSpinLock::Lock (0x140004c90): spin with a Sleep(0) back-off, then Sleep(1).
// src: reasoned (body from the disassembly of 0x140004c90)
inline void BSNonReentrantSpinLock_Lock(BSNonReentrantSpinLock* apLock)
{
    unsigned int uiSpin = 0;   // src: reasoned
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&apLock->uiLock), 1, 0) != 0) {
        if (uiSpin < 10000) {
            ++uiSpin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}

// src: reasoned (the default policy calls the lock's own Lock and Unlock)
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) { BSNonReentrantSpinLock_Lock(&arLock); }
    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

// src: exe symbols (??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z)
enum MEM_CONTEXT {
    MC_GRASS = 0x20   // src: reasoned (the grass manager's context)
};

// Files the allocations of its scope under a memory context; restores the previous one at scope exit.
// src: exe symbols (AutoMemContext, constructor 0x1400078e0; body from its disassembly)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }
    MEM_CONTEXT eOldContext;   // src: reasoned
};

// A cursor over the queue's items, held in a one-member struct.  src: reasoned
// Q14: the cursor lives in a struct so its register is picked before the lock's, as in the game's code
struct QueueCursor {
    NiPointer<BSInstanceTriShape>* pItem;   // src: reasoned
};

// src: PC_PDB_2019 0x140191c10
void BGSGrassManager::ProcessAttachQueue()
{
    AutoMemContext kMemContext(MC_GRASS, true, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock> kLock(AttachQueueLock);
    for (unsigned int i = 0; i < AttachQueue.size; ++i)
        spGrassNode->AttachChild(static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data)[i], true);
    QueueCursor kItems = { static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data) };   // Q14: struct cursor (register order)
    if (kItems.pItem) {
        if (AttachQueue.size) {
            unsigned __int64 uiCount = AttachQueue.size;   // src: reasoned
            do {
                kItems.pItem->~NiPointer<BSInstanceTriShape>();
                ++kItems.pItem;
            } while (--uiCount);
        }
        AttachQueue.size = 0;
    }
    BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue();
}
}   // namespace ns_BGSGrassManager_ProcessAttachQueue

// @f4 0x1401931c0  shared/misc/BGSGrassManager.cpp:999
namespace ns_BGSGrassManagerDemandGrassModel {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve_Stream(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

struct ResourceEntry : EntryBase {
  ResourceEntry *pNext;
  NiPointer<NiNode> Data;
  unsigned UserFlags;
  ResourceEntry(const ID &arID) : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  // Construction is conditional on the allocator returning a nonnull address.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct Cache {
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count, ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
};
struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  explicit CursorInitializer(SDirectory2::Cursor *&c) : cursor(c) {}
  void operator()(ResourceEntry &entry) const { SDirectory2::BSResource_SDirectory2_Retrieve_Stream(*cursor, entry.pStream); }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_NiNode;
ResourceEntry **BSResource_REntryCache_Search_NiNode(Cache *, const ID &, const ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiNode(Cache *);

// The cache lookup takes a cursor capture by reference as its third argument.
// @f4-second-body 0x140193a50
ResourceEntry *BSResource_REntryCache_Acquire_lambda_94f3b8e4(Cache *cache, const ID &arID, const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiNode(cache, arID, &BSResource_REntryCache_deadbeef_NiNode);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiNode;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiNode(cache);
        Cache::insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots =
          static_cast<ResourceEntry **>(BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiNode)
          Cache::insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      Cache::insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}

enum ErrorCode { Success, NotExist, Busy = 6 };
struct EntryHandle {
  ResourceEntry *pEntry;
};

struct EntryDBBase {
  char storage[0x80];
  Cache cache;
};
struct EntryDB {
  char databaseState[0x100];
  EntryDBBase base;
};
} // namespace BSResource
using namespace BSResource;
using BSResource::SDirectory2::Cursor;
extern EntryDB *BSTSingletonSDMBase_pinstanceS_BSModelDB;
struct Reader {
  Cursor *pCursor;
  ~Reader();
};

struct ArgsType {
  int eLODFadeMult;
  unsigned uiLoadLevel;
  unsigned char flags;
};
extern ArgsType cellGrassArgs;
extern unsigned S22_BGSGrassManager;
extern void atexit_anonymous_namespace_BGSGrassManagerDemandGrassModel_cellGrassArgs();
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
namespace BSResource {
class IEntryDB {
public:
  static bool QCanRequestWait();
};
} // namespace BSResource
// AcquireIfExist receives the embedded cache and the resource ID.
extern ResourceEntry *BSResource_REntryCache_AcquireIfExist_NiNode(Cache *cache, const ID &id);
// GetReader returns a single cursor with ownership transferred to the caller.
extern Reader BSResource_SDirectory2_GetReader();
namespace BSResource {
namespace SDirectory2 {
bool Exists(Cursor &cursor, const ID &id);
}
} // namespace BSResource
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *cursor);
inline Reader::~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(pCursor); }
// The handle assignment and database methods receive the object first.
// RequestEntryAction writes its action through a 32-bit reference.
extern EntryHandle &BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(EntryHandle *self, ResourceEntry *entry);
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(EntryDBBase *self, ResourceEntry *entry, unsigned &action, unsigned priority);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BSModelDB(EntryDBBase *self, const char *name, ResourceEntry *entry, unsigned priority,
                               ArgsType &args);
extern ErrorCode BSResource_EntryDB_BSModelDB_DBTraits_WaitFor(EntryDB *db, EntryHandle &handle, bool flush, unsigned maxPriority);
extern ErrorCode BSResource_EntryDBBase_DemandEntry_BSModelDB(EntryDBBase *self, const char *name, ResourceEntry *entry, EntryHandle &handle,
                               ArgsType &args, bool search);

static __forceinline ResourceEntry *AcquireEntry(Cache &cache, const ID &id) {
  ResourceEntry *entry = BSResource_REntryCache_AcquireIfExist_NiNode(&cache, id);
  if (!entry) {
    Reader reader = BSResource_SDirectory2_GetReader();
    if (SDirectory2::Exists(*reader.pCursor, id)) {
      entry = BSResource_REntryCache_Acquire_lambda_94f3b8e4(&cache, id, CursorInitializer(reader.pCursor));
    }
  }
  return entry;
}

static __forceinline ErrorCode RequestModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&handle, 0);
    unsigned action = 0;
    ErrorCode code = BSResource_EntryDBBaseUtil_RequestEntryAction(db, entry, action, 1);
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&handle, entry);
    if (action == 1)
      code = BSResource_EntryDBBase_QueueToStreamer_BSModelDB(db, 0, entry, 1, cellGrassArgs);
    result = code;
    if (code == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
  }
  return result;
}

static __forceinline ErrorCode DemandModel(EntryDBBase *db, const ID &id, EntryHandle &handle) {
  ErrorCode result = NotExist;
  ResourceEntry *entry = AcquireEntry(db->cache, id);
  if (entry) {
    if (handle.pEntry == entry)
      BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&handle, 0);
    result = BSResource_EntryDBBase_DemandEntry_BSModelDB(db, 0, entry, handle, cellGrassArgs, false);
  }
  return result;
}

// Request the model and wait when allowed, otherwise load it synchronously.
ErrorCode BGSGrassManagerDemandGrassModel(const ID &arID, EntryHandle &arHandle) {
  if (!(S22_BGSGrassManager & 1)) {
    S22_BGSGrassManager |= 1;
    cellGrassArgs.eLODFadeMult = LOD_MULT_NONE;
    cellGrassArgs.uiLoadLevel = 3;
    cellGrassArgs.flags = (cellGrassArgs.flags & 0xe0) | 0x20;
    atexit(atexit_anonymous_namespace_BGSGrassManagerDemandGrassModel_cellGrassArgs);
  }
  ErrorCode result;
  if (IEntryDB::QCanRequestWait()) {
    result = RequestModel(&BSTSingletonSDMBase_pinstanceS_BSModelDB->base, arID, arHandle);
    if (result == Busy)
      result = BSResource_EntryDB_BSModelDB_DBTraits_WaitFor(BSTSingletonSDMBase_pinstanceS_BSModelDB, arHandle, false, 7);
  } else {
    result = DemandModel(&BSTSingletonSDMBase_pinstanceS_BSModelDB->base, arID, arHandle);
  }
  return result;
}
}   // namespace ns_BGSGrassManagerDemandGrassModel

// @f4 0x1401961c0  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool {

class NiNode;


namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(ModelEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t pad0[0x88600];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<ModelEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BSModelDB;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8 for N=2, 0xB0 for N=1)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x1401961c0
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2> ModelCollection;
template void ModelCollection::Add(ModelCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool

// @f4 0x140196e80  bsresource/BSResourceEntryDB.h:768
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB {

class NiNode;
namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            uint32_t uiUnk00;
            uint32_t uiUnk04;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
            ArgsType() : uiUnk00(0), uiUnk04(0) {
                bUnk0 = 1;
                bUnk1 = 0;
                bUnk2 = 1;
                bUnk3 = 1;
                bUnk4 = 0;
                bUnk5 = 1;
            }
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelTraits::CArgs> ModelEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> {
    public:
        uint8_t unk000[0x88500];
        ModelEntry* PopMatchingEntry(const ModelEntry* apEntry, ModelTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<ModelTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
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
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<ModelEntry, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    protected:
        void ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(ModelEntry* apEntry, const ModelTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x140196e80
void BSResource::EntryDBBase<ModelTraits>::ForceLoadEntry(ModelEntry* apEntry, IEntryDB& arIEntryDB) {
    ModelTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 511;
        ReleaseQueue.aQueues[ruiPrev & 511].Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSModelDB_NiPointer_NiNode_IEntryDB

// @f4 0x140197ac0  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSModelDB {

// The record the caller names the entry with: the form's own identity, and one bit per part of
// it the search should honour.
struct ArgsType
{
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
};

// What the extra-data searches take: that identity with the interned name built in the inline
// storage at +0x10, which the searches read through the pointer they are handed.
class ExtraKey
{
public:
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
    uint64_t name;
};


// The owner being searched; its extra-data list sits at +0x100.
class Owner
{
public:
    char unknown00[0x100];
    ExtraDataList extraDataList;
};

// The other half of the key: whatever the caller's record belongs to.
class OwnerKey
{
public:
    char unknown00[0xc];
    uint32_t kindFlags;
};

extern bool BSResource_Streamer_Request_NiNode(ExtraDataList* extraDataList, OwnerKey* key, uint32_t count, ExtraKey* search);
extern bool BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB(Owner* owner, uint32_t index, bool first);
extern void BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(Owner* owner, OwnerKey* key, ExtraKey* search, bool notify);

// BSResource_EntryDBBase_QueueToStreamer_BSModelDB  // src: unknown
int BSResource_EntryDBBase_QueueToStreamer_BSModelDB(Owner* owner, const char* apNameText, OwnerKey* apEntry, uint32_t aPriority, const ArgsType* arUserArgs)
{
    uint64_t nameStorage;
    ExtraKey cargs;
    ExtraKey* search = &cargs;

    BSFixedString* interned = new (&nameStorage) BSFixedString(apNameText);

    search->formId = arUserArgs->formId;
    search->fileId = arUserArgs->fileId;
    search->formIdGiven = arUserArgs->formIdGiven;
    search->fileIdGiven = arUserArgs->fileIdGiven;
    search->nameGiven = arUserArgs->nameGiven;
    search->ownerGiven = arUserArgs->ownerGiven;
    search->countGiven = arUserArgs->countGiven;
    search->kindGiven = arUserArgs->kindGiven;

    new (&search->name) BSFixedString(*interned);
    ((BSFixedString*)&nameStorage)->~BSFixedString();

    uint32_t index = aPriority != 0 ? aPriority - 1 : 0;
    int result = 6;
    if (!BSResource_Streamer_Request_NiNode(&owner->extraDataList, apEntry, aPriority, search)) {
        while (BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB(owner, index, true)) {
            if (!BSResource_Streamer_Request_NiNode(&owner->extraDataList, apEntry, aPriority, search)) {
                continue;
            }
            goto found;
        }

        BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(owner, apEntry, search, false);
        result = (apEntry->kindFlags & 0x70000000) != 0x30000000;
    }

found:
    ((BSFixedString*)&search->name)->~BSFixedString();
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSModelDB

// @f4 0x140198420  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_NiNode {
namespace BSStringPool { class Entry; }

class NiNode;

namespace BSModelDB {
    struct DBTraits {
        // Layout unknown; only the 16-byte size is used here (the copy is out of line).
        struct ArgsType {
            unsigned long long auiUnknown[2];   // meaning unknown
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs(const CArgs& arOther);

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > ModelTraits;

    template<class Value>
    class Entry<Value, ModelTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<NiPointer<NiNode>, ModelTraits::CArgs>, EntryDB<BSModelDB::DBTraits> > ModelHandle;

    template<>
    class __declspec(align(128)) Streamer<ModelHandle, 4096> {
    public:
        typedef StreamerTraits<ModelHandle, 4096>::StreamRequest StreamRequest;
        typedef ModelTraits::CArgs CArgs;

        bool Request(Entry<NiPointer<NiNode>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[8192];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 4096, 0> Queue;
        CArgs CArgsA[4096];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };
}

// src: PC_PDB_2019 0x140198420
bool BSResource::Streamer<BSResource::ModelHandle, 4096>::Request(Entry<NiPointer<NiNode>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_NiNode

// @f4 0x1429ae3e0  shared/misc/BGSGrassManager.cpp:61
namespace ns_init_bAllowCreateGrass {
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
}   // namespace ns_init_bAllowCreateGrass

// @f4 0x1429ae440  shared/misc/BGSGrassManager.cpp:62
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);

// @f4 0x1429ae4a0  shared/misc/BGSGrassManager.cpp:46
namespace ns_init_bDrawShaderGrass {
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
}   // namespace ns_init_bDrawShaderGrass

// @f4 0x1429ae500  shared/misc/BGSGrassManager.cpp:60
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);

// @f4 0x1429ae560  shared/misc/BGSGrassManager.cpp:55
namespace ns_init_bGrassPointLighting {
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
}   // namespace ns_init_bGrassPointLighting

// @f4 0x1429ae5c0  shared/misc/BGSGrassManager.cpp:49
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);

// @f4 0x1429ae630  shared/misc/BGSGrassManager.cpp:50
namespace ns_init_fGrassFadeRange {
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
}   // namespace ns_init_fGrassFadeRange

// @f4 0x1429ae6a0  shared/misc/BGSGrassManager.cpp:48
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);

// @f4 0x1429ae710  shared/misc/BGSGrassManager.cpp:47
namespace ns_init_fGrassMinStartFadeDistance {
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
}   // namespace ns_init_fGrassMinStartFadeDistance

// @f4 0x1429ae800  shared/misc/BGSGrassManager.cpp:57
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);

// @f4 0x1429ae870  shared/misc/BGSGrassManager.cpp:58
namespace ns_init_fGrassWindMagnitudeMin {
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
}   // namespace ns_init_fGrassWindMagnitudeMin

// @f4 0x1429ae8e0  shared/misc/BGSGrassManager.cpp:59
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);

// @f4 0x1429ae940  shared/misc/BGSGrassManager.cpp:56
namespace ns_init_iMinGrassSize {
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
}   // namespace ns_init_iMinGrassSize

// @f4 0x142b58fd0
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);

// @f4 0x142b59010
namespace ns_atexit_bAllowLoadGrass {
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);
}   // namespace ns_atexit_bAllowLoadGrass

// @f4 0x142b59050
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);

// @f4 0x142b59090
namespace ns_atexit_bGenerateGrassDataFiles {
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
}   // namespace ns_atexit_bGenerateGrassDataFiles

// @f4 0x142b590d0
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);

// @f4 0x142b59120
namespace ns_atexit_fGrassDefaultStartFadeDistance {
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
}   // namespace ns_atexit_fGrassDefaultStartFadeDistance

// @f4 0x142b59160
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);

// @f4 0x142b591a0
namespace ns_atexit_fGrassMaxStartFadeDistance {
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
}   // namespace ns_atexit_fGrassMaxStartFadeDistance

// @f4 0x142b591e0
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);

// @f4 0x142b59260
namespace ns_atexit_fGrassWindMagnitudeMax {
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
}   // namespace ns_atexit_fGrassWindMagnitudeMax

// @f4 0x142b592a0
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);

// @f4 0x142b592e0
namespace ns_atexit_iGrassCellRadiusINI {
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
}   // namespace ns_atexit_iGrassCellRadiusINI

// @f4 0x142b59320
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
