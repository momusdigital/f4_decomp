// Functions of shared/ai/Package in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/TESPackageData.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/TESConditionItem.h"
#include "types/TESCombatStyle.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSIdleCollection.h"

// @f4 0x140717de0  shared/ai/Package.cpp:2878
namespace ns_TESPackage_SetNeverRun {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vf05();
    virtual void vf06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefHandle();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;
};

// src: symbol map (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t aiFormID);
};
// src: reasoned name (the data handler singleton)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    void SetNeverRun(TESObjectREFR* pref, bool abVal);

    uint32_t iPackFlags;                // 20
    uint8_t pad24[0x40 - 0x24];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x140717de0
void TESPackage::SetNeverRun(TESObjectREFR* pref, bool abVal)
{
    if (pPackTarg && GetRefFromHandle(pPackTarg->GetTargReference()) == pref) {
        if (abVal) {
            iPackFlags |= 0x8000;
            if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID))
                AddChange(0x80000000);
        } else {
            iPackFlags &= ~0x8000;
            if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID))
                RemoveChange(0x80000000);
        }
    }
}
}   // namespace ns_TESPackage_SetNeverRun

// @f4 0x140718a60  shared/ai/Package.cpp:1776
namespace ns_TESPackage_SetPackageTarget {
class MemoryManager
{
public:
	void* Allocate(size_t aSize, uint32_t aAlignment, bool abAligned);
	void Deallocate(void* apMemory, bool abAligned);

	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class TESForm;
class TESPackageData;
class PackageLocation;

class PackageTarget
{
public:
	PackageTarget();
	~PackageTarget();

	void Copy(PackageTarget* apOther);

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	uint8_t eTargType;
	TESForm* pObject;
	int32_t iValue;
};

struct PACKAGE_DATA
{
	uint32_t iPackFlags;
	uint8_t cPackType;
	uint8_t cInterruptOverrideType;
	uint8_t cMaxSpeed;
	uint8_t pad07;
	uint16_t sFOFlags;
	uint16_t sTypeFlags;
	uint32_t pad0C;
};

class TESFileArray;
class TESForm
{
public:
	const void* const* vtable;
	TESFileArray* pSourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	uint8_t pad1B;
	uint32_t pad1C;
};

class TESPackage : public TESForm
{
public:
	void SetPackageTarget(PackageTarget* apPackTarg);

	PACKAGE_DATA PackData;
	TESPackageData* pPackData;
	PackageLocation* pPackLoc;
	PackageTarget* pPackTarg;
};

// src: PC_PDB_2019 0x140718a60
void TESPackage::SetPackageTarget(PackageTarget* apPackTarg)
{
	if (apPackTarg)
	{
		if (!pPackTarg)
			pPackTarg = new PackageTarget;
		pPackTarg->Copy(apPackTarg);
	}
	else
	{
		delete pPackTarg;
		pPackTarg = 0;
	}
}
}   // namespace ns_TESPackage_SetPackageTarget

// @f4 0x140719180  shared/ai/Package.cpp:2188
#pragma push_macro("HEAP_DELETE")
#pragma push_macro("HEAP_NEW")
namespace ns_TESPackage_Load {
enum CHUNK_ID {
  CHUNK_PLD2 = 0x32444c50,
  CHUNK_PTD2 = 0x32445450,
  CHUNK_PKE2 = 0x32454b50,
  CHUNK_PKW3 = 0x33574b50,
  CHUNK_PT2A = 0x41325450,
  CHUNK_POBA = 0x41424f50,
  CHUNK_POCA = 0x41434f50,
  CHUNK_CTDA = 0x41445443,
  CHUNK_PTDA = 0x41445450,
  CHUNK_POEA = 0x41454f50,
  CHUNK_IDLA = 0x414c4449,
  CHUNK_IDLB = 0x424c4449,
  CHUNK_IDLC = 0x434c4449,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_PKDD = 0x44444b50,
  CHUNK_PKFD = 0x44464b50,
  CHUNK_EDID = 0x44494445,
  CHUNK_OBND = 0x444e424f,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_IDLF = 0x464c4449,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_CNAM = 0x4d414e43,
  CHUNK_QNAM = 0x4d414e51,
  CHUNK_IDLN = 0x4e4c4449,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_STCP = 0x50435453,
  CHUNK_PKDT = 0x54444b50,
  CHUNK_PLDT = 0x54444c50,
  CHUNK_PSDT = 0x54445350,
  CHUNK_PTDT = 0x54445450,
  CHUNK_OBLT = 0x544c424f,
  CHUNK_IDLT = 0x544c4449,
  CHUNK_PKPT = 0x54504b50,
  CHUNK_PKCU = 0x55434b50,
};
enum ENUM_FORM_ID : unsigned char { kPackage = 0x52 };
enum PTYPE : int {};

extern __declspec(thread) unsigned etMemContextS; // thread memory context
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

// The engine's two allocation forms, as the listing shows them: classes with the heap macro allocate inline through
// the memory manager, the others go through the global operator new (0x1400030d0).
#define HEAP_NEW void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
#define HEAP_DELETE void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

class TESFile {
public:
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
  char pad0[0x2b0];
  unsigned short usFormVersion;
  char pad2b2[6];
  unsigned uiChunkSize;
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
} // namespace Template
} // namespace BGSMod

class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual bool Load(TESFile *apFile);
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
  virtual void LoadBoundObjectData(TESFile *apFile);
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform(TESFile *apFile);
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual bool SetFormEditorID(const char *apEditorID);
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x18];
  void LoadForm(TESFile *apFile);
  void LoadVMData(TESFile *apFile) const;
  void LoadSoundTagComponent(TESFile *apFile);
};
class TESCondition {
public:
  TESConditionItem* pHead;
  void Load(TESFile *apFile);
};
class BGSIdleCollection {
public:
  HEAP_NEW
  BGSIdleCollection();
  void Load(TESFile *apFile);
  char state[0x20];
};
class PackageEventAction {
public:
  void Load(TESFile *apFile);
  char state[0x18];
};

