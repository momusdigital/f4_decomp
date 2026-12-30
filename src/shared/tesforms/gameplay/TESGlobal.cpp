// Functions of shared/tesforms/gameplay/TESGlobal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "fields/TESGlobal.h"

// @f4 0x1404def70  shared/tesforms/gameplay/TESGlobal.cpp:25
namespace ns_TESGlobal_ctor {
extern uint8_t TESGlobal_vftable[];
void TESForm_ctor();

uint64_t * TESGlobal_ctor(uint64_t *self)

{
  TESForm_ctor();
  *self = (uint64_t)TESGlobal_vftable;
  self[4] = 0;
  *(uint32_t *)(self + 5) = 0;
  *(uint32_t *)(self + 6) = 0;
  ((fields::TESGlobal *)self)->cFormType = 0xb;
  return self;
}
}   // namespace ns_TESGlobal_ctor

// @f4 0x1404defb0  shared/tesforms/gameplay/TESGlobal.cpp:31
namespace ns_TESGlobal_dtor {
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESGlobal_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESGlobal {
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    void* cFormEditorID_pString;
};

extern "C" void TESGlobal_dtor(TESGlobal* self)
{
    self->vtable = &TESGlobal_vftable;
    TESForm_ClearData(self);
    void* ptr = self->cFormEditorID_pString;
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        self->cFormEditorID_pString = nullptr;
    }
    TESForm_dtor(self);
}
}   // namespace ns_TESGlobal_dtor

// @f4 0x1404df030  shared/tesforms/gameplay/TESGlobal.cpp:41
namespace ns_TESGlobal_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_FLTV = 0x56544C46,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID


// src: modding community
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PC_PDB_2019
class TESGlobal : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 20
    float fValue;                                                   // 30 FLTV
};

// src: PC_PDB_2019 (TESGlobal::Load)
bool TESGlobal::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0xb)
        return false;
    TESForm_LoadForm(apFile);
    ChunkID chunk = apFile->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(apFile);
            break;
        case CHUNK_FLTV:
            apFile->TESFile_GetChunkData_uint(&fValue, sizeof(fValue));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
    TESForm_SetInitialized(true);
    return true;
}
}   // namespace ns_TESGlobal_Load

// @f4 0x1404df220  shared/tesforms/gameplay/TESGlobal.cpp:84
namespace ns_TESGlobal_GetTextForParsedSubTag {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();

protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
};

class DynamicMemoryManagementPol {
public:
  static void Deallocate(void *apMem) { MemoryManager::GetSingleton().Deallocate(apMem, false); }
};
extern const char str_empty[];
extern const char str_2f[];
extern const char str_i[];
template <class CharT, int N, class Pol> class BSStringT {
public:
  CharT *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    if (pString)
      Pol::Deallocate(pString);
  }
  const CharT *c_str() const { return pString ? pString : str_empty; }
  unsigned int GetLength() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }
};

class BSFixedString {
public:
  const char *pData;
  bool operator==(const BSFixedString &arOther) const { return pData == arOther.pData; }
};
extern BSFixedString ValueSubTag;
extern BSFixedString ValueIntSubTag;

int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();
extern __declspec(thread) char pThreadString[0x100];

class Calendar {
public:
  static void GetTimeDateStringForValue(const BSFixedString &arStringType, float afValue,
                                        BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  virtual const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
  char pad08[0x18];
};

class TESGlobal : public TESForm {
public:
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  float fValue;
  const char *GetTextForParsedSubTag(const BSFixedString &aSubTag) const;
};

// src: PC_PDB_2019 0x1404df220
const char *TESGlobal::GetTextForParsedSubTag(const BSFixedString &aSubTag) const {
  const char *pText;
  if (aSubTag == ValueSubTag) {
    BSsprintf(pThreadString, sizeof(pThreadString), str_2f, fValue);
    pText = pThreadString;
  } else if (aSubTag == ValueIntSubTag) {
    BSsprintf(pThreadString, sizeof(pThreadString), str_i, (int)fValue);
    pText = pThreadString;
  } else {
    pText = TESForm::GetTextForParsedSubTag(aSubTag);
  }
  if (!pText || !*pText) {
    BSStringT<char, -1, DynamicMemoryManagementPol> temp;
    Calendar::GetTimeDateStringForValue(aSubTag, fValue, temp);
    if (temp.GetLength()) {
      strcpy_s(pThreadString, sizeof(pThreadString), temp.c_str());
      pText = pThreadString;
    }
  }
  return pText;
}
}   // namespace ns_TESGlobal_GetTextForParsedSubTag

// @f4 0x1404df3b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESGlobal_11_ctor {
class TESGlobal;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGlobal, 11>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(11, this);
}
}   // namespace ns_ConcreteFormFactory_TESGlobal_11_ctor

// @f4 0x1404df420  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESGlobal_11_dtor {
class TESGlobal;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESGlobal, 11>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(11);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESGlobal_11_dtor

