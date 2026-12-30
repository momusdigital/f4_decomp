// Functions of shared/tesforms/character/TESClass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "types/CLASS_DATA.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/TESTexture.h"
#include "enums/BSContainer.h"

// @f4 0x1405a30e0  shared/tesforms/character/TESClass.cpp:72
namespace ns_TESClass_ctor {
class TESForm;
class TESTexture;
class BSFixedString;

void TESForm_ctor(TESForm*) throw();
void TESTexture_ctor(TESTexture*) throw();
void BGSLocalizedString_ctor(BSFixedString*) throw();
void TESClass_InitializeData(void*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { TESForm_ctor(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw();
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESTexture {
public:
    TESTexture() throw() { TESTexture_ctor(this); }
    virtual void InitializeTexture() = 0;
private:
    void* texture;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};

// src: RTTI for the derived and component classes.
class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture,
                 public BGSPropertySheet {
public:
    TESClass() throw();
    void InitializeForm();
    void Describe();
    void InitializeTexture();
    void InitializeProperties();
};

TESClass::TESClass() throw()
{
    enum { kClassFormType = 0xd };
    formType = kClassFormType;
    TESClass_InitializeData(this);
}
}   // namespace ns_TESClass_ctor

// @f4 0x1405a3180  shared/tesforms/character/TESClass.cpp:81
namespace ns_TESClass_dtor {
// TESClass (src: RTTI)
struct TESClass {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x10];
    const void* const* vtableTESTexture;
    char unknown50[0x08];
    const void* const* vtableBGSPropertySheet;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7TESClass@@6B@
extern const void* const TESClass_vftable_TESForm[];
// src: RTTI vtable ??_7TESClass@@6BTESFullName@@@
extern const void* const TESClass_vftable_TESFullName[];
// src: RTTI vtable ??_7TESClass@@6BTESDescription@@@
extern const void* const TESClass_vftable_TESDescription[];
// src: RTTI vtable ??_7TESClass@@6BTESTexture@@@
extern const void* const TESClass_vftable_TESTexture[];
// src: RTTI vtable ??_7TESClass@@6BBGSPropertySheet@@@
extern const void* const TESClass_vftable_BGSPropertySheet[];
void BGSPropertySheet_dtor(void* object);
void TESForm_dtor(void* object);
void TESTexture_dtor(void* object);
void BSFixedStringCS_dtor(void* object);

// src: RTTI (destructor of TESClass; the scalar deleting destructor in vtable slot 0 calls it)
void TESClass_Destructor(TESClass* object)
{
    object->vtable = TESClass_vftable_TESForm;
    object->vtableTESFullName = TESClass_vftable_TESFullName;
    object->vtableTESDescription = TESClass_vftable_TESDescription;
    object->vtableTESTexture = TESClass_vftable_TESTexture;
    object->vtableBGSPropertySheet = TESClass_vftable_BGSPropertySheet;
    BGSPropertySheet_dtor(&object->vtableBGSPropertySheet);
    TESTexture_dtor(&object->vtableTESTexture);
    object->vtableTESDescription = BaseFormComponent_vftable;
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
}
}   // namespace ns_TESClass_dtor

// @f4 0x1405a3210  shared/tesforms/character/TESClass.cpp:88
namespace ns_TESClass_InitializeData {
extern SettingT<GameSettingCollection> fBleedoutDefault;

class ActorValueInfo : public TESForm {
public:
    uint64_t avFields[41];
    uint32_t avUnk360;
    uint32_t flags;
    uint32_t eAVType;

    bool QBit1() const { return (flags >> 1) & 1; }
};

class BGSPropertySheet {
public:
    virtual ~BGSPropertySheet();
    void SetPropertyValue(const ActorValueInfo& arValue, float afVal);
    uint64_t propData;
};



class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet {
public:
    virtual void InitializeData();

    CLASS_DATA data;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler {
public:
    uint64_t handlerHead[10];
    BSTArray<TESForm*> pFormArrays[160];

    template <class F>
    __forceinline void ForEachFormOfType(int aeType, F& arFunctor) { pFormArrays[aeType].ForEach(arFunctor); }
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The lambda in TESClass::InitializeData: clears the class's property for each skill actor value.
struct ClearSkillProperty
{
    ClearSkillProperty(TESClass* apClass) : pClass(apClass) {}
    __forceinline bool operator()(TESForm* apForm) const
    {
        ActorValueInfo* pAV = static_cast<ActorValueInfo*>(apForm);
        if (pAV->eAVType == 1 && !pAV->QBit1())
            static_cast<BGSPropertySheet*>(pClass)->SetPropertyValue(*pAV, 0.0f);
        return true;
    }
    TESClass* pClass;
};

// src: PC_PDB_2019 0x1405a3210
void TESClass::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.fBleedoutDefault = fBleedoutDefault.uValue.f;
    ClearSkillProperty kFunctor(this);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(CAMS_ID, kFunctor);
}
}   // namespace ns_TESClass_InitializeData

// @f4 0x1405a32b0  shared/tesforms/character/TESClass.cpp:135
namespace ns_TESClass_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_DESC = 0x43534544,
    CHUNK_PRPS = 0x53505250,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};


class TESTexture
{
public:
    virtual ~TESTexture();
    void LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void Load(TESFile* file);                           // loads PRPS

    uint8_t pad08[0x10 - 0x08];
};


// The 0x24-byte DATA of older plugins.  src: reasoned name
struct TESClassOldData
{
    uint32_t m_unk00;           // 00
    uint8_t pad04[0x18 - 0x04];
    float m_bleedoutDefault;    // 18
    uint8_t pad1c[0x24 - 0x1c];
};

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    bool Load(TESFile* file);

    CLASS_DATA m_data;        // 68
};

// src: RTTI (TESClass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESClass::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0xd)
        return false;
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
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
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(apFile);
            break;
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->LoadDescriptionData(apFile);
            break;
        case CHUNK_PRPS:
            static_cast<BGSPropertySheet*>(this)->Load(apFile);
            break;
        case CHUNK_DATA:
            if (apFile->m_chunkSize == sizeof(TESClassOldData)) {
                TESClassOldData olddata;
                apFile->GetChunkData(&olddata, sizeof(olddata));
                m_data.iServiceFlags = olddata.m_unk00;
                m_data.fBleedoutDefault = olddata.m_bleedoutDefault;
            } else {
                apFile->GetChunkData(&m_data, sizeof(m_data));
            }
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_TESClass_Load

// @f4 0x1405a3580  shared/tesforms/character/TESClass.cpp:202
void TESForm_SaveGame();

void TESClass_SaveGame(void)
{
    TESForm_SaveGame();
    return;
}

// @f4 0x1405a3590  shared/tesforms/character/TESClass.cpp:209
void TESForm_LoadGame();

void TESClass_LoadGame(void)
{
    TESForm_LoadGame();
    return;
}

// @f4 0x1405a35a0  shared/tesforms/character/TESClass.cpp:216
void TESForm_Revert();

void TESClass_Revert(void)
{
    TESForm_Revert();
    return;
}

// @f4 0x1405a35b0  shared/tesforms/character/TESClass.cpp:48
extern "C" void* GetComponentsTESClass(void* self, uint32_t type)
{
    if (type == 0x4E4C4643) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x20;
    }
    if (type == 0x43534443) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x30;
    }
    if (type == 0x53525043) {
        if (self == nullptr) {
            return nullptr;
        }
        return reinterpret_cast<uint8_t*>(self) + 0x58;
    }
    return nullptr;
}