// The chunk-file records are byte-packed: they are read straight from the plugin file.
#pragma pack(push, 1)
struct PACK_LOC_FILE {
  int eLocType;
  unsigned int uiLocData;
  int iRad;
  unsigned int uiCollectionIndex;
};
struct PACK_TARG_FILE {
  int eTargType;
  unsigned int uiTargData;
  int iValue;
  float fRadius;
};
struct PACK_TARG_FILE_ALT {
  int eTargType;
  unsigned int uiTargData;
  int iValue;
};
struct PACK_USE_WEAPON_DATA_PKW3 {
  int data[6];
};
struct PACK_DIALOGUE_DATA {
  int data[6];
};
#pragma pack(pop)
struct PACK_SCHED_DATA {
  char cMonth;
  char rest[11];
};
struct PACK_ESCORT_DATA {
  int data;
};
struct PACK_FOLLOW_DATA {
  int data;
};
struct PACK_PATROL_DATA {
  short data;
};
struct PACK_CUSTOM_DATA {
  int data[3];
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType;
  unsigned char cInterruptOverrideType;
  unsigned char cPreferredSpeed;
  unsigned short iInterruptFlags;
  unsigned short iPad;
};
struct PACKAGE_DATA_OLD {
  unsigned iPackFlags;
  char cPackType;
  unsigned char cInterruptOverrideType;
  unsigned short iInterruptFlags;
  unsigned short iPad;
};

class PackageLocation {
public:
  PackageLocation(PACK_LOC_FILE *apData);
  virtual ~PackageLocation();
  char state[0x18];
};
class PackageTarget {
public:
  HEAP_DELETE
  PackageTarget(PACK_TARG_FILE *apData);
  PackageTarget(PACK_TARG_FILE_ALT *apData);
  ~PackageTarget();
  char state[0x18];
};
class PackageSchedule {
public:
  PackageSchedule(PACK_SCHED_DATA *apData);
  ~PackageSchedule();
  void Copy(PackageSchedule *apCopy);
  char state[0xc];
};
class TESAmbushPackageData : public TESPackageData { // the stand-in for the type-15/16/28 data: target and two locations
public:
  PackageTarget *pTarget;
  PackageLocation *pLocation;
  PackageLocation *pSecondLocation;
};
class TESUseWeaponPackageData : public TESPackageData {
public:
  TESUseWeaponPackageData(PACK_USE_WEAPON_DATA_PKW3 aData);
  char state[0x30];
};
class TESEscortPackageData : public TESPackageData {
public:
  TESEscortPackageData(PACK_ESCORT_DATA &arData);
  char state[0x10];
};
class TESFollowPackageData : public TESPackageData {
public:
  TESFollowPackageData(PACK_FOLLOW_DATA aData);
  char state[0x10];
};
class TESDialoguePackageData : public TESPackageData {
public:
  HEAP_NEW
  TESDialoguePackageData(PACK_DIALOGUE_DATA aData);
  char state[0x28];
};
class TESPatrolPackageData : public TESPackageData {
public:
  HEAP_NEW
  TESPatrolPackageData(PACK_PATROL_DATA aData);
  char state[0x8];
};
class TESCustomPackageData : public TESPackageData {
public:
  TESCustomPackageData(TESFile *apFile, PACK_CUSTOM_DATA aData);
  char state[0x38];
};
class TESQuest;

