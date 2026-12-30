// Functions of shared/tesforms/objects/TESObjectACTI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x140327b50  shared/tesforms/objects/TESObjectACTI.cpp:97
namespace ns_TESObjectACTI_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSLocationRefType;
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    BGSLocationRefType* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    BGSTerminal* terminal;
};

class BGSSoundDescriptorForm;
class TESWaterForm;
// An activator.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
                      public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectACTI();
    virtual ~TESObjectACTI();

    BGSSoundDescriptorForm* pSoundLoop;      // +128
    BGSSoundDescriptorForm* pSoundActivate;  // +130
    TESWaterForm* pWaterForm;                // +138
    uint16_t uiFlags;                        // +140
};

// Builds an empty activator and marks it initialized.
// src: PC_PDB_2019 0x140327b50
TESObjectACTI::TESObjectACTI()
{
    formType = 0x1b;
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
    SetInitialized(true);
}
}   // namespace ns_TESObjectACTI_ctor

// @f4 0x140328160  shared/tesforms/objects/TESObjectACTI.cpp:188
namespace ns_TESObjectACTI_LoadActivatorData {
enum CHUNK_ID {
  CHUNK_ATTX = 0x58545441,
  CHUNK_CITC = 0x43544943,
  CHUNK_DAMC = 0x434d4144,
  CHUNK_DEST = 0x54534544,
  CHUNK_DSTD = 0x44545344,
  CHUNK_EDID = 0x44494445,
  CHUNK_FNAM = 0x4d414e46,
  CHUNK_FTYP = 0x50595446,
  CHUNK_FULL = 0x4c4c5546,
  CHUNK_KSIZ = 0x5a49534b,
  CHUNK_MODC = 0x43444f4d,
  CHUNK_MODD = 0x44444f4d,
  CHUNK_MODL = 0x4c444f4d,
  CHUNK_MODS = 0x53444f4d,
  CHUNK_MODT = 0x54444f4d,
  CHUNK_MOSD = 0x44534f4d,
  CHUNK_NTRM = 0x4d52544e,
  CHUNK_OBLT = 0x544c424f,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_OBND = 0x444e424f,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_PRPS = 0x53505250,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_RADR = 0x52444152,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_SNAM = 0x4d414e53,
  CHUNK_STCP = 0x50435453,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_VNAM = 0x4d414e56,
  CHUNK_WNAM = 0x4d414e57
};

extern void *AllocateDefaultAlignedBytes(unsigned __int64);
namespace TESObjectACTIDefs {
struct RadioReceiverData {
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
  void *pSound;
  unsigned uiSettings;
  float fFrequency;
  bool bEnabled;
  bool bFlag;
  RadioReceiverData()
      : pSound(0), uiSettings(0), fFrequency(1.0f), bEnabled(true), bFlag(false) {}
};
}

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

class TESFile;
class TESObjectACTI;
class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString();
  void LoadChunk(TESFile &);
};
class TESConditionItem;
class TESCondition {
public:
  TESConditionItem* pHead;
  TESCondition();
  void LoadCompact(TESFile *);
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
}
}

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  template <class T> bool GetChunkDataStructStream(T &);
  char pad0[0x2b8];
  unsigned uiChunkSize;
};

inline unsigned HashKey(const unsigned &key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}

struct ConditionTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, TESCondition *const &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_TESCondition();
  __forceinline void SetAt(const unsigned &key, TESCondition *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_TESCondition();
  }
};
struct TextTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, const BGSLocalizedString &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_uint_BGSLocalizedString();
  __forceinline void SetAt(const unsigned &key, const BGSLocalizedString &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_uint_BGSLocalizedString();
  }
};
struct RadioTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, TESObjectACTIDefs::RadioReceiverData *const &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_TESObjectACTIDefs();
  __forceinline void SetAt(const unsigned &key, TESObjectACTIDefs::RadioReceiverData *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_TESObjectACTIDefs();
  }
};
extern ConditionTable ConditionsMap_at_8;
extern TextTable AltActivateTextMap_at_8_TESObjectACTI;
extern RadioTable RadioReceiverDataMap_at_8;