// @f4 0x1405a35f0  shared/tesforms/character/TESClass.cpp:98
void* TESClass_lambda_3a4ecca3_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1405a3600  shared/tesforms/character/TESClass.cpp:95
namespace ns_TESClass_lambda_3a4ecca3_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int TESClass_lambda_3a4ecca3_operator_call(Object* apThis, unsigned __int64 arInfo)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0x58, arInfo, 0.0f);
	return BSContainer::Continue;
}
}   // namespace ns_TESClass_lambda_3a4ecca3_operator_call

// @f4 0x1405a3640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESClass_lambda_11c109ea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESClass_lambda_11c109ea_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESClass_lambda_11c109ea_operator_call

// @f4 0x1405a36d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESClass_lambda_2395e9a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESClass_lambda_2395e9a5_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESClass_lambda_2395e9a5_operator_call

// @f4 0x1405a36f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESClass_lambda_2395e9a5_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1405a3740  shared/ai/ActorValue.h:345
namespace ns_TESClass_lambda_9f8e891c_operator_call {
// The list update.  src: traced callee
extern "C" void BGSPropertySheet_SetPropertyValue(void* a1, void* a2, float a3);

// The owner.  src: reasoned name
struct Owner {
    void* m_pField0;   // +0x00
    void* m_pField8;   // +0x08
};

// The target.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x16c];
    volatile uint32_t m_uField16c;   // +0x16c
    uint32_t m_uField170;            // +0x170
};