class TESPackage : public TESForm {
public:
  PACKAGE_DATA PackData;
  TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  PackageTarget *pPackTarg;
  BGSIdleCollection *pIdleCollection;
  PackageSchedule packSched;
  TESCondition packConditions;
  TESCombatStyle *pCombatStyle;
  TESQuest *pOwnerQuest;
  PackageEventAction OnBegin;
  PackageEventAction OnEnd;
  PackageEventAction OnChange;
  int ePROCEDURE_TYPE;
  unsigned int uiRefCount;

  virtual bool Load(TESFile *apFile);
  void SetPackType(PTYPE aeType);
  void SetPackageLocation(const PackageLocation *apPackLoc);
  void SetPackageSecondLocation(PackageLocation *apPackLoc);
  void SetPackageTarget(PackageTarget *apPackTarg);
};

// src: PC_PDB_2019 0x140719180
bool TESPackage::Load(TESFile *apFile) {
  if (apFile->GetTESForm() != kPackage)
    return false;
  LoadForm(apFile);
  for (;;) {
    switch (static_cast<int>(apFile->GetTESChunk())) {
    case CHUNK_EDID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer buffer(apFile->uiChunkSize, 8);
      char *pBuffer = static_cast<char *>(buffer.pPtr);
      apFile->GetChunkData(pBuffer, apFile->uiChunkSize);
      SetFormEditorID(pBuffer);
      break;
    }
    case CHUNK_OBND:
      LoadBoundObjectData(apFile);
      break;
    case CHUNK_PTRN:
      LoadPreviewTransform(apFile);
      break;
    case CHUNK_STCP:
      LoadSoundTagComponent(apFile);
      break;
    case CHUNK_OBTE:
    case CHUNK_OBML:
    case CHUNK_OBLT: {
      BGSMod::Template::Items *pItems = GetObjectTemplate();
      if (pItems)
        pItems->Load(apFile);
      break;
    }
    case CHUNK_VMAD:
      LoadVMData(apFile);
      break;
    case CHUNK_PKDT:
      if (apFile->usFormVersion < 0x15) {
        PACKAGE_DATA_OLD oldData = {};
        apFile->GetChunkData(&oldData, sizeof(oldData));
        PackData.cInterruptOverrideType = oldData.cInterruptOverrideType;
        PackData.cPackType = oldData.cPackType;
        PackData.cPreferredSpeed = 2;
        PackData.iInterruptFlags = oldData.iInterruptFlags;
        PackData.iPad = oldData.iPad;
        PackData.iPackFlags = oldData.iPackFlags;
      } else {
        memset(&PackData, 0, sizeof(PackData));
        apFile->GetChunkData(&PackData, sizeof(PackData));
      }
      SetPackType(static_cast<PTYPE>(PackData.cPackType));
      break;
    case CHUNK_PLDT: {
      PACK_LOC_FILE PLData;
      memset(&PLData, 0, sizeof(PLData));
      apFile->GetChunkData(&PLData, sizeof(PLData));
      PackageLocation packLocation(&PLData);
      SetPackageLocation(&packLocation);
      break;
    }
    case CHUNK_PLD2: {
      PACK_LOC_FILE PLData;
      memset(&PLData, 0, sizeof(PLData));
      apFile->GetChunkData(&PLData, sizeof(PLData));
      switch (PackData.cPackType) {
      case 16: {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        pData->pLocation = new PackageLocation(&PLData);
        break;
      }
      case 15:
      case 28: {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        pData->pSecondLocation = new PackageLocation(&PLData);
        break;
      }
      default: {
        PackageLocation loc(&PLData);
        SetPackageSecondLocation(&loc);
        break;
      }
      }
      break;
    }
    case CHUNK_PKW3: {
      PACK_USE_WEAPON_DATA_PKW3 useWeaponData;
      memset(&useWeaponData, 0, sizeof(useWeaponData));
      apFile->GetChunkData(&useWeaponData, sizeof(useWeaponData));
      delete pPackData;
      pPackData = new TESUseWeaponPackageData(useWeaponData);
      break;
    }
    case CHUNK_PKE2: {
      PACK_ESCORT_DATA PEData = {};
      apFile->GetChunkData(&PEData, sizeof(PEData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESEscortPackageData(PEData);
      break;
    }
    case CHUNK_PKFD: {
      PACK_FOLLOW_DATA PEData = {};
      apFile->GetChunkData(&PEData, sizeof(PEData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESFollowPackageData(PEData);
      break;
    }
    case CHUNK_PKPT: {
      PACK_PATROL_DATA patrolData = {};
      apFile->GetChunkData(&patrolData, sizeof(patrolData));
      delete pPackData;
      pPackData = new TESPatrolPackageData(patrolData);
      break;
    }
    case CHUNK_PKCU: {
      PACK_CUSTOM_DATA PCData = {};
      apFile->GetChunkData(&PCData, sizeof(PCData));
      apFile->NextChunk();
      delete pPackData;
      pPackData = 0;
      pPackData = new TESCustomPackageData(apFile, PCData);
      continue;
    }
    case CHUNK_PKDD: {
      PACK_DIALOGUE_DATA PCData;
      memset(&PCData, 0, sizeof(PCData));
      apFile->GetChunkData(&PCData, sizeof(PCData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESDialoguePackageData(PCData);
      break;
    }
    case CHUNK_PTDA: {
      PACK_TARG_FILE_ALT PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      PackageTarget packTarget(&PTData);
      SetPackageTarget(&packTarget);
      break;
    }
    case CHUNK_PTDT: {
      PACK_TARG_FILE PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      PackageTarget packTarget(&PTData);
      SetPackageTarget(&packTarget);
      break;
    }
    case CHUNK_PTD2: {
      PACK_TARG_FILE PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      if (PackData.cPackType == 16) {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        delete pData->pTarget;
        pData->pTarget = new PackageTarget(&PTData);
      }
      break;
    }
    case CHUNK_PT2A: {
      PACK_TARG_FILE_ALT PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      if (PackData.cPackType == 16) {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        delete pData->pTarget;
        pData->pTarget = new PackageTarget(&PTData);
      }
      break;
    }
    case CHUNK_PSDT: {
      PACK_SCHED_DATA PSData = {};
      apFile->GetChunkData(&PSData, sizeof(PSData));
      if (apFile->usFormVersion < 0x7a)
        ++PSData.cMonth;
      PackageSchedule packSchedule(&PSData);
      packSched.Copy(&packSchedule);
      break;
    }
    case CHUNK_CTDA:
      packConditions.Load(apFile);
      break;
    case CHUNK_IDLF:
    case CHUNK_IDLA:
    case CHUNK_IDLB:
    case CHUNK_IDLC:
    case CHUNK_IDLT:
    case CHUNK_IDLN:
      if (!pIdleCollection)
        pIdleCollection = new BGSIdleCollection();
      pIdleCollection->Load(apFile);
      break;
    case CHUNK_CNAM: {
      unsigned int uitempInt = 0;
      apFile->GetChunkData(&uitempInt, 4);
      pCombatStyle = reinterpret_cast<TESCombatStyle *>(static_cast<unsigned __int64>(uitempInt));
      break;
    }
    case CHUNK_QNAM: {
      unsigned int uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<unsigned __int64>(uitempint));
      break;
    }
    case CHUNK_POBA:
      apFile->NextChunk();
      OnBegin.Load(apFile);
      break;
    case CHUNK_POEA:
      apFile->NextChunk();
      OnEnd.Load(apFile);
      break;
    case CHUNK_POCA:
      apFile->NextChunk();
      OnChange.Load(apFile);
      break;
    }
    if (!apFile->NextChunk())
      break;
  }
  return true;
}
}   // namespace ns_TESPackage_Load
#pragma pop_macro("HEAP_DELETE")
#pragma pop_macro("HEAP_NEW")

// @f4 0x14071a150  shared/ai/Package.cpp:6146
namespace ns_TESPackage_GetLocationWorld {
class TESWorldSpace;
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESPackage;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference, as IncRefCount does on the engine's other counted classes)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28, the cell flags at 40 and the worldspace at c8)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    // src: reasoned name (the worldspace an exterior cell belongs to; an interior cell has none. The game also
    // has this getter out of line, as TESObjectCELL::GetWorldSpace at 0x140008880)
    TESWorldSpace* GetExteriorWorldSpace() const
    {
        if (IsInterior())
            return 0;
        return worldSpace;
    }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t sCellGameFlags;             // 42
    uint32_t unk44;             // 44
    uint64_t spExtraList_pPtr;             // 48
    uint64_t pCellDataInterior;             // 50
    uint64_t pCellLand;             // 58
    uint64_t unk60;             // 60
    uint64_t pNavMeshes;             // 68
    uint64_t ReferencesA_pBuffer;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t spAutoWater_pPtr;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t WaterSet_pTerminator;             // a8
    uint64_t unkb0;             // b0
    uint64_t WaterSet_pTable;             // b8
    uint64_t unkc0;             // c0
    TESWorldSpace* worldSpace;  // c8
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning_2();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    TESWorldSpace* GetEditorLocationWorld();          // src: PC_PDB_2019 0x140d75470
    TESObjectCELL* GetEditorLocationInteriorCell();   // src: PC_PDB_2019 0x140d75490

    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t pSinksA_pBuffer;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t pPendingRegistersA_pBuffer;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added, or adds one of its own to an object handed
// over as a plain pointer, and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* PackageLocation_GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackageData;
class TESPackage : public TESForm
{
public:
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071aa30

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members)
    TESPackageData* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
};

// src: reasoned name (0x140482e10: the form kept as the reference's package start location when that form is a
// worldspace, form type 74; null otherwise)
void* GetTypedExtraForm74(const void* apRef);

// src: PC_PDB_2019 0x14071a150
TESWorldSpace* TESPackage::GetLocationWorld(Actor* apActor)
{
    PackageLocation* pLocation = pPackLoc;
    TESWorldSpace* pWorld = 0;
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a location, or near the package start: the worldspace kept as the actor's package start
        // location, else the worldspace the actor is in.
        if (apActor) {
            pWorld = static_cast<TESWorldSpace*>(GetTypedExtraForm74(apActor));
            if (!pWorld)
                pWorld = apActor->GetWorldSpace();
        }
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 8 bytes shorter.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL:
            // The location's object is the cell.
            // Q14: this case returns at once; assigning to pWorld and leaving the switch like the other cases
            // compiles to different code, 4 bytes longer (the interior test and the worldspace load that the two
            // cell cases share then stand in this case, not in the editor location cell case).
            if (pLocation->PackageLocation_GetLocCell())
                return static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell())->GetExteriorWorldSpace();
            break;
        case PACK_LOC_NEAR_REFERENCE:
            // The worldspace of the location's reference.
            if (pLocation->GetLocReference())
                pWorld = pLocation->GetLocReference()->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The worldspace of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                pWorld = apActor->GetLinkedRef(0)->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
            // The worldspace that is the actor's editor location.
            if (apActor)
                pWorld = apActor->GetEditorLocationWorld();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The worldspace of the cell that is the actor's editor location.
            if (apActor) {
                TESObjectCELL* pCell = apActor->GetEditorLocationInteriorCell();
                if (pCell)
                    pWorld = pCell->GetExteriorWorldSpace();
            }
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            // While the actor runs this package: the worldspace of the object its process picked as the
            // location, else the worldspace the actor is in.
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning_2() == this) {
                // Q14: the looked-up pointer is copied into a second holder that owns the release; a single
                // holder with a destructor, filled by the lookup, is read back from the stack after the calls and
                // compiles to different code, 36 bytes shorter.
                BSScopedHandleRef<TESObjectREFR> spref(
                    LookupRefByHandle(apActor->pCurrentProcess->GetGenericLocation()));
                if (spref)
                    pWorld = spref->GetWorldSpace();
                else
                    pWorld = apActor->GetWorldSpace();
            }
            break;
        case PACK_LOC_ALIAS_REFERENCE:
        case PACK_LOC_ALIAS_LOCATION:
        case PACK_LOC_ALIAS_REF_COLLECTION: {
            // The worldspace of the package's location reference, which is held counted meanwhile, else the
            // worldspace the actor is in.
            BSScopedHandleRef<TESObjectREFR> spref(GetLocationReference(apActor));
            if (spref)
                pWorld = spref->GetWorldSpace();
            else
                pWorld = apActor->GetWorldSpace();
            break;
        }
        }
    }
    return pWorld;
}
}   // namespace ns_TESPackage_GetLocationWorld