// @f4 0x1404df480
namespace ns_ConcreteFormFactory_TESGlobal_11_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESGlobal (form type 0xb).
struct TESGlobalFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESGlobal_11_vftable; // ConcreteFormFactory<TESGlobal, 11> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESGlobalFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESGlobal,11> (scalar deleting destructor)
TESGlobalFormFactory* TESGlobalFormFactory_DeletingDestructor(TESGlobalFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESGlobal_11_vftable;
    IFormFactory_UnregisterFormFactory(0xb);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESGlobal_11_scalar_deleting_dtor

// @f4 0x1404df4f0
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESGlobal_11_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESGlobal; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESGlobal(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESGlobal_11_vftable;
    IFormFactory_UnregisterFormFactory(11);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x1404df560
namespace ns_TESGlobal_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESGlobal_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESGlobal_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESGlobal_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESGlobal_scalar_deleting_dtor

// @f4 0x1404df5c0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESGlobal_11_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

template<class Char, int N> class DynamicMemoryManagementPol {};
template<class Char, int N, template<class, int> class Policy>
class BSStringT : public Policy<Char, N> {
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

class TESGlobal : public TESForm {
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    float fValue;
public:
    TESGlobal() : fValue(0.0f) { formType = 11; }
    virtual ~TESGlobal();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1404df5c0
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<TESGlobal, 11>::Create();
}   // namespace ns_ConcreteFormFactory_TESGlobal_11_Create

// @f4 0x1404df640  shared/tesforms/gameplay/TESGlobal.h:35
namespace ns_TESGlobal_GetFormEditorID {
extern const char str_empty[];
class TESGlobal {
public:
    virtual void v0();
    char pad[0x18];
    const char* cFormEditorID_pString;
    unsigned long long raw;
};
const char* TESGlobal_GetFormEditorID(const TESGlobal* self) { return (unsigned long long)self->cFormEditorID_pString >= 1 ? self->cFormEditorID_pString : str_empty; }
}   // namespace ns_TESGlobal_GetFormEditorID

// @f4 0x1404df660  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGlobalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xb);
}

// @f4 0x1404df670  shared/formcomponents/TESForm.h:215
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESGlobal_11_GetFormName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1404df680  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESGlobal_11_58_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGlobalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESGlobal_11_58_4_GetObjectCategory

// @f4 0x1404df690  shared/formcomponents/TESForm.h:233
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *ConcreteObjectFormFactory_TESGlobal_11_58_4_GetObjectName(ObjectWithPointer8 *object) { return object->pointer8; }

// @f4 0x1404df6a0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGlobal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGlobalFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3a);
}

// @f4 0x1404df6b0  shared/tesforms/gameplay/TESGlobal.h:32
namespace ns_TESGlobal_SetFormEditorID {
// Sets a global variable's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (TESGlobal)
class TESGlobal
{
public:
    virtual ~TESGlobal();
    bool SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x18];
    BSStringT<char> formEditorID;
};

bool TESGlobal::SetFormEditorID(const char* apEditorID)
{
    formEditorID.Set(apEditorID, 0);
    return true;
}
}   // namespace ns_TESGlobal_SetFormEditorID

// @f4 0x1429d1260  shared/tesforms/gameplay/TESGlobal.cpp:77
namespace ns_init_ValueIntSubTag {
class BSFixedString;

extern BSFixedString ValueIntSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ValueIntSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_ValueIntSubTag()
{
    BSFixedString_ctor_char(&ValueIntSubTag, "ValueInt");
    atexit_atonexit(atexit_ValueIntSubTag);
}
}   // namespace ns_init_ValueIntSubTag

// @f4 0x1429d1290  shared/tesforms/gameplay/TESGlobal.cpp:76
class BSFixedString;

extern BSFixedString ValueSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ValueSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_ValueSubTag()
{
    BSFixedString_ctor_char(&ValueSubTag, "Value");
    atexit_atonexit(atexit_ValueSubTag);
}

// @f4 0x1429d12c0  shared/tesforms/gameplay/TESGlobal.cpp:20
namespace ns_init_sGlobalFactory {
extern void* sGlobalFactory;
extern void* ConcreteObjectFormFactory_TESGlobal_11_58_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sGlobalFactory();
int atexit_atonexit(void (*apFunc)());

void init_sGlobalFactory()
{
	IFormFactory_RegisterFormFactory(0xb, &sGlobalFactory);
	sGlobalFactory = ConcreteObjectFormFactory_TESGlobal_11_58_4_vftable;
	atexit_atonexit(atexit_sGlobalFactory);
}
}   // namespace ns_init_sGlobalFactory

// @f4 0x142b6c370
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ValueIntSubTag;
void BSFixedString_dtor(void *object);

void atexit_ValueIntSubTag() { BSFixedString_dtor(&ValueIntSubTag); }

// @f4 0x142b6c380
namespace ns_atexit_ValueSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ValueSubTag;
void BSFixedString_dtor(void *object);

void atexit_ValueSubTag() { BSFixedString_dtor(&ValueSubTag); }
}   // namespace ns_atexit_ValueSubTag