class BGSSoundDescriptorForm;
class TESWaterForm;
class TESModel {
public:
  virtual ~TESModel();
  char pad0[0x28];
  static void LoadModelChunk(TESModel *, TESFile *);
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pMaterialSwap;
  float fColorRemappingIndex;
  unsigned pad1;
};
class TESFullName {
public:
  virtual ~TESFullName();
  char pad0[8];
  static void LoadFullNameChunk(TESFullName *, TESFile *);
};
class BGSDestructibleObjectForm {
public:
  virtual ~BGSDestructibleObjectForm();
  char pad0[8];
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSKeywordForm {
public:
  virtual ~BGSKeywordForm();
  char pad0[0x18];
  void Load(TESFile *);
};
class BGSPropertySheet {
public:
  virtual ~BGSPropertySheet();
  char pad0[8];
  static void Load(BGSPropertySheet *, TESFile *);
};
class BGSLocationRefType;
class BGSForcedLocRefType {
public:
  virtual ~BGSForcedLocRefType();
  void *pForcedType;
};
class BGSTerminal;
class BGSNativeTerminalForm {
public:
  virtual ~BGSNativeTerminalForm();
  void *pTerminal;
};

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
  virtual void LoadBoundObjectData(TESFile *);
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform(TESFile *);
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
  virtual bool SetFormEditorID(const char *);
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x0c];
  unsigned formID;
  char pad1[0x68 - 0x18];
  void LoadVMData(TESFile *) const;
  void LoadSoundTagComponent(TESFile *);
};
class TESBoundObject : public TESForm {};
class TESBoundAnimObject : public TESBoundObject {};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject {
public:
  BGSSoundDescriptorForm *pSoundLoop;
  BGSSoundDescriptorForm *pSoundActivate;
  TESWaterForm *pWaterForm;
  unsigned short uiFlags;
  TESCondition *GetConditions();
  void LoadActivatorData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140328160
void TESObjectACTI::LoadActivatorData(TESFile *apFile) {
  unsigned uiid;
  if (apFile) {
  switch (apFile->GetTESChunk()) {
  case CHUNK_CITC: {
    TESCondition *pcond = GetConditions();
    if (!pcond) {
      TESCondition *pnewCond = new TESCondition();
      pcond = pnewCond;
      uiid = formID;
      ConditionsMap_at_8.SetAt(uiid, pnewCond);
    }
    pcond->LoadCompact(apFile);
    break;
  }
  case CHUNK_MODC: {
    float fval = 0.0f;
    apFile->GetChunkData(&fval, 4);
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case CHUNK_VMAD:
    LoadVMData(apFile);
    break;
  case CHUNK_OBND:
    LoadBoundObjectData(apFile);
    break;
  case CHUNK_EDID: {
    MemoryContext context(0x62);
    MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
    char *buffer = scrap.pPtr;
    apFile->GetChunkData(buffer, apFile->uiChunkSize);
    SetFormEditorID(buffer);
    break;
  }
  case CHUNK_FULL:
    TESFullName::LoadFullNameChunk(this, apFile);
    break;
  case CHUNK_MOSD:
  case CHUNK_MODD:
  case CHUNK_MODL:
  case CHUNK_MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case CHUNK_OBTE:
  case CHUNK_OBML:
  case CHUNK_OBLT: {
    BGSMod::Template::Items *pItems = GetObjectTemplate();
    if (pItems)
      pItems->Load(apFile);
    break;
  }
  case CHUNK_ATTX:
  case CHUNK_RNAM: {
    BGSLocalizedString text;
    text.LoadChunk(*apFile);
    uiid = formID;
    AltActivateTextMap_at_8_TESObjectACTI.SetAt(uiid, text);
    break;
  }
  case CHUNK_FNAM:
    apFile->GetChunkData(&uiFlags, 2);
    break;
  case CHUNK_SNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundLoop = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_VNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundActivate = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_WNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pWaterForm = (TESWaterForm *)uitempint;
    break;
  }
  case CHUNK_NTRM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pTerminal = (void *)uitempint;
    break;
  }
  case CHUNK_FTYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pForcedType = (void *)uitempint;
    break;
  }
  case CHUNK_MODS: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    static_cast<BGSModelMaterialSwap *>(this)->pMaterialSwap = (void *)uitempint;
    break;
  }
  case CHUNK_PTRN:
    LoadPreviewTransform(apFile);
    break;
  case CHUNK_STCP:
    LoadSoundTagComponent(apFile);
    break;
  case CHUNK_PRPS:
    BGSPropertySheet::Load(this, apFile);
    break;
  case CHUNK_DAMC:
  case CHUNK_DSTD:
  case CHUNK_DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case CHUNK_KSIZ:
    BGSKeywordForm::Load(apFile);
    break;
  case CHUNK_RADR: {
    TESObjectACTIDefs::RadioReceiverData *pnewData = new TESObjectACTIDefs::RadioReceiverData();
    apFile->GetChunkDataStructStream(*pnewData);
    uiid = formID;
    RadioReceiverDataMap_at_8.SetAt(uiid, pnewData);
    break;
  }
  }
  }
}
}   // namespace ns_TESObjectACTI_LoadActivatorData

// @f4 0x14032a270  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void TESObjectACTIDefs_RadioReceiverData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_TESObjectACTIDefs_RadioReceiverData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESObjectACTIDefs_RadioReceiverData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x14032b300  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectACTI, 27, 0, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 27 (0x1b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectACTI;  // src: RTTI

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

template ConcreteObjectFormFactory<TESObjectACTI, 27, 0, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_ctor

// @f4 0x1429c4d90  shared/tesforms/objects/TESObjectACTI.cpp:48
namespace ns_init_sWaterName {
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
}   // namespace ns_init_sWaterName

// @f4 0x142b64890
namespace ns_atexit_sActivatorFactory {
// Destroys the global ConcreteFormFactory<TESObjectACTI, 27>: clears the factory slot of form type 27 (0x1b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectACTI;  // src: RTTI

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

// The global factory for TESObjectACTI (form type 27).
extern ConcreteFormFactory<TESObjectACTI, 27> sActivatorFactory;

// Destroys the global factory at shutdown.
void atexit_sActivatorFactory()
{
    sActivatorFactory.ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sActivatorFactory

// @f4 0x142b648c0
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