// @f4 0x14071ac90  shared/ai/Package.cpp:5732
namespace ns_TESPackage_GetSecondLocationWorld {
class TESWorldSpace;
class TESPackage;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28, the cell flags at 40 and the worldspace at c8)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    // src: reasoned name (the worldspace an exterior cell belongs to; an interior cell has none. The game also
    // has this getter out of line, as TESObjectCELL::GetWorldSpace at 0x140008880)
    TESWorldSpace* GetExteriorWorldSpace() const
    {
        if (IsInterior())
            return 0;
        return worldSpace;
    }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t sCellGameFlags;             // 42
    uint32_t unk44;             // 44
    uint64_t spExtraList_pPtr;             // 48
    uint64_t pCellDataInterior;             // 50
    uint64_t pCellLand;             // 58
    uint64_t unk60;             // 60
    uint64_t pNavMeshes;             // 68
    uint64_t ReferencesA_pBuffer;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t spAutoWater_pPtr;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t WaterSet_pTerminator;             // a8
    uint64_t unkb0;             // b0
    uint64_t WaterSet_pTable;             // b8
    uint64_t unkc0;             // c0
    TESWorldSpace* worldSpace;  // c8
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;   // src: PC_PDB_2019 0x140e2b8e0
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* AIProcess_GetPackageThatIsRunning_2();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    TESWorldSpace* GetEditorLocationWorld();          // src: PC_PDB_2019 0x140d75470
    TESObjectCELL* GetEditorLocationInteriorCell();   // src: PC_PDB_2019 0x140d75490

    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t pSinksA_pBuffer;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t pPendingRegistersA_pBuffer;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);         // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (the same lookup for a handle that is stored in an object and so is not const)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* PackageLocation_GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0; 0xc8 bytes)