// Updates the list when the target matches the owner's kind.  src: reasoned name
int TESClass_lambda_9f8e891c_operator_call(Owner* self, Target* apForm)
{
    if (apForm)
    {
        int kind = *(int*)self->m_pField0;
        if (kind == 0xa || apForm->m_uField170 == kind)
        {
            uint32_t v = apForm->m_uField16c;
            uint8_t bit = (uint8_t)(v >> 1) & 1;
            if (!bit)
            {
                void* p = *(void**)self->m_pField8;
                BGSPropertySheet_SetPropertyValue((char*)p + 0x58, apForm, 0.0f);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESClass_lambda_9f8e891c_operator_call

// @f4 0x1405a3790  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_3a4ecca3 {
struct AVItem
{
    unsigned char pad000[0x16c]; // 0x000
    unsigned int flags;          // 0x16c
    unsigned int type;           // 0x170

    bool IsDisabled() const
    {
        return ((flags >> 1) & 1) != 0;
    }
};

struct AVItemArray
{
    AVItem** data;               // 0x00
    unsigned char pad08[8];      // 0x08
    unsigned int size;           // 0x10

    bool empty() const
    {
        return size == 0;
    }

    AVItem** begin() const
    {
        return empty() ? 0 : data;
    }

    AVItem** end() const
    {
        return empty() ? 0 : data + size;
    }
};

struct AVList
{
    unsigned char pad000[0x438]; // 0x000
    AVItemArray values;          // 0x438
};

struct DataHandler
{
    unsigned char pad000[0x998]; // 0x000
    AVItemArray values;          // 0x998
};

struct Functor
{
    void* sheetOwner;            // 0x00
};

struct SheetOwner
{
    unsigned char pad000[0x58];  // 0x00
    void* sheet;                 // 0x58
};

extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

AVList* BSTSingletonImplicit_ActorValue_QInstance();
void BGSPropertySheet_SetPropertyValue(void* sheet, AVItem* item, double value);

void ActorValue_ForEachActorValue_lambda_3a4ecca3(const Functor& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVList* list = BSTSingletonImplicit_ActorValue_QInstance();
        AVItem** first = list->values.begin();
        AVItem** last = list->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (item)
                BGSPropertySheet_SetPropertyValue(&((SheetOwner*)arFunctor.sheetOwner)->sheet, item, 0.0);
        }
    }
    else
    {
        DataHandler* handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        AVItem** first = handler->values.begin();
        AVItem** last = handler->values.end();
        for (; first != last; ++first)
        {
            AVItem* item = *first;
            if (!item)
                continue;
            if (aeType != 10 && item->type != (unsigned int)aeType)
                continue;
            if (item->IsDisabled())
                continue;
            BGSPropertySheet_SetPropertyValue(&((SheetOwner*)arFunctor.sheetOwner)->sheet, item, 0.0);
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_3a4ecca3

// @f4 0x1405a3880  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f8e891c {
struct TESForm {
    uint8_t pad0[0x16c];
    uint32_t m16c;
    int32_t m170;
};

struct Object6 {
    uint8_t pad0[0x58];
    uint8_t m58;
};

struct Lambda {
    int32_t* m0;
    Object6** m8;
};

class FormArray {
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : entries; }
    TESForm** end() const { return empty() ? 0 : entries + count; }

    TESForm** entries;
    void* pad08;
    uint32_t count;
    uint32_t pad14;
};

class TESDataHandler {
public:
    void ForEachFormOfType(int aeType, Lambda& arFunc);

    uint8_t pad[0x68];
    FormArray pFormArrayA[159];
};

void BGSPropertySheet_SetPropertyValue(void*, void*, float);

void TESDataHandler::ForEachFormOfType(int aeType, Lambda& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
    {
        if (form != 0)
        {
            int type = *arFunc.m0;
            if (type == 0xa || form->m170 == type)
            {
                if ((((uint8_t)(form->m16c >> 1) & 1)) == 0)
                {
                    BGSPropertySheet_SetPropertyValue(&(*arFunc.m8)->m58, form, 0.0f);
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f8e891c

// @f4 0x1405a3920  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESClass_13_ctor {
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(13, this);
}
}   // namespace ns_ConcreteFormFactory_TESClass_13_ctor

// @f4 0x1405a3990  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESClass_13_dtor {
class TESClass;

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
ConcreteFormFactory<TESClass, 13>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESClass_13_dtor

// @f4 0x1405a3a20
namespace ns_ConcreteFormFactory_TESClass_13_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESClass_13_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESClass_13_vftable;
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESClass_13_scalar_deleting_dtor

// @f4 0x1405a3a90
namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESClass_13_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESClass; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESClass(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESClass_13_vftable;
    IFormFactory_UnregisterFormFactory(13);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_scalar_deleting_dtor

// @f4 0x1405a3b00
namespace ns_TESClass_scalar_deleting_dtor {
struct MemoryManager;
struct GameObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESClass_dtor(GameObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

GameObject* TESClass_scalar_deleting_dtor(GameObject* object, uint32_t flags)
{
    TESClass_dtor(object);
    if (flags & 1)
        FreeObject(object);
    return object;
}
}   // namespace ns_TESClass_scalar_deleting_dtor

// @f4 0x1405a3b60  shared/formcomponents/TESForm.h:210
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void TESClass_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_TESClass_13_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 112, 0, 0);
    if (result != 0) {
        TESClass_ctor(result);
    }
}

// @f4 0x1405a3bb0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESClass_13_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESClass;

const ENUM_FORM_ID kCLAS = static_cast<ENUM_FORM_ID>(0x0D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESClass, kCLAS>*)
{
    return kCLAS;
}
}   // namespace ns_ConcreteFormFactory_TESClass_13_GetFormID

// @f4 0x1405a3bc0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESClass_13_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESClass_13_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESClass_13_GetFormName

// @f4 0x1405a3bd0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_CATEGORY_TYPE kTESClassObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    static_cast<OBJECT_TYPE>(49), kTESClassObjectCategory> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESClassObjectFactory*)
{
    return kTESClassObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectCategory

// @f4 0x1405a3be0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectName

// @f4 0x1405a3bf0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESClass;

const OBJECT_TYPE kTESClassObjectType = static_cast<OBJECT_TYPE>(49);
typedef ConcreteObjectFormFactory<
    TESClass, static_cast<ENUM_FORM_ID>(0x0D),
    kTESClassObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESClassObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESClassObjectFactory*)
{
    return kTESClassObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClass_13_49_5_GetObjectType

// @f4 0x1429d5930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESClass {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESClass;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESClass(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESClass);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESClass

// @f4 0x1429d5940  shared/tesforms/character/TESClass.cpp:66
namespace ns_init_TESClassregister {
extern unsigned char TESClassregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESClass();

void init_TESClassregister()
{
    RegisterComponentAccessFunction_ctor(TESClassregister, 0xd, GetComponentsTESClass);
}
}   // namespace ns_init_TESClassregister

// @f4 0x1429d5960  shared/tesforms/character/TESClass.cpp:64
extern void* sClassFactory;
extern void* ConcreteObjectFormFactory_TESClass_13_49_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sClassFactory();
int atexit_atonexit(void (*apFunc)());

void init_sClassFactory()
{
	IFormFactory_RegisterFormFactory(0xd, &sClassFactory);
	sClassFactory = ConcreteObjectFormFactory_TESClass_13_49_5_vftable;
	atexit_atonexit(atexit_sClassFactory);
}

// @f4 0x142b6e210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESClass {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESClass()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESClass
