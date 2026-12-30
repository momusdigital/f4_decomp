// Functions of shared/tesforms/character/BGSHeadPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSColorForm.h"
#include "types/BGSListForm.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/TESModelTri.h"

// @f4 0x1405660a0  shared/tesforms/character/BGSHeadPart.cpp:37
namespace ns_BGSHeadPart_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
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
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    uint8_t pad08[0x28];
};
// A model's morph file.  src: PC_PDB_2019 (class name)
class TESModelTri : public TESModel {
public:
    virtual ~TESModelTri();
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap (of BGSHeadPart pointers).  src: PC_PDB_2019 (class name BSTArray)
struct HeadPartArray {
    HeadPartArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A list of conditions.  src: PC_PDB_2019 (class name)
class TESConditionItem;
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    TESConditionItem* head;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

// A head part: a piece of a face (hair, eyes, brows...).  src: PC_PDB_2019 (class name); bases src: the game's
// vtables; layout src: PC_PDB_2019 (field offsets)
class BGSTextureSet;
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSHeadPart();
    virtual ~BGSHeadPart();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // The kind of a head part.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum HeadPartType {
        kMisc = 0
    };

    char cFlags;                       // +70
    HeadPartType eType;                // +74
    HeadPartArray ExtraParts;          // +78
    BGSTextureSet* pTextureSet;        // +90
    TESModel ChargenModel;             // +98
    TESModelTri MorphsA[3];            // +C8
    BGSColorForm* pColorForm;          // +158
    BGSListForm* pValidRaces;          // +160
    TESCondition ChargenConditions;    // +168
    BSFixedString cFormEditorID;       // +170
};

// Builds an empty head part, then sets the data defaults.
// src: PC_PDB_2019 0x1405660a0
BGSHeadPart::BGSHeadPart()
{
    formType = 0xf;
    // The reduced class declaration omits virtual slots before InitializeData.
    BGSHeadPart::InitializeData();
}
}   // namespace ns_BGSHeadPart_ctor

// @f4 0x1405663a0  shared/tesforms/character/BGSHeadPart.cpp:85
namespace ns_BGSHeadPart_Load {
enum CHUNK_ID {
  CHUNK_NAM0 = 0x304d414e,
  CHUNK_NAM1 = 0x314d414e,
  CHUNK_CTDA = 0x41445443,
  CHUNK_DATA = 0x41544144,
  CHUNK_MODC = 0x43444f4d,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_MODD = 0x44444f4d,
  CHUNK_EDID = 0x44494445,
  CHUNK_OBND = 0x444e424f,
  CHUNK_MOSD = 0x44534f4d,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_MODL = 0x4c444f4d,
  CHUNK_FULL = 0x4c4c5546,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_CNAM = 0x4d414e43,
  CHUNK_HNAM = 0x4d414e48,
  CHUNK_PNAM = 0x4d414e50,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_TNAM = 0x4d414e54,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_STCP = 0x50435453,
  CHUNK_MODS = 0x53444f4d,
  CHUNK_MODT = 0x54444f4d,
  CHUNK_OBLT = 0x544c424f,
};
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

enum ENUM_FORM_ID : int { kHeadPart = 15 };
class TESFile;
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
} // namespace Template
} // namespace BGSMod

class TESFile {
public:
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  bool GetChunkData(char *);
  bool NextChunk();
  char pad0[0x2b8];
  unsigned uiChunkSize;
};

class TESModel {
public:
  virtual ~TESModel();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void GetModel();
  virtual void SetModel(const char *);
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
  virtual bool Load(TESFile *);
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
  char pad1[0x20 - 0x18];
  void LoadForm(TESFile *);
  void LoadVMData(TESFile *) const;
  void LoadSoundTagComponent(TESFile *);
};
class TESCondition {
public:
  void *head;
  void Load(TESFile *);
};
class BGSTextureSet;

extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Insert(unsigned index, const T &value) {
    void *buffer = data;
    struct Functor {
      const void *vtable;
      BSTArrayHeapAllocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    bool inserted =
        BSTArrayBase_InsertUninitialized(this, &functor, buffer, capacity, index, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (inserted)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BGSHeadPart : public TESForm,
                    public TESFullName,
                    public BGSModelMaterialSwap {
public:
  enum HeadPartType : int {
    Misc,
    Face,
    Eyes,
    Hair,
    FacialHair,
    Scar,
    Eyebrows,
    Meatcaps,
    Teeth,
    HeadRear
  };
  char cFlags;
  HeadPartType eType;
  BSTArray<BGSHeadPart *> ExtraParts;
  BGSTextureSet *pTextureSet;
  TESModel ChargenModel;
  TESModelTri MorphsA[3];
  BGSColorForm *pColorForm;
  BGSListForm *pValidRaces;
  TESCondition ChargenConditions;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x1405663a0
bool BGSHeadPart::Load(TESFile *apFile) {
  if (apFile->GetTESForm() != kHeadPart)
    return false;
  LoadForm(apFile);
  unsigned uimodelIndex = 0;
  for (unsigned i = 0; i < 3; ++i)
    MorphsA[i].ClearDataComponent();
  CHUNK_ID chunk;
  while ((chunk = apFile->GetTESChunk()) != 0) {
    switch (static_cast<int>(chunk)) {
    case CHUNK_NAM0:
      apFile->GetChunkData(&uimodelIndex, 4);
      break;
    case CHUNK_NAM1: {
      char str[260];
      apFile->GetChunkData(str);
      MorphsA[uimodelIndex].SetModel(str);
      break;
    }
    case CHUNK_CTDA:
      ChargenConditions.Load(apFile);
      break;
    case CHUNK_DATA:
      apFile->GetChunkData(&cFlags, 1);
      break;
    case CHUNK_PNAM: {
      unsigned uitype;
      apFile->GetChunkData(&uitype, 4);
      eType = static_cast<HeadPartType>(uitype);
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
    case CHUNK_HNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      ExtraParts.Insert(
          0, reinterpret_cast<BGSHeadPart *>(static_cast<uintptr_t>(uiid)));
      break;
    }
    case CHUNK_RNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pValidRaces =
          reinterpret_cast<BGSListForm *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_TNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pTextureSet =
          reinterpret_cast<BGSTextureSet *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_CNAM: {
      unsigned uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pColorForm =
          reinterpret_cast<BGSColorForm *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case CHUNK_MODS: {
      unsigned uitempInt = 0;
      apFile->GetChunkData(&uitempInt, 4);
      static_cast<BGSModelMaterialSwap *>(this)->pMaterialSwap =
          (void *)uitempInt;
      break;
    }
    case CHUNK_PTRN:
      LoadPreviewTransform(apFile);
      break;
    case CHUNK_STCP:
      LoadSoundTagComponent(apFile);
      break;
    }
    if (!apFile->NextChunk())
      break;
  }
  return true;
}
}   // namespace ns_BGSHeadPart_Load

// @f4 0x140567250
namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_dtor {
// The destructor of ConcreteFormFactory<BGSHeadPart, 15>: clears the factory slot of form type 15 (0xf), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSHeadPart;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSHeadPart_15_52_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSHeadPart_15_52_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSHeadPart, 15>::ConcreteObjectFormFactory_BGSHeadPart_15_52_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSHeadPart_15_52_5_dtor

// @f4 0x1405672e0
namespace ns_ConcreteFormFactory_BGSHeadPart_15_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSHeadPart, 15>: clears the factory slot of form type 15 (0xf), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSHeadPart;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSHeadPart, 15>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSHeadPart_15_scalar_deleting_dtor

// @f4 0x142b6d340
namespace ns_atexit_sHeadPartFactory {
// Destroys the global ConcreteFormFactory<BGSHeadPart, 15>: clears the factory slot of form type 15 (0xf), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSHeadPart;  // src: RTTI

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

// The global factory for BGSHeadPart (form type 15).
extern ConcreteFormFactory<BGSHeadPart, 15> sHeadPartFactory;

// Destroys the global factory at shutdown.
void atexit_sHeadPartFactory()
{
    sHeadPartFactory.ConcreteFormFactory<BGSHeadPart, 15>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sHeadPartFactory