class TESPackageData;
class PackageTarget;
class TESConditionItem;
class TESCombatStyle;
class TESQuest;
class TESPackage : public TESForm
{
public:
    TESWorldSpace* GetSecondLocationWorld(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();   // src: PC_PDB_2019 0x140717ee0

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    // src: modding-community layout (the package flags at 20 and the package type at 24)
    uint32_t packFlags;             // 20
    uint8_t packType;               // 24
    uint8_t PackData_cInterruptOverrideType;                  // 25
    uint16_t unk26;                 // 26
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members; the member structures are written as plain words)
    TESPackageData* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
    PackageTarget* pPackTarg;                // 40  PackageTarget
    BGSIdleCollection* pIdleCollection;          // 48  BGSIdleCollection
    uint64_t packSched;             // 50  PackageSchedule, 50 to 60
    uint64_t unk58;                 // 58
    TESConditionItem* packConditions;           // 60  TESCondition
    TESCombatStyle* pCombatStyle;             // 68  TESCombatStyle
    TESQuest* pOwnerQuest;              // 70  TESQuest
    uint64_t OnBegin;               // 78  PackageEventAction, 78 to 90
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t OnEnd;                 // 90  PackageEventAction, 90 to a8
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t OnChange;              // a8  PackageEventAction, a8 to c0
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint32_t ePROCEDURE_TYPE;       // c0
    uint32_t uiRefCount;            // c4
};

// src: RTTI (DialoguePackage: TESPackage at 0)
// src: reasoned name (hTarget: a package of type 0x1c is taken to be of this class, the package of a running
// conversation, and the reference handle it carries at cc to be the reference the conversation is with)
class DialoguePackage : public TESPackage
{
public:
    uint32_t hTalkingActor_iBits;                             // c8
    BSPointerHandle<TESObjectREFR> hTarget;     // cc
};

// src: modding-community layout (the pointer to the player character)
extern Actor* pPlayer_2;

// src: reasoned name (0x140482e10: the form kept as the reference's package start location when that form is a
// worldspace, form type 74; null otherwise)
void* GetTypedExtraForm74(const void* apRef);

// src: PC_PDB_2019 0x14071ac90
TESWorldSpace* TESPackage::GetSecondLocationWorld(Actor* apActor)
{
    TESWorldSpace* pWorld = 0;
    PackageLocation* pLocation = GetPackageSecondLocation();
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a second location, or near the package start: the worldspace kept as the actor's package start
        // location.
        if (apActor)
            pWorld = static_cast<TESWorldSpace*>(GetTypedExtraForm74(apActor));
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 8 bytes shorter.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL:
            // The location's object is the cell.
            // Q14: this case leaves with a return of the result where the other cases break; with a break here the
            // code is as long but ordered differently (the interior test and the worldspace load that the two cell
            // cases share then stand in this case, not in the editor location cell case).
            if (pLocation->PackageLocation_GetLocCell())
                pWorld = static_cast<TESObjectCELL*>(pLocation->PackageLocation_GetLocCell())->GetExteriorWorldSpace();
            return pWorld;
        case PACK_LOC_NEAR_REFERENCE:
            // The worldspace of the location's reference.
            if (pLocation->GetLocReference())
                pWorld = pLocation->GetLocReference()->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The worldspace of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                pWorld = apActor->GetLinkedRef(0)->GetWorldSpace();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
            // The worldspace that is the actor's editor location.
            if (apActor)
                pWorld = apActor->GetEditorLocationWorld();
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The worldspace of the cell that is the actor's editor location.
            if (apActor) {
                TESObjectCELL* pCell = apActor->GetEditorLocationInteriorCell();
                if (pCell)
                    pWorld = pCell->GetExteriorWorldSpace();
            }
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->AIProcess_GetPackageThatIsRunning_2() == this) {
                // While the actor runs this package: the worldspace of the object its process picked as the
                // second location, else the worldspace the actor is in.
                // Q14: the looked-up pointer is copied into a second holder that owns the release; a single
                // holder with a destructor, filled by the lookup, is read back from the stack after the calls and
                // compiles to different code, 16 bytes longer.
                BSScopedHandleRef<TESObjectREFR> spgenericsecondloc(
                    LookupRefByHandle(apActor->pCurrentProcess->GetSecondGenericLocation()));
                if (spgenericsecondloc)
                    pWorld = spgenericsecondloc->GetWorldSpace();
                else
                    pWorld = apActor->GetWorldSpace();
            } else if (apActor == pPlayer_2 && packType == 0x1c) {
                // The player under a package of type 0x1c: the worldspace of the reference that package holds.
                // Q14: the same two holders as above.
                BSScopedHandleRef<TESObjectREFR> spref(
                    LookupRefByHandle(static_cast<DialoguePackage*>(this)->hTarget));
                if (spref)
                    pWorld = spref->GetWorldSpace();
            }
            break;
        }
    }
    return pWorld;
}
}   // namespace ns_TESPackage_GetSecondLocationWorld

// @f4 0x14071aed0  shared/ai/Package.cpp:5811
namespace ns_TESPackage_GetSecondLocationCell {
class AIProcess;
class BGSKeyword;
class PackageLocation;
class TESObjectCELL;
class TESObjectREFR;
class Actor;
class TESPackage;

struct ObjectRefHandle {
    uint32_t value;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    uint8_t pad30[0x88];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t padC0[0x240];
    AIProcess* currentProcess;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* ptr;
};

class TESPackage {
public:
    TESObjectCELL* GetLocationCell(Actor* actor);

    uint8_t pad00[0x24];
    uint8_t packType;
    uint8_t pad25[0xA7];
    ObjectRefHandle targetHandle;
};

extern Actor* pPlayer_2;

PackageLocation* TESPackage_GetPackageSecondLocation(TESPackage* package);
int32_t PackageLocation_GetLocType(PackageLocation* location);
TESObjectCELL* PackageLocation_GetLocCell(PackageLocation* location);
TESObjectREFR* PackageLocation_GetLocReference(PackageLocation* location);
TESObjectCELL* Actor_GetEditorLocationInteriorCell(Actor* actor);
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process);
ObjectRefHandle* AIProcess_GetGenericLocation(AIProcess* process, ObjectRefHandle* outHandle);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle* handle, NiPointer<TESObjectREFR>* outRef);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle* handle, NiPointer<TESObjectREFR>* outRef);
TESObjectCELL* TESObjectREFR_GetPackageStartLocationInteriorCell(Actor* actor);

// src: reasoned name (TESPackage from RTTI; resolves PackageLocation cell for an actor)
TESObjectCELL* TESPackage::GetLocationCell(Actor* apActor) {
    TESObjectCELL* result = 0;
    PackageLocation* location = TESPackage_GetPackageSecondLocation(this);
    if (!location || PackageLocation_GetLocType(location) == 2) {
        if (apActor) {
            result = TESObjectREFR_GetPackageStartLocationInteriorCell(apActor);
        }
        return result;
    }

    switch (PackageLocation_GetLocType(location)) {
    case 1:
        result = PackageLocation_GetLocCell(location);
        break;
    case 0:
        if (PackageLocation_GetLocReference(location)) {
            result = PackageLocation_GetLocReference(location)->parentCell;
        }
        break;
    case 3:
    case 13:
        if (apActor) {
            result = Actor_GetEditorLocationInteriorCell(apActor);
        }
        break;
    case 6:
        if (apActor && apActor->GetLinkedRef(0)) {
            result = apActor->GetLinkedRef(0)->parentCell;
        }
        break;
    case 4:
    case 5:
        if (apActor && apActor->currentProcess && AIProcess_GetPackageThatIsRunning_2(apActor->currentProcess) == this) {
            ObjectRefHandle handle;
            ObjectRefHandle* handlePtr = AIProcess_GetGenericLocation(apActor->currentProcess, &handle);
            NiPointer<TESObjectREFR> targetRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handlePtr, &targetRef);
            if (targetRef.ptr) {
                result = targetRef.ptr->parentCell;
            } else {
                result = apActor->parentCell;
            }
        } else if (apActor == pPlayer_2 && packType == 0x1C) {
            NiPointer<TESObjectREFR> targetRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&targetHandle, &targetRef);
            if (targetRef.ptr) {
                result = targetRef.ptr->parentCell;
            }
        }
        break;
    default:
        break;
    }

    return result;
}
}   // namespace ns_TESPackage_GetSecondLocationCell

// @f4 0x142a62a70  shared/ai/Package.cpp:457
namespace ns_init_sCrimeTypeAttack {
// src: PC_PDB_2019 0x142a62a70: sCrimeTypeAttack. One definition, two functions: its dynamic initializer 0x142a62a70 and its atexit
// destructor 0x142bbc980.
SettingT<GameSettingCollection> sCrimeTypeAttack("sCrimeTypeAttack", "Attack");
}   // namespace ns_init_sCrimeTypeAttack

// @f4 0x142a62ad0  shared/ai/Package.cpp:459
// src: PC_PDB_2019 0x142a62ad0: sCrimeTypeEscape. One definition, two functions: its dynamic initializer 0x142a62ad0 and its atexit
// destructor 0x142bbc9c0.
SettingT<GameSettingCollection> sCrimeTypeEscape("sCrimeTypeEscape", "Escape Jail");

// @f4 0x142a62b30  shared/ai/Package.cpp:458
namespace ns_init_sCrimeTypeMurder {
// src: PC_PDB_2019 0x142a62b30: sCrimeTypeMurder. One definition, two functions: its dynamic initializer 0x142a62b30 and its atexit
// destructor 0x142bbca00.
SettingT<GameSettingCollection> sCrimeTypeMurder("sCrimeTypeMurder", "Murder");
}   // namespace ns_init_sCrimeTypeMurder

// @f4 0x142a62b90  shared/ai/Package.cpp:455
// src: PC_PDB_2019 0x142a62b90: sCrimeTypePickpocket. One definition, two functions: its dynamic initializer 0x142a62b90 and its atexit
// destructor 0x142bbca40.
SettingT<GameSettingCollection> sCrimeTypePickpocket("sCrimeTypePickpocket", "Pickpocket");

// @f4 0x142a62bf0  shared/ai/Package.cpp:454
namespace ns_init_sCrimeTypeSteal {
// src: PC_PDB_2019 0x142a62bf0: sCrimeTypeSteal. One definition, two functions: its dynamic initializer 0x142a62bf0 and its atexit
// destructor 0x142bbca80.
SettingT<GameSettingCollection> sCrimeTypeSteal("sCrimeTypeSteal", "Steal");
}   // namespace ns_init_sCrimeTypeSteal

// @f4 0x142a62c50  shared/ai/Package.cpp:456
// src: PC_PDB_2019 0x142a62c50: sCrimeTypeTrespass. One definition, two functions: its dynamic initializer 0x142a62c50 and its atexit
// destructor 0x142bbcac0.
SettingT<GameSettingCollection> sCrimeTypeTrespass("sCrimeTypeTrespass", "Trespass");

// @f4 0x142bbc940
// src: PC_PDB_2019 0x142a62a00: fTargetSearchRadius. One definition, two functions: its dynamic initializer 0x142a62a00 and its atexit
// destructor 0x142bbc940.
SettingT<GameSettingCollection> fTargetSearchRadius("fTargetSearchRadius", 20000.0f);

// @f4 0x142bbc980
// src: PC_PDB_2019 0x142a62a70: sCrimeTypeAttack. One definition, two functions: its dynamic initializer 0x142a62a70 and its atexit
// destructor 0x142bbc980.
SettingT<GameSettingCollection> sCrimeTypeAttack("sCrimeTypeAttack", "Attack");

// @f4 0x142bbc9c0
namespace ns_atexit_sCrimeTypeEscape {
// src: PC_PDB_2019 0x142a62ad0: sCrimeTypeEscape. One definition, two functions: its dynamic initializer 0x142a62ad0 and its atexit
// destructor 0x142bbc9c0.
SettingT<GameSettingCollection> sCrimeTypeEscape("sCrimeTypeEscape", "Escape Jail");
}   // namespace ns_atexit_sCrimeTypeEscape

// @f4 0x142bbca00
// src: PC_PDB_2019 0x142a62b30: sCrimeTypeMurder. One definition, two functions: its dynamic initializer 0x142a62b30 and its atexit
// destructor 0x142bbca00.
SettingT<GameSettingCollection> sCrimeTypeMurder("sCrimeTypeMurder", "Murder");

// @f4 0x142bbca40
namespace ns_atexit_sCrimeTypePickpocket {
// src: PC_PDB_2019 0x142a62b90: sCrimeTypePickpocket. One definition, two functions: its dynamic initializer 0x142a62b90 and its atexit
// destructor 0x142bbca40.
SettingT<GameSettingCollection> sCrimeTypePickpocket("sCrimeTypePickpocket", "Pickpocket");
}   // namespace ns_atexit_sCrimeTypePickpocket

// @f4 0x142bbca80
// src: PC_PDB_2019 0x142a62bf0: sCrimeTypeSteal. One definition, two functions: its dynamic initializer 0x142a62bf0 and its atexit
// destructor 0x142bbca80.
SettingT<GameSettingCollection> sCrimeTypeSteal("sCrimeTypeSteal", "Steal");

// @f4 0x142bbcac0
namespace ns_atexit_sCrimeTypeTrespass {
// src: PC_PDB_2019 0x142a62c50: sCrimeTypeTrespass. One definition, two functions: its dynamic initializer 0x142a62c50 and its atexit
// destructor 0x142bbcac0.
SettingT<GameSettingCollection> sCrimeTypeTrespass("sCrimeTypeTrespass", "Trespass");
}   // namespace ns_atexit_sCrimeTypeTrespass
