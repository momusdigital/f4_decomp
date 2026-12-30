// Functions of shared/tesforms/objects/BGSMod_Object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "NiExtraData.h"
#include <new>
#include <typeinfo>
#include <intrin.h>
#include "shared/BGSTypedKeywordValue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "ENUM_FORM_ID.h"
#include "MemoryManager.h"
#include "shared/BGSLocalizedString.h"
#include "BSExtraData.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/TaskQueueInterface.h"
#include "types/BaseExtraList.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESObject.h"
#include "types/BGSTransform.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/NiNode.h"
#include "types/TESModel.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x1402f1550  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSMod_Object_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1402f1570  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSMod_Object_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSMod_Object_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1402f15b0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSMod_Object_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1402f15c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Object_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Object_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Object_lambda_3917b636_operator_call

// @f4 0x1402f1610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Object_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Object_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_4b841932_operator_call

// @f4 0x1402f1680  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSMod_Object_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1402f16e0  bsmain/Setting.h:728
namespace ns_BGSMod_Object_lambda_8070c6ed_operator_call {
// BGSMod_Object_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BGSMod_Object_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSMod_Object_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Object_lambda_8070c6ed_operator_call

// @f4 0x1402f1720  shared/tesforms/objects/BGSMod_Object.cpp:174
namespace ns_BGSMod_Attachment_GetComponentsOMOD {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Attachment {
// The first part of the class: up to the attach points.
class Mod : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    AttachParentArray attachParents;   // 0x98
};
}}

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041   // the attach parent points
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of an object modification, or null.
BaseFormComponent* GetComponentsOMOD(TESForm* apForm, unsigned int auiType)
{
    BGSMod::Attachment::Mod* const item = static_cast<BGSMod::Attachment::Mod*>(apForm);
    if (auiType == COMPONENT_ID_APPA)
        return &item->attachParents;
    return 0;
}
}   // namespace ns_BGSMod_Attachment_GetComponentsOMOD

// @f4 0x1402f1740  shared/tesforms/objects/BGSMod_Object.cpp:277
namespace ns_BGSMod_Attachment_Mod_Data_Load {
namespace BSStreamer
{
class ScrapAllocator {};

template <class A> class BaseT
{
public:
    char pad00[0x10];
    mutable const uint8_t* pCurrent;    // 0x10
    uint16_t usVersion;                 // 0x18
    char pad1a[6];
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
public:
    template <class T> const ScrapStreamer& operator>>(T& arValue) const
    {
        uint8_t* pDest = (uint8_t*)&arValue;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            pDest[i] = *pCurrent++;
        return *this;
    }
};
}


namespace BGSMod
{
namespace Container
{
struct Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);
    char pad00[0x18];
};
}

namespace Attachment
{
namespace Mod
{
struct Data : public Container::Data
{
    void Load(BSStreamer::ScrapStreamer& arStream);

    unsigned char cTargetFormType;           // 0x18
    unsigned char cMaxRank;                  // 0x19
    unsigned char cLvlsPerTierScaledOffset;  // 0x1a
    bool bOptional;                          // 0x1b
    bool bChildrenExclusive;                 // 0x1c
};

// src: PC_PDB_2019 0x1402f1740
void Data::Load(BSStreamer::ScrapStreamer& arStream)
{
    Container::Data::Load(arStream);
    if (arStream.usVersion < 52)
    {
        unsigned int uiUnused;
        arStream >> uiUnused;
    }
    if (arStream.usVersion >= 48)
    {
        arStream >> bOptional;
        arStream >> bChildrenExclusive;
    }
    if (arStream.usVersion >= 63)
    {
        unsigned int uitype = 0;
        arStream >> uitype;
        cTargetFormType = (unsigned char)TESForm::GetFormTypeFromFormString(uitype);
    }
    else if (arStream.usVersion >= 53)
    {
        arStream >> cTargetFormType;
    }
    if (arStream.usVersion >= 90)
        arStream >> cMaxRank;
    if (arStream.usVersion >= 107)
        arStream >> cLvlsPerTierScaledOffset;
}
}
}
}
}   // namespace ns_BGSMod_Attachment_Mod_Data_Load

// @f4 0x1402f1830  shared/tesforms/objects/BGSMod_Object.cpp:307
extern "C" void* BGSMod_Container_Data_GetSaveSize();
void* BGSMod_Attachment_Mod_Data_GetSaveSize() { return (char*)BGSMod_Container_Data_GetSaveSize() + 0x8; }

// @f4 0x1402f1850  shared/tesforms/objects/BGSMod_Object.cpp:196
namespace ns_BGSMod_Attachment_Mod_ctor_BGSMod_Object {

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void FormSlot1();
    uint8_t formState[0x12];
    uint8_t formType;
    uint8_t formTail[5];
};

class TESFullName {
public:
    TESFullName() throw() {}
    virtual ~TESFullName();
    BGSLocalizedString name;
};

class TESDescription {
public:
    TESDescription() throw();
    virtual ~TESDescription();
    uint8_t state[0x10];
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap() throw();
    virtual ~BGSModelMaterialSwap();
    uint8_t state[0x38];
};

class BGSAttachParentArray {
public:
    BGSAttachParentArray() throw();
    uint8_t state[0x18];
};

struct TKV2 {
    TKV2() throw() : value(0xffff) {}
    uint16_t value;
};

struct FilterArray {
    FilterArray() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace BGSMod {
class Container {
public:
    Container() throw() : data(0), count(0) {}
    void* data;
    uint32_t count;
    uint32_t pad;
};

namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap, public Container {
public:
    Mod() throw();
    virtual ~Mod();
    BGSAttachParentArray AttachParents;
    FilterArray FilterKeywords;
    TKV2 pAttachPoint;
    uint8_t cTargetFormType;
    uint8_t cMaxRank;
    uint8_t cLvlsPerTierScaledOffset;
    char cPriority;
    uint8_t flags;
};
}
}

// src: PC_PDB_2019 0x1402f1850
BGSMod::Attachment::Mod::Mod() throw()
{
    cTargetFormType = 0;
    cMaxRank = 0;
    flags &= 0xfc;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    formType = 0x90;
}
}   // namespace ns_BGSMod_Attachment_Mod_ctor_BGSMod_Object

// @f4 0x1402f1920  shared/tesforms/objects/BGSMod_Object.cpp:205
namespace ns_BGSMod_Attachment_Mod_ctor_Data {
struct AttachmentConfig;
class TESFileArray;
struct TESForm
{
    const void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
struct FullName
{
    const void* vtable;
    const char* name;
};
struct TESDescription
{
    const void* vtable;
    uint64_t textLocation;
    uint32_t DescriptionText;
};
struct Model
{
    const void* vtable;
    const char* path;
    void* textureHashes;
    void* materialHashes;
    void* alternateTextures;
    uint32_t alternateTextureCount;
    void* modelData;
    uint32_t modelFlags;
    void* materialSwaps;
    uint32_t materialSwapCount;
};
struct BGSAttachParentArray
{
    const void* vtable;
    void* pArray;
    uint32_t uiSize;
};
struct AttachmentData
{
    void* entries;
    uint32_t count;
    uint32_t includedModFlags;
    uint32_t targetType;
    uint16_t rank;

    void Initialize()
    {
        entries = 0;
        count = 0;
        targetType = 0xffff;
    }
};

struct Mod
{
    TESForm form;
    FullName fullName;
    TESDescription description;
    Model model;
    BGSAttachParentArray attachParents;
    AttachmentData data;
};

extern const void* TESFullName_vftable[];
extern const void* BGSMod_Attachment_Mod_vftable_TESForm[];
extern const void* BGSMod_Attachment_Mod_vftable_TESFullName[];
extern const void* BGSMod_Attachment_Mod_vftable_TESDescription[];
extern const void* BGSMod_Attachment_Mod_vftable_BGSModelMaterialSwap[];

void TESForm_ctor(TESForm* form);
void BGSLocalizedString_ctor(const char** name);
void TESDescription_ctor(TESDescription* description);
void BGSModelMaterialSwap_ctor(Model* model);
void BGSAttachParentArray_ctor(BGSAttachParentArray* parents);
void BGSMod_Attachment_Mod_Set(Mod* mod, const AttachmentConfig* config);

inline void InitializeModel(Model* model)
{
    BGSModelMaterialSwap_ctor(model);
    model->materialSwaps = 0;
    model->materialSwapCount = 0;
}

inline void ApplyConfig(Mod* mod, const AttachmentConfig* config)
{
    mod->data.rank = 0;
    mod->form.cFormType = 0x90;
    BGSMod_Attachment_Mod_Set(mod, config);
}

Mod* BGSMod_Attachment_Mod_ctor_Data(Mod* mod, const AttachmentConfig* arData)
{
    TESForm_ctor(&mod->form);
    mod->fullName.vtable = TESFullName_vftable;
    BGSLocalizedString_ctor(&mod->fullName.name);
    TESDescription_ctor(&mod->description);
    InitializeModel(&mod->model);
    mod->form.vtable = BGSMod_Attachment_Mod_vftable_TESForm;
    mod->fullName.vtable = BGSMod_Attachment_Mod_vftable_TESFullName;
    mod->description.vtable = BGSMod_Attachment_Mod_vftable_TESDescription;
    mod->model.vtable = BGSMod_Attachment_Mod_vftable_BGSModelMaterialSwap;
    BGSAttachParentArray_ctor(&mod->attachParents);
    mod->data.Initialize();
    ApplyConfig(mod, arData);
    return mod;
}
}   // namespace ns_BGSMod_Attachment_Mod_ctor_Data

// @f4 0x1402f1a10  shared/tesforms/objects/BGSMod_Object.cpp:214
namespace ns_BGSMod_Attachment_Mod_dtor {
extern "C" void BGSMod_Attachment_Mod_ClearData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BGSAttachParentArray_dtor(void* self);
extern "C" void BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" uint8_t BGSMod_Attachment_Mod_vftable_TESForm;
extern "C" uint8_t BGSMod_Attachment_Mod_vftable_TESFullName;
extern "C" uint8_t BGSMod_Attachment_Mod_vftable_TESDescription;
extern "C" uint8_t BGSMod_Attachment_Mod_vftable_BGSModelMaterialSwap;
extern "C" uint8_t BaseFormComponent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Mod {
    void* vtbl00;
    uint8_t unk08[0x18];
    void* vtbl20;
    uint8_t unk28[0x08];
    void* vtbl30;
    uint8_t unk38[0x10];
    void* vtbl48;
    uint8_t unk50[0x38];
    uint8_t unk88[0x10];
    uint8_t unk98[0x18];
    void* unk_b0;
    uint32_t unk_b8;
};

extern "C" void BGSMod_Attachment_Mod_dtor(Mod* self)
{
    self->vtbl00 = &BGSMod_Attachment_Mod_vftable_TESForm;
    self->vtbl20 = &BGSMod_Attachment_Mod_vftable_TESFullName;
    self->vtbl30 = &BGSMod_Attachment_Mod_vftable_TESDescription;
    self->vtbl48 = &BGSMod_Attachment_Mod_vftable_BGSModelMaterialSwap;
    BGSMod_Attachment_Mod_ClearData(self);
    void* rsi = self->unk_b0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
    self->unk_b0 = nullptr;
    self->unk_b8 = 0;
    BGSAttachParentArray_dtor(&self->unk98);
    BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(&self->unk88);
    BGSModelMaterialSwap_dtor(&self->vtbl48);
    void* rdi = &BaseFormComponent_vftable;
    self->vtbl30 = rdi;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtbl20 = rdi;
    TESForm_dtor(self);
}
}   // namespace ns_BGSMod_Attachment_Mod_dtor

// @f4 0x1402f1af0  shared/tesforms/objects/BGSMod_Object.cpp:223
namespace ns_BGSMod_Attachment_Mod_Set {
struct Data {
    uint8_t unk00[0x18];
    uint8_t cTargetFormType;
    uint8_t cMaxRank;
    uint8_t cLvlsPerTierScaledOffset;
    uint8_t bOptional;
    uint8_t bChildrenExclusive;
};

struct Mod {
    uint8_t unk00[0x88];
    uint8_t sub88[0x3A];
    uint8_t bC2;
    uint8_t bC3;
    uint8_t bC4;
    uint8_t unkC5;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    void Set(Data* arg);
};

extern void BGSMod_Container_Set(void* sub88, Data* arg);

// src: reasoned from disassembly
void Mod::Set(Data* arData) {
    BGSMod_Container_Set(sub88, arData);
    bit0 = arData->bOptional;
    bit1 = arData->bChildrenExclusive;
    bC2 = arData->cTargetFormType;
    bC3 = arData->cMaxRank;
    bC4 = arData->cLvlsPerTierScaledOffset;
}
}   // namespace ns_BGSMod_Attachment_Mod_Set

// @f4 0x1402f1b70  shared/tesforms/objects/BGSMod_Object.cpp:734
namespace ns_BGSMod_Attachment_Mod_CanBeUsedOnForm {
class BGSKeyword;
class TESObjectMISC;


class BGSKeywordForm : public BaseFormComponent {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* apInstanceData) const;
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kKeywordType_None = 0,
        kKeywordType_Component = 1,
        kKeywordType_ModAssociation = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

struct KeywordCallback {
    bool* pUsable;
    const BGSKeywordForm** ppKeywords;
    const ExtraDataList* pExtra;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    template <class Func>
    void ForEachKeyword(const Func& arFunc) const;
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};


namespace BGSMod {
    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}

class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

// TESForm::GetFormComponent (unbound in f4decomp_symbols.json)
void* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiChunkID);

struct ModIndexInner {
    bool* pUsable;
    const BGSMod::Attachment::Mod* pMod;
};

struct ModIndexOuter {
    bool* pFound;
    ModIndexInner* pInner;
};

struct ModIndexWrapper {
    ModIndexOuter* pOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda> (unbound lambda type)
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(const BGSObjectInstanceExtra* apExtra, ModIndexWrapper* apCallback);

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const;

private:
    BGSTypedKeywordValueArray<5>* GetModAssociationArray() const;

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

// src: PC_PDB_2019 0x1402f1b70
bool BGSMod::Attachment::Mod::CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtra) const {
    if (cTargetFormType == 0 || (apForm && apForm->cFormType == cTargetFormType)) {
        bool busable = true;
        BGSTypedKeywordValueArray<5>* pAssocs = GetModAssociationArray();
        if (pAssocs) {
            const BGSKeywordForm* pkeywords = BGSKeywordForm::GetFormAsKeywordForm(apForm);
            if (pkeywords) {
                pkeywords = pkeywords->GetInstanceKeywordData(arExtra.GetInstanceData());
                if (pkeywords) {
                    KeywordCallback kCallback;
                    kCallback.pUsable = &busable;
                    kCallback.ppKeywords = &pkeywords;
                    kCallback.pExtra = &arExtra;
                    pAssocs->ForEachKeyword(kCallback);
                }
            }
        }

        if (busable) {
            if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex) && apForm) {
                const BGSObjectInstanceExtra* pObjInst =
                    static_cast<const BGSObjectInstanceExtra*>(arExtra.GetExtraData(0x35));
                BGSAttachParentArray* pAttachParents =
                    static_cast<BGSAttachParentArray*>(TESForm_GetFormComponent_2(apForm, 0x41505041));
                if (pAttachParents &&
                    pAttachParents->Keywords.HasKeyword(
                        BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kKeywordType_ModAssociation, pAttachPoint.usKeywordIndex))) {
                    return true;
                }
                busable = false;
                if (pObjInst) {
                    ModIndexInner kInner = { &busable, this };
                    bool bFound = false;
                    ModIndexOuter kOuter = { &bFound, &kInner };
                    ModIndexWrapper kWrapper = { &kOuter };
                    BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(pObjInst, &kWrapper);
                    return busable;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_BGSMod_Attachment_Mod_CanBeUsedOnForm

// @f4 0x1402f1ce0  shared/tesforms/objects/BGSMod_Object.cpp:798
namespace ns_BGSMod_Attachment_Mod_GetFilterChance {
// src: PC_PDB_2019 class and member names
class BGSKeyword : public TESForm {
public:
    enum KeywordType {
        kObjectModAssociation = 4 // src: reasoned from the mod filter's keyword type
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};

struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;
};



namespace BSResource {
    struct ID;
}




// src: PC_PDB_2019 typed keyword containers
template <unsigned int Type>
class BGSTypedKeywordValue {
public:
    unsigned short index;
};

template <unsigned int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* values;
    unsigned int size;

    // src: PC_PDB_2019 0x1402f4910
    template <class Visitor>
    void ForEachKeyword(const Visitor& visit) const
    {
        for (unsigned int index = 0; index < size; ++index) {
            BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(
                static_cast<BGSKeyword::KeywordType>(Type), values[index].index);
            if (!visit(keyword)) {
                break;
            }
        }
    }
};

class BGSAttachParentArray : public BaseFormComponent {
    BGSTypedKeywordValueArray<2> parents;
};

namespace BGSMod {
    class Container {
        void* propertyData;
        unsigned int propertyCount;
        unsigned int attachmentCount;
    };

    namespace Attachment {
        // src: PC_PDB_2019 class layout
        class Mod : public TESForm, public TESFullName, public TESDescription,
                    public BGSModelMaterialSwap, public Container {
        public:
            unsigned int GetFilterChance(const INSTANCE_FILTER& arFilter,
                                         const Mod* apParentMod,
                                         bool& arbOutDefault) const;

        private:
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;
        };
    }
}

// src: reasoned from the captures for ForEachKeywordChance
struct FilterChanceVisitor {
    const BGSMod::Attachment::Mod* mod;
    unsigned int* chance;
    bool* done;
    const BGSMod::Attachment::Mod* const* parentMod;

    FilterChanceVisitor(const BGSMod::Attachment::Mod* mod, unsigned int& chance, bool& done,
                        const BGSMod::Attachment::Mod*& parentMod)
        : mod(mod), chance(&chance), done(&done), parentMod(&parentMod)
    {
    }
};

extern "C" void INSTANCE_FILTER_ForEachKeywordChance_lambda_92c7de05(const INSTANCE_FILTER& filter, const FilterChanceVisitor& visitor);
extern "C" unsigned int BGSMod_Attachment_iDefaultObjectModKeywordChance_uValue_str;

// src: PC_PDB_2019 0x1402f1ce0
unsigned int BGSMod::Attachment::Mod::GetFilterChance(const INSTANCE_FILTER& arFilter,
                                                     const Mod* apParentMod,
                                                     bool& arbOutDefault) const
{
    const unsigned int noChance = UINT32_MAX; // src: reasoned from the default case
    unsigned int uichance = noChance;

    FilterKeywords.ForEachKeyword([&arFilter, &uichance](BGSKeyword* keyword) {
        const unsigned int requiredKeywordFlag = 15; // src: reasoned from the rejection check
        if (keyword && (static_cast<unsigned char>(keyword->iFormFlags >> requiredKeywordFlag) & 1) &&
            arFilter.GetKeywordChance(keyword) == 0) {
            uichance = 0;
        }

        return uichance != 0;
    });

    if (uichance != 0) {
        bool bdone = false;
        INSTANCE_FILTER_ForEachKeywordChance_lambda_92c7de05(arFilter, FilterChanceVisitor(this, uichance, bdone, apParentMod));
    }

    if (uichance == noChance) {
        uichance = BGSMod_Attachment_iDefaultObjectModKeywordChance_uValue_str;
        arbOutDefault = true;
    } else {
        arbOutDefault = false;
    }

    return uichance;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetFilterChance

// @f4 0x1402f1dd0  shared/tesforms/objects/BGSMod_Object.cpp:969
namespace ns_BGSMod_Attachment_Mod_GetLooseMod {
// src: RTTI (class key)
class TESObjectMISC;
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its loose item hash table.  src: reasoned (key, value, next: 24 bytes)
struct LooseModEntry {
    const BGSMod::Attachment::Mod* key;
    TESObjectMISC* value;
    LooseModEntry* next;
};

// A hash table from mod to its loose item.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct LooseModMap {
    LooseModEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        LooseModEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    LooseModEntry* sentinel;
    uint64_t pad20;
    LooseModEntry* entries;
};

// The mod to its loose item table.  src: reasoned (read by the getter below)
extern LooseModMap BGSMod_Attachment_AllLooseModMap;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    TESObjectMISC* GetLooseMod() const;
};
}
}

// The loose (inventory) item of this mod, or none.  src: modding community (Buffout 4 PDB)
TESObjectMISC* BGSMod::Attachment::Mod::GetLooseMod() const
{
    TESObjectMISC* result = 0;
    LooseModEntry* entry = BGSMod_Attachment_AllLooseModMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetLooseMod

// @f4 0x1402f1e50  shared/tesforms/objects/BGSMod_Object.cpp:978
namespace ns_BGSMod_Attachment_Mod_SetLooseMod {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESObjectMISC;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

typedef BSTScatterTableTraits<const BGSMod::Attachment::Mod*, TESObjectMISC*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSMod::Attachment::Mod*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSMod::Attachment::Mod*, TESObjectMISC*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    LooseModTraits;

extern BSTScatterTable<LooseModTraits> BGSMod_Attachment_AllLooseModMap_at_8;        // object mod -> loose mod item

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019
        class Mod
        {
        public:
            void SetLooseMod(TESObjectMISC* apMod);
        };
    }
}

// src: PC_PDB_2019 0x1402f1e50
void BGSMod::Attachment::Mod::SetLooseMod(TESObjectMISC* apMod)
{
    if (!apMod)
        BGSMod_Attachment_AllLooseModMap_at_8.Remove(this);
    else
        BGSMod_Attachment_AllLooseModMap_at_8.SetAt(this, apMod);
}
}   // namespace ns_BGSMod_Attachment_Mod_SetLooseMod

// @f4 0x1402f1fb0  shared/tesforms/objects/BGSMod_Object.cpp:661
namespace ns_BGSMod_Attachment_Mod_GetHighResOrFirstPersonModelName {
extern uint32_t TESModelDB_ExistsIn(uint64_t);
extern uint32_t BGSMod_Attachment_Mod_GetHighResLODModel(uint64_t, uint64_t, uint32_t);
extern uint32_t BGSMod_Attachment_Mod_GetFirstPersonModel(uint64_t, uint64_t, uint32_t);

char BGSMod_Attachment_Mod_GetHighResOrFirstPersonModelName(uint64_t self,bool abFirstPerson,int64_t apOutModelNameBuffer,uint32_t auiOutModelNameBufferSize)
{
  char value1;

  if (apOutModelNameBuffer != 0) {
    if (((abFirstPerson != '\0') && (value1 = BGSMod_Attachment_Mod_GetFirstPersonModel((uint64_t)(self), (uint64_t)(apOutModelNameBuffer), (uint32_t)(auiOutModelNameBufferSize)), value1 != '\0')) &&
       (value1 = TESModelDB_ExistsIn((uint64_t)(apOutModelNameBuffer)), value1 != '\0')) {
      return value1;
    }
    value1 = BGSMod_Attachment_Mod_GetHighResLODModel((uint64_t)(self), (uint64_t)(apOutModelNameBuffer), (uint32_t)(auiOutModelNameBufferSize));
    if (value1 != '\0') {
      value1 = TESModelDB_ExistsIn((uint64_t)(apOutModelNameBuffer));
      return value1;
    }
  }
  return '\0';
}
}   // namespace ns_BGSMod_Attachment_Mod_GetHighResOrFirstPersonModelName

// @f4 0x1402f2030  shared/tesforms/objects/BGSMod_Object.cpp:883
namespace ns_BGSMod_Attachment_Mod_GetHighResLODModel {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).


struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};

struct TESDescription : BaseFormComponent
{
    char pad08[0x10];
};

struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};


template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int BSFixedString_QLength(const BSFixedString* a_string);  // BSFixedString::QLength
const char* BSFixedString_QString(const BSFixedString* a_string);   // BSFixedString::QString
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FilePathUtilities_SplitExt(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int BSsprintf_char_uint64(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString BGSMod_Attachment_HighResLODSuffix;  // BGSMod::Attachment::FirstPersonSuffix
extern const char str_empty[];   // ""
extern const char str_s_s_s[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char BGSMod_Attachment_Mod_GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::BGSMod_Attachment_Mod_GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize)
{
    if (BSFixedString_QLength(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&filenameWithExtension, this->GetModel(), 0);
        FilePathUtilities_SplitExt(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = str_empty;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = BSFixedString_QString(&BGSMod_Attachment_HighResLODSuffix);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        BSsprintf_char_uint64(asBuffer, auiBufferSize, str_s_s_s, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetHighResLODModel

// @f4 0x1402f2150  shared/tesforms/objects/BGSMod_Object.cpp:907
namespace ns_BGSMod_Attachment_Mod_GetFirstPersonModel {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).


struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};


struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};


template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int BSFixedString_QLength(const BSFixedString* a_string);  // BSFixedString::QLength
const char* BSFixedString_QString(const BSFixedString* a_string);   // BSFixedString::QString
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FilePathUtilities_SplitExt(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int BSsprintf_char_uint64(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString BGSMod_Attachment_FirstPersonSuffix;  // BGSMod::Attachment::FirstPersonSuffix
extern const char str_empty[];   // ""
extern const char str_s_s_s[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize)
{
    if (BSFixedString_QLength(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&filenameWithExtension, this->GetModel(), 0);
        FilePathUtilities_SplitExt(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = str_empty;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = BSFixedString_QString(&BGSMod_Attachment_FirstPersonSuffix);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        BSsprintf_char_uint64(asBuffer, auiBufferSize, str_s_s_s, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetFirstPersonModel

// @f4 0x1402f2270  shared/tesforms/objects/BGSMod_Object.cpp:250
namespace ns_BGSMod_Attachment_Mod_InitializeData {
struct Mod;

#pragma pack(push, 1)
struct Mod
{
	char pad00[0xc2];
	unsigned int uc2;
	unsigned char uc6;
};
#pragma pack(pop)

void BGSMod_Attachment_Mod_InitializeData(Mod* apThis)
{
	apThis->uc6 = apThis->uc6 & 0xfc;
	apThis->uc2 = 0;
}
}   // namespace ns_BGSMod_Attachment_Mod_InitializeData

// @f4 0x1402f2290  shared/tesforms/objects/BGSMod_Object.cpp:258
namespace ns_BGSMod_Attachment_Mod_ClearData {
// src: PC_PDB_2019 0x1402f2290
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};
extern MemoryManager MemoryManager_Instance_cbuffer; // MemoryManager::GetSingleton()::cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // MemoryManager::GetSingleton()::uiinitFence
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32 { void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed); }


template <int N> struct BGSTypedKeywordValue { unsigned short usIndex; };
template <int N> struct BGSTypedKeywordValueArray
{
    static void Free(void* apData) { MemoryManager::GetSingleton().Deallocate(apData, false); }
    void Clear()
    {
        Free(pData);
        pData = 0;
        uiSize = 0;
    }
    BGSTypedKeywordValue<N>* pData; // +0x00
    unsigned int uiSize;            // +0x08
};

namespace BGSMod { namespace Attachment {

class Mod;

// the global mod association map (a BSTHashMap<const Mod*, ...>), bound field by field
struct ModMapEntry
{
    const Mod* pKey;
    void* pValue;
    ModMapEntry* pNext;
};
extern unsigned int BGSMod_Attachment_AllLooseModMap_uiSize;              // capacity
extern unsigned int BGSMod_Attachment_AllLooseModMap_uiFree;              // free count
extern ModMapEntry* BGSMod_Attachment_AllLooseModMap_pTerminator;    // end-of-chain sentinel
extern ModMapEntry* BGSMod_Attachment_AllLooseModMap_pTable;    // entries

static __forceinline void RemoveModAssociation(const Mod* apKey)
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)apKey, 0);
    if (!BGSMod_Attachment_AllLooseModMap_pTable)
        return;
    ModMapEntry* pEntry = &BGSMod_Attachment_AllLooseModMap_pTable[uiCRC & (BGSMod_Attachment_AllLooseModMap_uiSize - 1)];
    if (!pEntry->pNext)
        return;
    ModMapEntry* pPrev = 0;
    do
    {
        if (pEntry->pKey == apKey)
        {
            ModMapEntry* pNext = pEntry->pNext;
            if (pNext == BGSMod_Attachment_AllLooseModMap_pTerminator)
            {
                if (pPrev)
                    pPrev->pNext = BGSMod_Attachment_AllLooseModMap_pTerminator;
                pEntry->pNext = 0;
            }
            else
            {
                pEntry->pNext = 0;
                memcpy_s(pEntry, sizeof(ModMapEntry), pNext, sizeof(ModMapEntry));
                pNext->pNext = 0;
            }
            ++BGSMod_Attachment_AllLooseModMap_uiFree;
            return;
        }
        pPrev = pEntry;
        pEntry = pEntry->pNext;
    } while (pEntry != BGSMod_Attachment_AllLooseModMap_pTerminator);
}

class Mod : public TESForm
{
public:
    virtual void ClearData();
private:
    void FreeModAssociationArray() const;
public:
    char pad20[0x90];
    BGSTypedKeywordValueArray<4> FilterKeywords; // +0xb0
    BGSTypedKeywordValue<2> pAttachPoint;        // +0xc0
    unsigned char cTargetFormType;               // +0xc2
    unsigned char cMaxRank;                      // +0xc3
    unsigned char cLvlsPerTierScaledOffset;      // +0xc4
    char cPriority;                              // +0xc5
    bool bOptional : 1;                          // +0xc6
    bool bChildrenExclusive : 1;
};

void Mod::ClearData()
{
    bOptional = false;
    bChildrenExclusive = false;
    pAttachPoint.usIndex = 0xffff;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    FreeModAssociationArray();
    RemoveModAssociation(this);
    FilterKeywords.Clear();
    TESForm::ClearData();
}

} }
}   // namespace ns_BGSMod_Attachment_Mod_ClearData

// @f4 0x1402f23b0  shared/tesforms/objects/BGSMod_Object.cpp:319
namespace ns_BGSMod_Attachment_Mod_Load {
class BSFile;
struct TESFile
{
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    unsigned char threadFileMap[0x30];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char filename[260];
    char directory[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    uint32_t m_currentform_form;
    uint32_t m_currentform_length;
    uint32_t m_currentform_flags;
    uint32_t m_currentform_iFormID;
    uint32_t m_currentform_iVersionControl;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

struct FormDataBuffer
{
    unsigned char* data;
    uint32_t size;
    unsigned char* cursor;
    uint16_t version;
};

struct FormConfig
{
    void* keywords;
    uint64_t keywordStorage;
    struct Attachments {
        uint32_t storage, count;
        Attachments() : storage(0), count(0) {}
    } attachments;
    uint8_t flags;
    uint8_t category;
    uint8_t subtype;
    uint8_t hasKeywords;
    uint8_t hasAttachments;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct KeywordData
{
    void* keywords;
    uint32_t count;
};

struct BGSAttachParentArray
{
    void* parents;
    uint32_t count;
    uint32_t capacity;
    void* parentNames;
};

struct TemplateData
{
    void* templates;
    uint32_t count;
    uint32_t capacity;
};

struct ObjectData
{
    uint16_t types;
    uint8_t category;
    uint8_t soundType;
    uint8_t attachmentType;
    uint8_t templateFlags;
    uint8_t stateFlags;
};

struct Mod : ObjectForm, FullNameComponent, DescriptionComponent, ModelComponent
{
    KeywordData keywords;
    BGSAttachParentArray attachParents;
    TemplateData templates;
    ObjectData objectData;

    bool BGSMod_Attachment_Mod_Load(TESFile* file);
};

extern __declspec(thread) int32_t etMemContextS;

void TESForm_LoadForm(Mod*, TESFile*);
void TESForm_SetInitialized(Mod*, bool);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_uint(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(Mod*, TESFile*);
void TESDescription_LoadDescriptionData(DescriptionComponent*, TESFile*);
void BSStreamer_ScrapAllocator_Allocate(FormDataBuffer*);
void BSStreamer_ScrapAllocator_Free(FormDataBuffer*);
void BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(KeywordData*);
void BGSMod_Attachment_Mod_Data_Load(FormConfig*, FormDataBuffer*);
void BGSMod_Attachment_Mod_Set(Mod*, FormConfig*);
void BGSTypedKeywordValue_2_Load_BSStreamer(ObjectData*, FormDataBuffer*, Mod*);
void BGSAttachParentArray_Load_BSStreamer(BGSAttachParentArray*, FormDataBuffer*, Mod*);
void BGSMod_Container_LoadMods(KeywordData*, FormDataBuffer*);
void TESModel_LoadModelChunk(ModelComponent*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, TESFile*);
void* BGSMod_Attachment_Mod_AddModAssociationArray(Mod*);
void BGSTypedKeywordValueArray_5_LoadData(void*, TESFile*, Mod*);
void BGSMod_Attachment_Mod_SetLooseMod(Mod*, uint64_t);
void BGSTypedKeywordValueArray_4_LoadData(TemplateData*, TESFile*, Mod*);
void BGSTypedKeywordValue_2_Load_uint(ObjectData*, uint32_t, Mod*);
void BGSAttachParentArray_Load_TESFile(BGSAttachParentArray*, TESFile*, Mod*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(Mod*, TESFile*);

enum SubrecordType
{
    kVMAD = 0x44414d56,
    kDESC = 0x43534544,
    kMODC = 0x43444f4d,
    kDATA = 0x41544144,
    kNAM1 = 0x314d414e,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kFULL = 0x4c4c5546,
    kMNAM = 0x4d414e4d,
    kLNAM = 0x4d414e4c,
    kFNAM = 0x4d414e46,
    kANAM = 0x4d414e41,
    kPNAM = 0x4d414e50,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool Mod::BGSMod_Attachment_Mod_Load(TESFile* apFile)
{
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(apFile);


    typedef void (*ReadComponent)(Mod*, TESFile*);
    typedef void (*SetEditorID)(Mod*, const char*);
    typedef void* (*GetObjectTemplate)(Mod*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, apFile);
            break;
        case kDESC:
            TESDescription_LoadDescriptionData(this, apFile);
            break;
        case kMODC: {
            float fval = 0.0f;
            TESFile_GetChunkData_uint(apFile, &fval, sizeof(fval));
            static_cast<ModelComponent*>(this)->colorRemapScale = fval;
            break;
        }
        case kDATA: {
            const uint32_t size = apFile->m_actualChunkSize;
            if (size > 4) {
                FormDataBuffer stream;
                stream.size = size;
                BSStreamer_ScrapAllocator_Allocate(&stream);
                stream.cursor = stream.data;
                stream.version = apFile->m_currentform_sFormVersion;
                TESFile_GetChunkData_uint(apFile, stream.data, stream.size);
                if (apFile->m_currentform_sFormVersion < 53)
                    stream.cursor += 4;
                BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(&keywords);
                FormConfig config = {0, 0, FormConfig::Attachments(), 43, 0, 0, 0, 0};
                BGSMod_Attachment_Mod_Data_Load(&config, &stream);
                BGSMod_Attachment_Mod_Set(this, &config);
                BGSTypedKeywordValue_2_Load_BSStreamer(&objectData, &stream, this);
                BGSAttachParentArray_Load_BSStreamer(&attachParents, &stream, this);
                BGSMod_Container_LoadMods(&keywords, &stream);
                BSStreamer_ScrapAllocator_Free(&stream);
            }
            break;
        }
        case kNAM1:
            TESFile_GetChunkData_uint(apFile, &objectData.templateFlags, sizeof(objectData.templateFlags));
            break;
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            TESModel_LoadModelChunk(this, apFile);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, apFile);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
            char* name = static_cast<char*>(buffer.data);
            TESFile_GetChunkData_uint(apFile, name, apFile->m_actualChunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            context.Leave();
            break;
        }
        case kFULL:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case kMNAM:
            BGSTypedKeywordValueArray_5_LoadData(BGSMod_Attachment_Mod_AddModAssociationArray(this), apFile, this);
            break;
        case kLNAM: {
            uint64_t linkedID = 0;
            uint32_t formID = 0;
            if (TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID)))
                linkedID = formID;
            BGSMod_Attachment_Mod_SetLooseMod(this, linkedID);
            break;
        }
        case kFNAM:
            BGSTypedKeywordValueArray_4_LoadData(&templates, apFile, this);
            break;
        case kANAM: {
            uint32_t attachmentID = 0;
            TESFile_GetChunkData_uint(apFile, &attachmentID, sizeof(attachmentID));
            BGSTypedKeywordValue_2_Load_uint(&objectData, attachmentID, this);
            break;
        }
        case kPNAM:
            BGSAttachParentArray_Load_TESFile(&attachParents, apFile, this);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                BGSMod_Template_Items_Load(objectTemplate, apFile);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            TESFile_GetChunkData_uint(apFile, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }

    return true;
}
}   // namespace ns_BGSMod_Attachment_Mod_Load

// @f4 0x1402f2890  shared/tesforms/objects/BGSMod_Object.cpp:106
namespace ns_BGSMod_Attachment_Mod_InitItemImpl {
class TESFile;  // src: RTTI
class TESObjectMISC;

void SetDwordBitAt10Mask8(uint32_t* a_object, bool a_set);

class TESForm  // src: RTTI
{
public:
	virtual ~TESForm();

	TESFile* GetFile(int32_t a_index);
	static void AddCompileIndex(uint32_t& a_formID, TESFile* a_file);
	static TESForm* GetFormByNumericID(uint32_t a_formID);

	uint64_t SourceFiles_pArray;      // 08
	uint32_t formFlags;  // 10
	uint32_t formID;     // 14
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod;
	}

	class Container  // src: RTTI
	{
		friend class Attachment::Mod;

	protected:
		void Init(TESForm* a_owner);
	};
}

class TESObjectMISC : public TESForm  // src: RTTI
{
public:
	void SetDefaultMod(BGSMod::Attachment::Mod* a_mod);
};

class TESFullName  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
	virtual void GetFullNameLength();
	virtual void GetFullName(uint32_t a_arg);  // 40

	BSFixedString fullName;  // 08
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod : public TESForm  // src: RTTI
		{
		public:
			TESObjectMISC* GetLooseMod() const;
			void SetLooseMod(TESObjectMISC* a_misc);
			void InitItemImpl();

			bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
			bool HasNameFlag() const { return ((formFlags >> 7) & 1) != 0; }

			uint8_t     unk18[0x30];
			TESFullName name;       // 48
			uint8_t     unk58[0x30];
			Container   container;  // 88
		};
	}
}

void BGSMod::Attachment::Mod::InitItemImpl()
{
	if (IsInitialized())
		return;
	container.Init(this);
	TESObjectMISC* looseMod = GetLooseMod();
	if (looseMod) {
		uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(looseMod));
		if (uitempint) {
			AddCompileIndex(uitempint, GetFile(-1));
			looseMod = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(uitempint));
		}
		if (looseMod) {
			looseMod->formFlags |= 0x80;
			looseMod->SetDefaultMod(this);
		}
		SetLooseMod(looseMod);
	}
	if (HasNameFlag() && name.fullName.QLength())
		name.GetFullName(0);
	SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
}
}   // namespace ns_BGSMod_Attachment_Mod_InitItemImpl

// @f4 0x1402f2980  shared/tesforms/objects/BGSMod_Object.cpp:991
namespace ns_BGSMod_Attachment_Mod_CalculateRankForPlayerMadeMod {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return (size == 0) ? NULL : static_cast<T*>(data); }
    T* end() const { return (size == 0) ? NULL : static_cast<T*>(data) + size; }
};


namespace BGSMod {
    namespace Template {
        class Items : public BaseFormComponent {
        public:
            void* aData[3];
        };
    }

    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}


class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short sBoundMin[3];
        short sBoundMax[3];
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};


struct BSString {
    const char* pData;
    unsigned short usLen;
    unsigned short usMaxLen;
};

class TESGlobal : public TESForm {
public:
    BSString FormEditorID;
    float fValue;
};

class BGSListForm : public TESForm {
public:
    TESForm* GetItemAtIndex(unsigned int auiIndex);
    unsigned int QSizeOfArray() const;

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};


class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod);

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

extern BGSListForm* ModCreationSkillKeywordList_pForm;
extern BGSListForm* ModCreationSkillGlobalList_pForm;
extern const unsigned int iLootJoyMaxRankDefault_uValue_str;

// src: PC_PDB_2019 0x1402f2980
unsigned char BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod) {
    unsigned int uiRank = 0;
    BGSListForm* pKeywordList = ModCreationSkillKeywordList_pForm;
    BGSListForm* pGlobalList = ModCreationSkillGlobalList_pForm;

    if (pKeywordList && pGlobalList && pKeywordList->QSizeOfArray() == pGlobalList->QSizeOfArray()) {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(const_cast<TESBoundObject*>(&arObject));
        unsigned int uiIndex = 0;
        TESForm** pIt = pKeywordList->ArrayOfForms.begin();
        TESForm** pEnd = pKeywordList->ArrayOfForms.end();
        for (; pIt != pEnd; ++pIt, ++uiIndex) {
            TESForm* pForm = *pIt;
            if (pForm && pForm->cFormType == 4) {
                BGSKeyword* pKeyword = static_cast<BGSKeyword*>(pForm);
                TESForm* pGlobalForm = pGlobalList->GetItemAtIndex(uiIndex);
                if (pGlobalForm && pGlobalForm->cFormType == 0xB) {
                    if (pKeywordForm && pKeywordForm->HasKeyword(pKeyword, NULL)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    } else if (arMod.FilterKeywords.HasKeyword(pKeyword)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    }
                }
            }
        }
    }

    unsigned int uiMax = (uiRank < iLootJoyMaxRankDefault_uValue_str) ? uiRank : iLootJoyMaxRankDefault_uValue_str;
    return static_cast<unsigned char>((uiMax > 1) ? uiMax : 1);
}
}   // namespace ns_BGSMod_Attachment_Mod_CalculateRankForPlayerMadeMod

// @f4 0x1402f2ac0  shared/tesforms/objects/BGSMod_Object.cpp:1031
uint64_t TESDataHandler_ForEachFormOfType_lambda_6a926313(uint64_t, uint32_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BGSMod_Attachment_Mod_FindModsForLooseMod(uint64_t apLooseMod, uint64_t arModA)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    if (apLooseMod == 0) {
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apLooseMod + 0x1a);
    if (value1 != 0x23) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apLooseMod + 0x10);
    if ((static_cast<uint8_t>((value2 >> 7)) & 1) == 0) {
        return;
    }
    localState1.value1 = apLooseMod;
    const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    localState1.value2 = arModA;
    TESDataHandler_ForEachFormOfType_lambda_6a926313(value4, OMOD_ID, reinterpret_cast<uintptr_t>(&localState1));
    return;
}

// @f4 0x1402f2b10  shared/tesforms/objects/BGSMod_Object.cpp:1073
namespace ns_BGSMod_Attachment_Mod_CalculateModRank {
template <class First, class Second> struct BSTTuple;

// src: reasoned, object template component lookup by chunk ID.
extern "C" BaseFormComponent* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int auiSignature);

namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12de0
    int Int(int aiMin, int aiMax);
}

// src: reasoned, default tier spacing, spacing increment, roll widths, and rank limit.
extern "C" unsigned int iLootJoyLevelsPerTier_uValue_str;
extern "C" unsigned char iLootJoyLvlsPerTierScaledOffset_uValue_str;
extern "C" SETTING_VALUE iLootJoyStandardTiersAllowedBelow_uValue_str;
extern "C" SETTING_VALUE iLootJoyEpicTiersAllowedBelow_uValue_str;
extern "C" unsigned char iLootJoyMaxRankDefault_uValue_str;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{};

// src: PC_PDB_2019, instance filter layout.
struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int>> KeywordChanceA;
};


class BGSAttachParentArray : public BaseFormComponent
{
    BGSKeyword** pKeywords;
    unsigned int uiKeywordCount;
};


template <int Kind>
class BGSTypedKeywordValueArray
{
    BGSTypedKeywordValue<Kind>* pKeywords;
    unsigned int uiKeywordCount;
};

namespace BGSMod
{
    // src: reasoned, attachment and property data for a mod container.
    class Container
    {
        struct Data;
        Data* pData;
        TESForm* pForm;
    };

    namespace Attachment
    {
        // src: PC_PDB_2019, Mod layout.
        class Mod : public TESForm,
                    public TESFullName,
                    public TESDescription,
                    public BGSModelMaterialSwap,
                    public Container
        {
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;

        public:
            static unsigned char CalculateModRank(
                TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic);
        };
    }
}

// src: reasoned, level threshold obtained by summing the tier lengths.
static inline unsigned int GetLevelThreshold(
    unsigned char acRank, int aiLevelsPerTier, unsigned char acScaledOffset)
{
    unsigned int uiThreshold = 0;
    unsigned char cRank = acRank;
    if (acRank > 1)
        uiThreshold = aiLevelsPerTier * (acRank - 1);
    if (acRank > 2)
    {
        do
        {
            uiThreshold += acScaledOffset * (cRank-- - 2);
        } while (cRank > 2);
    }
    return uiThreshold;
}

// src: reasoned, random rank within the tiers below the limit, at least 1.
static inline unsigned char RollRank(unsigned char cRankLimit, unsigned char cTiers)
{
    if (cTiers != 0 && cRankLimit != 0)
    {
        const unsigned char cRoll = static_cast<unsigned char>(BSRandom::Int(cRankLimit - cTiers, cRankLimit) + 1);
        if (cRoll > 1)
            return cRoll;
    }
    return 1;
}

// src: PC_PDB_2019 0x1402f2b10
unsigned char BGSMod::Attachment::Mod::CalculateModRank(
    TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic)
{
    unsigned char cResult = 1;
    // src: modding community, form flag for a non-playable object mod.
    if (!(static_cast<unsigned char>(arMod.iFormFlags >> 7) & 1))
    {
        const BaseFormComponent* pComponent = apForm ? TESForm_GetFormComponent_2(apForm, 'TJBO') : 0;
        unsigned int uiLevel = arFilter.uiLevelOverride;
        if (!pComponent || arFilter.cTierStartLevel == 0 || uiLevel >= arFilter.cTierStartLevel)
        {
            if (pComponent)
                uiLevel -= arFilter.cTierStartLevel;

            unsigned char cAltLevels = arFilter.cAltLevelsPerTier;
            int iPerTier = iLootJoyLevelsPerTier_uValue_str;
            if (cAltLevels != 0)
                iPerTier = cAltLevels;

            unsigned char cScaledOffset = iLootJoyLvlsPerTierScaledOffset_uValue_str;
            unsigned char cMaxRank = iLootJoyMaxRankDefault_uValue_str;
            if (arMod.cLvlsPerTierScaledOffset != 0)
                cScaledOffset = arMod.cLvlsPerTierScaledOffset;
            if (arMod.cMaxRank != 0)
                cMaxRank = arMod.cMaxRank;

            if (cMaxRank != 0)
            {
                unsigned int uiThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                if (uiThreshold > uiLevel)
                {
                    unsigned int uiRankThreshold;
                    do
                    {
                        if (cMaxRank == 0)
                            break;
                        --cMaxRank;
                        uiRankThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                    } while (uiRankThreshold > uiLevel);
                }
            }

            unsigned int uiTiersBelow = iLootJoyStandardTiersAllowedBelow_uValue_str.i;
            unsigned char cRankLimit = cMaxRank <= 1 ? 1 : cMaxRank;
            if (abEpic)
                uiTiersBelow = iLootJoyEpicTiersAllowedBelow_uValue_str.i;

            unsigned char cTiers = cRankLimit;
            if (static_cast<unsigned char>(uiTiersBelow) < cRankLimit)
                cTiers = static_cast<unsigned char>(uiTiersBelow);
            cResult = RollRank(cRankLimit, cTiers);
        }
    }
    return cResult;
}
}   // namespace ns_BGSMod_Attachment_Mod_CalculateModRank

// @f4 0x1402f2ca0  shared/tesforms/objects/BGSMod_Object.cpp:1124
namespace ns_BGSMod_Attachment_Mod_GetRankSuffix {
struct Entry {
    void* pad;
    void* value;
};

extern Entry* strRankSuffixA[11];
extern void* sRankSuffixXX_uValue_str;

void* BGSMod_Attachment_Mod_GetRankSuffix(uint32_t auiRank)
{
    void* result = sRankSuffixXX_uValue_str;
    if (auiRank <= 10)
        result = strRankSuffixA[auiRank]->value;
    return result;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetRankSuffix

// @f4 0x1402f2cd0  shared/tesforms/objects/BGSMod_Object.cpp:440
namespace ns_BGSMod_Attachment_Mod_Queue_BGSMod_Object {
// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    void* __vftable;
};

// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155

// BGSMod::Attachment::Mod  // src: PDB 1.10.155
struct Mod
{
    char pad0[0x48];
    BGSModelMaterialSwap materialSwap;
};

// BSModelDB::DBTraits::ArgsType  // src: PDB 1.10.155
struct ArgsType
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
};

// BSFixedString::QLength  // src: PDB 1.10.155
int BSFixedString_QLength(BSFixedString* apString);

// TESModelDB::TESQueuedHandles::AddRequest  // src: PDB 1.10.155
void TESModelDB_TESQueuedHandles_AddRequest(void* apQueue, void* apModel, ArgsType* apArgs);

// TESModel::QueueAddons  // src: PDB 1.10.155
void TESModel_QueueAddons(void* apModel, void* apQueue, unsigned int auiLoadLevel);

// BGSMod::Attachment::Mod::GetFirstPersonModel  // src: PDB 1.10.155
bool BGSMod_Attachment_Mod_GetFirstPersonModel(Mod* apMod, char* apName, unsigned int auiSize);

// BGSMod::Attachment::Mod::GetHighResLODModel  // src: PDB 1.10.155
bool BGSMod_Attachment_Mod_GetHighResLODModel(Mod* apMod, char* apName, unsigned int auiSize);

// TESModelDB::ExistsIn  // src: PDB 1.10.155
bool TESModelDB_ExistsIn(const char* apName);

// TESModel::TESModel  // src: PDB 1.10.155
void TESModel_ctor(TESModel* apModel);

// TESModel::SetModel  // src: PDB 1.10.155
void TESModel_SetModel(TESModel* apModel, const char* apName);

// TESModel::~TESModel  // src: PDB 1.10.155
void TESModel_dtor(TESModel* apModel);

// BGSMod::Attachment::Mod::Queue  // src: PDB 1.10.155
int BGSMod_Attachment_Mod_Queue_BGSMod_Object(Mod* this_, void* arQueue, ArgsType* arArgs, bool aForPlayer)
{
    TESModel firstPersonModel;
    char firstPersonModelName[0x110];
    int result = 0;
    void* materialSwap = nullptr;

    if (BSFixedString_QLength(&this_->materialSwap.cModel) != 0)
    {
        if (this_ != nullptr)
            materialSwap = &this_->materialSwap;

        TESModelDB_TESQueuedHandles_AddRequest(arQueue, materialSwap, arArgs);
        TESModel_QueueAddons(&this_->materialSwap, arQueue, arArgs->uiLoadLevel);

        if (aForPlayer)
        {
            if ((BGSMod_Attachment_Mod_GetFirstPersonModel(this_, firstPersonModelName, 0x104) && TESModelDB_ExistsIn(firstPersonModelName)) ||
                (BGSMod_Attachment_Mod_GetHighResLODModel(this_, firstPersonModelName, 0x104) && TESModelDB_ExistsIn(firstPersonModelName)))
            {
                TESModel_ctor(&firstPersonModel);
                TESModel_SetModel(&firstPersonModel, firstPersonModelName);
                TESModelDB_TESQueuedHandles_AddRequest(arQueue, &firstPersonModel, arArgs);
                TESModel_dtor(&firstPersonModel);
            }
        }
        result = 1;
    }
    return result;
}
}   // namespace ns_BGSMod_Attachment_Mod_Queue_BGSMod_Object

// @f4 0x1402f2df0  shared/tesforms/objects/BGSMod_Object.cpp:475
namespace ns_BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    char queueState[0x28];
    long refCount;
    void* pQueueNext;
    void* pQueuePrev;
    QueuedFile* pParent;
};

class TESModel
{
public:
    TESModel() throw();
    virtual ~TESModel() throw();
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel) throw();
    void QueueAddons(QueuedFile* apParent, unsigned int auiLoadLevel) const throw();

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

struct BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            int lod;
            unsigned int loadLevel;
            unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1, loadTextures : 1;
            ArgsType(int aLod = 0, unsigned int aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false, bool aErrorMarker = true,
                bool aProcess = true, bool aFade = false, bool aTextures = true)
                : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
                  performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures)
            {
            }
        };
    };
};

namespace TESModelDB
{
class TESQueuedHandles : public QueuedFile
{
public:
    void AddRequest(TESModel* apTESModel, const BSModelDB::DBTraits::ArgsType& arArgs) throw();
};
bool ExistsIn(const char* apNameText) throw();
}

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw();
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParentFile;
    unsigned int ePriority;
};



class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pMaterialSwap;
    void* pMaterialSwapExtra;
    void* pMaterialSwapFlags;
    void* pMaterialSwapRoot;
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer);
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize) throw();
    bool GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize) const throw();
};

// src: PC_PDB_2019 0x1402f2df0
unsigned int Mod::Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer)
{
    unsigned int uiResult = 0;
    if (cModel.QLength()) {
        arQueue->AddRequest(this, BSModelDB::DBTraits::ArgsType());
        QueueAddons(arQueue->pParent, arArgs.loadLevel);
        if (abForPlayer) {
            char highResLODBuffer[260];
            if ((GetFirstPersonModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))
                || (GetHighResLODModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))) {
                TESModel firstModel;
                firstModel.SetModel(highResLODBuffer);
                arQueue->AddRequest(&firstModel, BSModelDB::DBTraits::ArgsType());
                firstModel.QueueAddons(arQueue->pParent, arArgs.loadLevel);
            }
        }
        uiResult = 1;
    }
    return uiResult;
}
}
}
}   // namespace ns_BGSMod_Attachment_Mod_Queue_BSAutoQueuedResourceCollection

// @f4 0x1402f3290  shared/tesforms/objects/BGSMod_Object.cpp:555
namespace ns_BGSMod_Attachment_Mod_Attach3D_LoadData {

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual NiNode* GetAsNode();
};

class BGSModelMaterialSwap
{
public:
    void SwapMaterials(NiAVObject* apObject) const;
};

namespace BGSMod { namespace Attachment {

class LoadData
{
public:
    char pad000[8];
    NiObject* stack[100];        // 0x008
    char pad328[0x338 - 0x328];
    NiNode* pRoot;                  // 0x338
    char pad340[4];
    uint32_t uiStackIndex;          // 0x344
};

class Mod
{
public:
    uint32_t Attach3D(LoadData& arData, const char* apSuffix) const;

private:
    uint32_t Attach3D(NiNode* apParent, NiNode* apChild, const char* apSuffix) const;

    char pad00[0x48];
    BGSModelMaterialSwap materialSwap;  // 0x48
    BSFixedString attachName;           // 0x50
};

struct Attach3DFunctor
{
    NiNode** pChild;
    uint32_t* pAttached;
    const Mod* pMod;
    const char** pSuffix;
};

void BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_1f42233b(LoadData* arData, Attach3DFunctor* functor);

// src: PC_PDB_2019 0x1402f3290
uint32_t Mod::Attach3D(LoadData& arData, const char* apSuffix) const
{
    uint32_t uiattached = 0;
    if (attachName.QLength() != 0)
    {
        uint32_t index = arData.uiStackIndex;
        arData.uiStackIndex = index + 1;
        NiObject* pchild = arData.stack[index];
        if (pchild)
        {
            NiNode* a = pchild->GetAsNode();
            if (a)
            {
                materialSwap.SwapMaterials(a);
                uiattached = Attach3D(arData.pRoot, a, apSuffix);
                if (!uiattached)
                {
                    Attach3DFunctor functor = { &a, &uiattached, this, &apSuffix };
                    BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_1f42233b(&arData, &functor);
                }
            }
        }
    }
    return uiattached;
}

}}
}   // namespace ns_BGSMod_Attachment_Mod_Attach3D_LoadData

// @f4 0x1402f3570  shared/tesforms/objects/BGSMod_Object.cpp:513
namespace ns_BGSMod_Attachment_Mod_Attach3D_NiNode {
class NiNode;
extern "C" int BSFixedString_QLength(void* self);
extern "C" char TESObjectREFR_HasAddonFlags(void* self);
extern "C" char BSConnectPoint_Connect(void* self);
extern "C" void TESObjectREFR_AddAddonNodes(void* self);

struct Mod {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x38];
};

struct Stack {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" int BGSMod_Attachment_Mod_Attach3D_NiNode(Mod* self, NiNode* apParent, NiNode* apChild, void* apSuffix)
{
    int result;
    if (BSFixedString_QLength(&self->unk18[0x38]) != 0) {
        Stack cdata;
        cdata.unk00 = apParent;
        cdata.unk08 = apChild;
        cdata.unk10 = apSuffix;
        cdata.unk1c = 1;
        cdata.unk18 = self->unk14;
        char r = TESObjectREFR_HasAddonFlags(apChild);
        if (BSConnectPoint_Connect(&cdata) != 0) {
            if (r != 0) {
                TESObjectREFR_AddAddonNodes(apChild);
            }
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSMod_Attachment_Mod_Attach3D_NiNode

// @f4 0x1402f3610  shared/tesforms/objects/BGSMod_Object.cpp:928
namespace ns_BGSMod_Attachment_Mod_AddModAssociationArray {
// addr: 0x1402f3610
// src: PC_PDB_2019 0x1402f3610
// src: Fallout 4 PC_PDB_2019 0x1402f3610

extern "C" {
void* BGSMod_Attachment_Mod_GetModAssociationArray(const void*);
void MemoryManager_UpdateInitState(char*, unsigned int*);
void* MemoryManager_Allocate(char*, unsigned __int64, unsigned int, bool);
void BSCRC32_GenerateCRC_uint64(unsigned int&, unsigned __int64, unsigned int);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(void*, void*, unsigned int, const void* const&, void* const&, void*&);
void BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(void*);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* BGSMod_Attachment_AllModAssociationsMap_pTable;
extern char BGSMod_Attachment_AllModAssociationsMap_at_8[];
}

void* BGSMod_Attachment_Mod_AddModAssociationArray(const void* apThis)
{
    void* existing = BGSMod_Attachment_Mod_GetModAssociationArray(apThis);
    if (existing)
        return existing;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false);
    void* pretarray;
    if (p)
    {
        char* q = (char*)p;
        q[0] = q[1] = q[2] = q[3] = q[4] = q[5] = q[6] = q[7] = 0;
        q[8] = q[9] = q[10] = q[11] = 0;
        pretarray = p;
    }
    else
    {
        p = 0;
        pretarray = 0;
    }
    const void* thisCopy = apThis;
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)apThis, 0);
    unsigned int hash = crc;
    char functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(BGSMod_Attachment_AllModAssociationsMap_at_8, BGSMod_Attachment_AllModAssociationsMap_pTable, hash, thisCopy, pretarray, (void*&)functor))
        BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(BGSMod_Attachment_AllModAssociationsMap_at_8);
    return p;
}
}   // namespace ns_BGSMod_Attachment_Mod_AddModAssociationArray

// @f4 0x1402f3730  shared/tesforms/objects/BGSMod_Object.cpp:942
namespace ns_BGSMod_Attachment_Mod_GetModAssociationArray {
namespace BGSMod {
namespace Attachment {
// src: RTTI (class key)
class Mod;
}
}

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the mod to its association array hash table.  src: reasoned (key, value, next: 24 bytes)
struct ModAssociationEntry {
    const BGSMod::Attachment::Mod* key;
    void* value;
    ModAssociationEntry* next;
};

// A hash table from mod to its association array.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ModAssociationMap {
    ModAssociationEntry* Find(const BGSMod::Attachment::Mod* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ModAssociationEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ModAssociationEntry* sentinel;
    uint64_t pad20;
    ModAssociationEntry* entries;
};

// The mod to its association array table.  src: reasoned (read by the getter below)
extern ModAssociationMap BGSMod_Attachment_AllModAssociationsMap;

namespace BGSMod {
namespace Attachment {
// An object mod.  src: RTTI
class Mod {
public:
    void* GetModAssociationArray() const;
};
}
}

// The association array of this mod (its type is not known yet), or none.  src: modding community (Buffout 4 PDB)
void* BGSMod::Attachment::Mod::GetModAssociationArray() const
{
    void* result = 0;
    ModAssociationEntry* entry = BGSMod_Attachment_AllModAssociationsMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSMod_Attachment_Mod_GetModAssociationArray

// @f4 0x1402f37b0  shared/tesforms/objects/BGSMod_Object.cpp:952
namespace ns_BGSMod_Attachment_Mod_FreeModAssociationArray {
namespace BGSMod {
namespace Attachment {
class Mod {
public:
  void FreeModAssociationArray() const;
};
}
}
template <int N> class BGSTypedKeywordValueArray;
class TESObjectMISC;
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void *BGSTypedKeywordValueArray_5_scalar_deleting_dtor(BGSTypedKeywordValueArray<5> *self, unsigned int arg0);
extern void BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray(const BGSMod::Attachment::Mod *const &, BGSTypedKeywordValueArray<5> *const &);

struct Entry {
  const BGSMod::Attachment::Mod *key;
  BGSTypedKeywordValueArray<5> *value;
  Entry *next;
};
struct ModTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSMod::Attachment::Mod *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSMod::Attachment::Mod *const &key, BGSTypedKeywordValueArray<5> *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ModTable BGSMod_Attachment_AllModAssociationsMap_at_8;

// src: PC_PDB_2019 0x1402f37b0
void BGSMod::Attachment::Mod::FreeModAssociationArray() const {
  ModTable &table = BGSMod_Attachment_AllModAssociationsMap_at_8;
  BGSTypedKeywordValueArray<5> *pArray = 0;
  if (table.Get(this, pArray) && pArray) {
    BGSTypedKeywordValueArray_5_scalar_deleting_dtor(pArray, 1);
    unsigned hash = ModTable::Hash(this);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == this) {
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (table.capacity == table.availability.freeCount) {
      if (table.entries) {
        Entry *e = table.entries;
        unsigned left = table.capacity;
        while (left--) {
          if (e->next) {
            BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray(e->key, e->value);
            e->next = 0;
          }
          ++e;
        }
        Entry *buffer = table.entries;
        if (MemoryManager_Instance_uiinitFence != 2)
          MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
        table.entries = 0;
        table.capacity = 0;
      } else {
        table.capacity = 0;
      }
      table.resetFreeSlots();
    }
  }
}
}   // namespace ns_BGSMod_Attachment_Mod_FreeModAssociationArray

// @f4 0x1402f3990  shared/tesforms/objects/BGSMod_Object.cpp:1151
uint64_t BSVisit_TraverseScenegraphAVObjects_lambda_436208c6(uint64_t, uint64_t);

uint64_t BGSMod_DetachParentsAddedByNode(uint64_t arspNode, uint64_t arRoot)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspNode);
    outputValue1 = arRoot;
    const uint64_t callResult1 = BSVisit_TraverseScenegraphAVObjects_lambda_436208c6(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}

// @f4 0x1402f3a10  shared/tesforms/objects/BGSMod_Object.cpp:575
namespace ns_BGSMod_Object_lambda_1f42233b_operator_call {
typedef uint64_t (*StoredCallback1)(uint64_t);
uint64_t BGSMod_Attachment_Mod_Attach3D_NiNode(uint64_t, uint64_t, uint64_t, uint64_t);

bool BGSMod_Object_lambda_1f42233b_operator_call(uint64_t *self,int64_t *apObject)

{
  uint32_t niNode;
  int64_t value2;

  if (apObject != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*apObject + 0x20)))((uint64_t)(apObject));
    if ((value2 != 0) && (value2 != *(int64_t *)*self)) {
      niNode = (uint32_t)(BGSMod_Attachment_Mod_Attach3D_NiNode((uint64_t)(self[2]),(uint64_t)(value2),(uint64_t)(*(int64_t *)*self),(uint64_t)(*(uint64_t *)self[3])));
      *(uint32_t *)self[1] = niNode;
    }
  }
  return *(int *)self[1] == 0;
}
}   // namespace ns_BGSMod_Object_lambda_1f42233b_operator_call

// @f4 0x1402f3a90  shared/tesforms/objects/BGSMod_Object.cpp:753
namespace ns_BGSMod_Object_lambda_65fe0648_operator_call {
struct TestedItem;
struct TestContext;
struct TestArgument;

TestArgument* ExtraDataList_GetInstanceData(TestContext* context);

// Interface whose second virtual decides whether an item passes.
struct BGSKeywordForm
{
    virtual void Release();
    virtual bool Accepts(TestedItem* item, TestArgument* argument);
};

// Object that carries the filter interface after its own vtable.
struct FilterOwner
{
    void* vtable;
    BGSKeywordForm filter;
};

// Visitor that records whether every visited item passes the owner's filter.
struct FilterVisitor
{
    bool* result;
    FilterOwner** owner;
    TestContext* context;

    uint32_t BGSMod_Object_lambda_65fe0648_operator_call(TestedItem* item);
};

// A missing item counts as passing; returns 1 to keep visiting while it holds.
uint32_t FilterVisitor::BGSMod_Object_lambda_65fe0648_operator_call(TestedItem* apKeyword)
{
    *result = !apKeyword || (*owner)->filter.Accepts(apKeyword, ExtraDataList_GetInstanceData(context));
    return *result != false;
}
}   // namespace ns_BGSMod_Object_lambda_65fe0648_operator_call

// @f4 0x1402f3b30  shared/tesforms/objects/BGSMod_Object.cpp:775
namespace ns_BGSMod_Object_lambda_abce3312_operator_call {
// src: reasoned name. Per-form callback: looks up the form's 'APPA' data and records whether its keyword list holds
// the keyword picked by the owner's index (+0xc0, form-list type 2); keeps iterating until one is found.

struct TESForm;
struct KeywordList;
struct BGSKeyword;

struct AppaData
{
    void* unk00;
    KeywordList* keywords;        // 08: start of the keyword list
};

AppaData* TESForm_GetFormComponent_2(TESForm* form, uint32_t signature);
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t index);
bool BGSTypedKeywordValueArray_2_HasKeyword(KeywordList** list, BGSKeyword* keyword);

struct KeywordIndexOwner
{
    char unk00[0xc0];
    uint16_t keywordIndex;   // c0
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FindAppaKeywordFunctor
{
    bool* found;
    KeywordIndexOwner* owner;

    ForEachResult operator()(TESForm* form);
};

ForEachResult FindAppaKeywordFunctor::operator()(TESForm* form)
{
    AppaData* data = TESForm_GetFormComponent_2(form, 0x41505041);
    *found = data && BGSTypedKeywordValueArray_2_HasKeyword(&data->keywords, BGSKeyword_GetTypedKeywordByIndex(2, owner->keywordIndex));
    return *found ? kStop : kContinue;
}
}   // namespace ns_BGSMod_Object_lambda_abce3312_operator_call

// @f4 0x1402f3bd0  shared/tesforms/objects/BGSMod_Object.cpp:803
namespace ns_BGSMod_Object_lambda_5b313343_operator_call {
struct TESForm {
    bool IsDeleted() const { return (flags >> 15) & 1; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

struct Owner;
int32_t INSTANCE_FILTER_GetKeywordChance(Owner* owner, TESForm* form);

struct CountVisitor {
    uint32_t BGSMod_Object_lambda_5b313343_operator_call(TESForm* form);

    Owner* owner;
    uint32_t* count;
};

// Clears the count for a flagged form the owner rejects.
uint32_t CountVisitor::BGSMod_Object_lambda_5b313343_operator_call(TESForm* apKey) {
    uint32_t result = 0;
    if (apKey && apKey->IsDeleted() && INSTANCE_FILTER_GetKeywordChance(owner, apKey) == 0) {
        *count = result;
    }
    result = *count > result;
    return result;
}
}   // namespace ns_BGSMod_Object_lambda_5b313343_operator_call

// @f4 0x1402f3c40  shared/tesforms/objects/BGSMod_Object.cpp:819
namespace ns_BGSMod_Object_lambda_92c7de05_operator_call {
class BGSKeyword;

template <int Type>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKey) const;
};

struct ModObjectEntry
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    BGSTypedKeywordValueArray<4> keywords;
};

struct ModChanceEvaluator
{
    ModObjectEntry* primaryObject;
    uint32_t* bestChance;
    bool* stopSearch;
    ModObjectEntry** fallbackObject;

    uint32_t BGSMod_Object_lambda_92c7de05_operator_call(BGSKeyword* apKey, uint32_t auiChance);
};

uint32_t ModChanceEvaluator::BGSMod_Object_lambda_92c7de05_operator_call(BGSKeyword* apKey, uint32_t auiChance)
{
    if (apKey != nullptr)
    {
        if (auiChance == 0)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else if (auiChance >= 100)
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                *bestChance = 100;
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                *bestChance = 0;
                *stopSearch = true;
            }
        }
        else
        {
            if (primaryObject->keywords.HasKeyword(apKey))
            {
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = auiChance;
                }
                else
                {
                    *bestChance = (*bestChance > auiChance) ? *bestChance : auiChance;
                }
            }
            else if (*fallbackObject != nullptr && (*fallbackObject)->keywords.HasKeyword(apKey))
            {
                uint32_t remaining = 100u - auiChance;
                if (*bestChance == 0xFFFFFFFFu)
                {
                    *bestChance = remaining;
                }
                else
                {
                    *bestChance = (*bestChance > remaining) ? *bestChance : remaining;
                }
            }
        }
    }

    return *stopSearch ? 0u : 1u;
}
}   // namespace ns_BGSMod_Object_lambda_92c7de05_operator_call

// @f4 0x1402f3d70  shared/tesforms/objects/BGSMod_Object.cpp:1002
namespace ns_BGSMod_Object_lambda_85304ea4_operator_call {
// src: reasoned name. SumKeywordValuesFunctor::operator(): per-form callback that, for each keyword form (type 4), looks up the form at the running index in
// the source file; when that form is type 0xb and the keyword passes the filter (or is in the owner's keyword list),
// its float value at +0x30 is added to the total. The index advances on every call.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;
};

struct ValueForm
{
    char unk00[0x1a];
    uint8_t formType;
    char unk1b[0x30 - 0x1b];
    float value;
};

struct FormSource;
ValueForm* BGSListForm_GetItemAtIndex(FormSource* source, uint32_t index);

struct BGSKeywordForm
{
    virtual void Unk00();
    virtual bool Matches(TESForm* form, void* extra);
};

struct FilterOwner
{
    virtual ~FilterOwner();
    BGSKeywordForm filter;
};

struct KeywordList;
bool BGSTypedKeywordValueArray_4_HasKeyword(KeywordList* list, TESForm* form);

struct KeywordHolder
{
    char unk00[0xb0];
    KeywordList* keywords;
};

struct SumKeywordValuesFunctor
{
    FormSource** source;
    uint32_t* index;
    FilterOwner** filter;
    int* total;
    KeywordHolder* holder;

    int operator()(TESForm* form);
};

int SumKeywordValuesFunctor::operator()(TESForm* form)
{
    if (form && form->formType == 4) {
        ValueForm* value = BGSListForm_GetItemAtIndex(*source, *index);
        if (value && value->formType == 0xb) {
            if (*filter && (*filter)->filter.Matches(form, 0))
                *total += (int)value->value;
            else if (BGSTypedKeywordValueArray_4_HasKeyword((KeywordList*)&holder->keywords, form))
                *total += (int)value->value;
        }
    }
    ++*index;
    return 1;
}
}   // namespace ns_BGSMod_Object_lambda_85304ea4_operator_call

// @f4 0x1402f3e40  shared/tesforms/objects/BGSMod_Object.cpp:1035
namespace ns_BGSMod_Object_lambda_6a926313_operator_call {
// addr: 0x1402f3e40
// src: reasoned from disassembly and shared BSTArray RTTI

class BSScrapArrayAllocator;

struct Mod;
extern "C" void* BGSMod_Attachment_Mod_GetLooseMod(Mod* mod);

struct Array {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

struct Holder {
    void* current;
    Array* arr;
};

int BGSMod_Object_lambda_6a926313_operator_call(Holder* self, Mod* apForm)
{
    if (BGSMod_Attachment_Mod_GetLooseMod(apForm) == self->current) {
        Array* arr = self->arr;
        uint32_t cap = arr->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(arr));
        uint32_t index = arr->base.AddUninitialized(functor, cap, 8);
        if (index != 0xffffffff) {
            Mod** slot = &static_cast<Mod**>(arr->data)[index];
            if (slot != NULL) {
                *slot = apForm;
            }
        }
    }
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_6a926313_operator_call

// @f4 0x1402f3f20  shared/tesforms/objects/BGSMod_Object.cpp:1153
namespace ns_BGSMod_Object_lambda_436208c6_operator_call {
extern BSFixedString BSConnectPoint_Parents_TagS;


namespace BSConnectPoint { struct Parent; }
typedef BSConnectPoint::Parent* Entry;

template <class T> struct Arr
{
    struct iterator { iterator(T* ap) : p(ap) {} bool operator!=(const iterator& r) const { return p != r.p; }
        iterator& operator++() { ++p; return *this; } T& operator*() const { return *p; } T* p; };
    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};
class ParentsExtra : public NiExtraData
{
public:
    Arr<Entry> kParents;
};

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

struct InnerLambda
{

    Entry& rEntry;
    bool& rbFound;
};
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(NiAVObject* apRoot, InnerLambda& arVisitor);

struct OuterLambda
{
    NiAVObject* pRoot;
    BSVisit::BSVisitControl BGSMod_Object_lambda_436208c6_operator_call(NiAVObject* apPartObj) const;
};

// src: PC_PDB_2019 0x1402f3f20
// For each connect-point parent on this part, walk the root's nodes looking for it.
BSVisit::BSVisitControl OuterLambda::BGSMod_Object_lambda_436208c6_operator_call(NiAVObject* apPartObj) const
{
    NiAVObject* pVisitRoot = pRoot;
    if (apPartObj)
    {
        ParentsExtra* pExtra = (ParentsExtra*)apPartObj->GetExtraData(BSConnectPoint_Parents_TagS);
        if (pExtra)
        {
            for (Entry& rEntry : pExtra->kParents)
            {
                bool bFound = false;
                InnerLambda kVisitor = { rEntry, bFound };
                if (rEntry)
                    BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(pVisitRoot, kVisitor);
                else
                    BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(pVisitRoot, kVisitor);
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_BGSMod_Object_lambda_436208c6_operator_call

// @f4 0x1402f3fd0  shared/tesforms/objects/BGSMod_Object.cpp:1155
namespace ns_BGSMod_Object_lambda_8f9b1b20_operator_call {
struct Holder
{
    uint8_t* value;
};

void BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(uint8_t* object, void** context);

int BGSMod_Object_lambda_8f9b1b20_operator_call(Holder* holder, void* aspParent)
{
    uint8_t result;
    void* context[2];
    context[0] = aspParent;
    context[1] = &result;
    result = 0;
    BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(holder->value, context);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Object_lambda_8f9b1b20_operator_call

// @f4 0x1402f4030  shared/tesforms/objects/BGSMod_Object.cpp:1158
namespace ns_BGSMod_Object_lambda_81b9bb63_operator_call {
// Visitor step: when the visited object shares its +0x10 field with the target, marks the search as found and
// passes the object to two handlers. Returns whether the search has found it.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern void* TaskQueueInterface_pInstance;

void TESObjectREFR_RemoveAddonNodes(VisitedObject* object);
void TaskQueueInterface_QueueNodeDetach(void* manager, VisitedObject* object);

struct FindVisitor {
    VisitedObject** target;
    uint8_t* found;

    bool BGSMod_Object_lambda_81b9bb63_operator_call(VisitedObject* object);
};

bool FindVisitor::BGSMod_Object_lambda_81b9bb63_operator_call(VisitedObject* apNode)
{
    if (apNode->unk10 == (*target)->unk10) {
        *found = 1;
        TESObjectREFR_RemoveAddonNodes(apNode);
        TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apNode);
    }
    return *found != 0;
}
}   // namespace ns_BGSMod_Object_lambda_81b9bb63_operator_call

// @f4 0x1402f40a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Object_lambda_a14de4f9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Object_lambda_a14de4f9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Object_lambda_a14de4f9_operator_call

// @f4 0x1402f4120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Object_lambda_9210a117_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Object_lambda_9210a117_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Object_lambda_9210a117_operator_call

// @f4 0x1402f41b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Object_lambda_adab327a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Object_lambda_adab327a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_adab327a_operator_call

// @f4 0x1402f4200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Object_lambda_adab327a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Object_lambda_adab327a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_adab327a_helper_func_cdecl

// @f4 0x1402f4280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Object_lambda_0e8f5a20_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSMod_Object_lambda_0e8f5a20_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_0e8f5a20_operator_call

// @f4 0x1402f42a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Object_lambda_0e8f5a20_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSMod_Object_lambda_0e8f5a20_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMod_Object_lambda_0e8f5a20_helper_func_cdecl

// @f4 0x1402f4340  bshavok/BSConnectPoint.h:411
namespace ns_BGSMod_Object_lambda_4f955614_operator_call {
struct Holder
{
    uint8_t* value;
};

void BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(uint8_t* object, void** context);

int BGSMod_Object_lambda_4f955614_operator_call(Holder* holder, void* apParent)
{
    uint8_t result;
    void* context[2];
    context[0] = apParent;
    context[1] = &result;
    result = 0;
    BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(holder->value, context);
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Object_lambda_4f955614_operator_call

// @f4 0x1402f4390  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BGSMod_Object_lambda_93c84ac3_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t BGSMod_Object_lambda_abce3312_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = BGSMod_Object_lambda_abce3312_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t BGSMod_Object_lambda_93c84ac3_operator_call(const Entry* entry);
};

int32_t EntryVisitor::BGSMod_Object_lambda_93c84ac3_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_BGSMod_Object_lambda_93c84ac3_operator_call

// @f4 0x1402f4400  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSMod_Attachment_Mod_BGSMod_Object: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSMod_Attachment_Mod_BGSMod_Object(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1402f4420  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSMod_Attachment_Mod_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, (const void*)(*source), scale);
    return value;
}

// @f4 0x1402f4440  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray

// @f4 0x1402f4510  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC

// @f4 0x1402f4610  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_4f955614 {
struct ItemArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct VisitArgs
{
    void** item;
    bool* stop;
};

void BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(void* context, VisitArgs* args);

// Passes every entry of the array to BSVisit_TraverseScenegraphNodes_lambda_81b9bb63; always returns 1.
int BSTArray_ForEach_lambda_4f955614(ItemArray* list, void** functor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        bool stop = false;
        VisitArgs args = { it, &stop };
        BSVisit_TraverseScenegraphNodes_lambda_81b9bb63(*functor, &args);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_4f955614

// @f4 0x1402f4690  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_abce3312 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_abce3312(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_abce3312

// @f4 0x1402f46d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_6a926313 {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

class TESObjectList;

// What the map holds for a form; the class is not identified yet.
class Unknown_Value;

// One slot of the map: the form, its value and the next slot of the chain.
struct Unknown_Entry {
    TESForm* key;
    Unknown_Value* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<TESForm*, Unknown_Value*>.  src: modding community (BSTScatterTable layout)
struct Unknown_Map {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(TESForm* key, Unknown_Value*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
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
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

extern Unknown_Map BGSMod_Attachment_AllLooseModMap;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<TESForm*>.
class Unknown_FormArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(TESForm* form)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(data) + index) TESForm*(form);
        }
    }
};

// The lambda: collects the forms the map ties to one value.
struct Unknown_Func {
    Unknown_Value* value;
    Unknown_FormArray* forms;
};

// A position in the array.
class Unknown_Position {
public:
    explicit Unknown_Position(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown_Position& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Position& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Position begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Position(first);
    }
    Unknown_Position end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Position(last);
    }
};


// The game's form tables.  src: PC_PDB_2019 (TESDataHandler layout)
class TESDataHandler {
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Unknown_Func& arFunc);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    TESObjectList* pObjectList;
    Unknown_Array pFormArrayA[159];
};

// Calls the function on every form of the type.  src: PC_PDB_2019 0x1402f46d0
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Unknown_Func& arFunc)
{
    for (auto form : pFormArrayA[aeType]) {
        if (form) {
            Unknown_Value* formValue = nullptr;
            BGSMod_Attachment_AllLooseModMap.GetAt(form, formValue);
            if (formValue == arFunc.value) {
                arFunc.forms->Add(form);
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_6a926313

// @f4 0x1402f4820  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_85304ea4 {
struct ArrayElement;
struct Visitor;

int BGSMod_Object_lambda_85304ea4_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

class TESFileArray;
struct BGSListForm
{
	void* m_unk00;
	TESFileArray* SourceFiles;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_85304ea4(Visitor* a_visitor);
};

// Offers every element to the visitor (BGSMod_Object_lambda_85304ea4_operator_call) in order, stopping at the first one it declines.
void BGSListForm::BGSListForm_ForEachInList_lambda_85304ea4(Visitor* arFunc)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!BGSMod_Object_lambda_85304ea4_operator_call(arFunc, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_85304ea4

// @f4 0x1402f4880  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_4_ForEachKeyword_lambda_5b313343 {
struct Form
{
    char pad00[0x10];
    uint32_t flags;                     // 0x10
    bool IsBit15() const { return (flags >> 15) & 1; }
};

struct Ctx
{
    void* actor;                        // 0x00
    uint32_t* result;                   // 0x08
};

Form* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t id);
int INSTANCE_FILTER_GetKeywordChance(void* actor, Form* form);

struct Array
{
    uint16_t* data;
    uint32_t size;
    void BGSTypedKeywordValueArray_4_ForEachKeyword_lambda_5b313343(Ctx* ctx);
};

void Array::BGSTypedKeywordValueArray_4_ForEachKeyword_lambda_5b313343(Ctx* aFunc)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Form* form = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::InstantiationFilter, data[i]);
        if (form && form->IsBit15())
        {
            if (INSTANCE_FILTER_GetKeywordChance(aFunc->actor, form) == 0)
                *aFunc->result = 0;
        }
        if (!(*aFunc->result > 0))
            break;
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_4_ForEachKeyword_lambda_5b313343

// @f4 0x1402f4910  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_5_ForEachKeyword_lambda_65fe0648 {

class BGSKeyword {
public:
    enum KeywordType { KeywordType_Five = 5 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};


class BGSKeywordForm {
public:
    virtual void Reserved();
    virtual bool Visit(BGSKeyword* keyword, TBO_InstanceData* data);
};

struct KeywordOwner {
    void* tag;
    BGSKeywordForm visitor;
};

template <int N>
struct BGSTypedKeywordValue {
    uint16_t keywordIndex;
};

template <int N>
class BGSTypedKeywordValueArray {
public:
    template <class F>
    void ForEachKeyword(const F& aFunc) const;

    BGSTypedKeywordValue<N>* pArray;
    unsigned int uiSize;
};

struct KeywordCallback {
    bool* keepGoing;
    KeywordOwner** owner;
    ExtraDataList* extra;
};

// src: PC_PDB_2019 0x1402f4910
template <int N>
template <class F>
void BGSTypedKeywordValueArray<N>::ForEachKeyword(const F& aFunc) const {
    for (unsigned int i = 0; i < uiSize; ++i) {
        BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(N), pArray[i].keywordIndex);
        *aFunc.keepGoing = keyword == nullptr || (&(*aFunc.owner)->visitor)->Visit(keyword, aFunc.extra->GetInstanceData());
        if (!*aFunc.keepGoing) {
            break;
        }
    }
}

template void BGSTypedKeywordValueArray<5>::ForEachKeyword<KeywordCallback>(const KeywordCallback& aFunc) const;
}   // namespace ns_BGSTypedKeywordValueArray_5_ForEachKeyword_lambda_65fe0648

// @f4 0x1402f49c0  shared/formcomponents/TESLeveledList.h:70
namespace ns_INSTANCE_FILTER_ForEachKeywordChance_lambda_92c7de05 {

template <int N>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSScrapArray<T> stand-in: scrap allocator {heap, data, capacity} + BSTArrayBase size.
struct BSScrapArrayAllocator {
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((T*)pData)[i]; }
};

struct Mod {
    char unmodelled[0xb0];  // owner fields before its keyword array (type unknown)
    BGSTypedKeywordValueArray<4> Keywords;
};

// Closure of the BGSMod_Object.cpp lambda (captures by reference).
struct KeywordChanceLambda {
    Mod& rObject;
    uint32_t& rChance;
    bool& rDone;
    Mod*& rpOther;

    void operator()(BGSKeyword* apKeyword, uint32_t auiChance) const {
        if (auiChance == 0) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (auiChance >= 100) {
            if (rObject.Keywords.HasKeyword(apKeyword)) {
                rChance = 100;
            } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                    rChance = 0;
                    rDone = true;
            }
        } else if (rObject.Keywords.HasKeyword(apKeyword)) {
                if (rChance == (uint32_t)-1)
                    rChance = auiChance;
                else
                    rChance = rChance > auiChance ? rChance : auiChance;
        } else if (rpOther && rpOther->Keywords.HasKeyword(apKeyword)) {
                uint32_t uiInverse = 100 - auiChance;
                if (rChance == (uint32_t)-1)
                    rChance = uiInverse;
                else
                    rChance = rChance > uiInverse ? rChance : uiInverse;
        }
    }
};

struct INSTANCE_FILTER {
    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, uint32_t> > KeywordChanceA;
};

// src: PC_PDB_2019 0x1402f49c0 (INSTANCE_FILTER::ForEachKeywordChance<lambda>; lambda type not nameable)
void INSTANCE_FILTER_ForEachKeywordChance_lambda_92c7de05(const INSTANCE_FILTER* self, const KeywordChanceLambda& arFunc)
{
    for (uint32_t i = 0; i < self->KeywordChanceA.GetSize(); ++i) {
        BGSKeyword* pKeyword = self->KeywordChanceA[i].first;
        uint32_t uiChance = self->KeywordChanceA[i].second;
        if (pKeyword)
            arFunc(pKeyword, uiChance);
        if (arFunc.rDone)
            i = self->KeywordChanceA.GetSize();
    }
}
}   // namespace ns_INSTANCE_FILTER_ForEachKeywordChance_lambda_92c7de05

// @f4 0x1402f4af0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_36f28eb4 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_36f28eb4(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_36f28eb4

// @f4 0x1402f4b10  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int BGSMod_Object_lambda_abce3312_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!BGSMod_Object_lambda_abce3312_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_93c84ac3

// @f4 0x1402f4ca0  shared/tesforms/objects/BGSMod_Object.h:158
namespace ns_BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_1f42233b {
struct NiObject
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void* unk20();
};

struct Source
{
    uint64_t unk00;
    NiObject* elements[103];
    uint32_t count;
};

struct Context
{
    void** current;
    int* status;
    void* unk10;
    void** unk18;
};

uint32_t BGSMod_Attachment_Mod_Attach3D_NiNode(void* arg1, void* arg2, void* arg3, void* arg4);

void BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_1f42233b(Source* source, Context* arFunctor)
{
    if (source->count == 0)
        return;

    int ok = 1;

    uint32_t index = source->count - 1;
    while (index != 0)
    {
        --index;
        if (ok != 1)
            return;

        NiObject* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *arFunctor->current;
                if (candidate != current)
                    *arFunctor->status = BGSMod_Attachment_Mod_Attach3D_NiNode(arFunctor->unk10, candidate, current, *arFunctor->unk18);
            }
        }
        ok = (*arFunctor->status == 0);
    }

    if (ok != 1)
        return;

    for (index = 0; index < source->count; ++index)
    {
        if (ok != 1)
            return;

        NiObject* element = source->elements[index];
        if (element != 0)
        {
            void* candidate = element->unk20();
            if (candidate != 0)
            {
                void* current = *arFunctor->current;
                if (candidate != current)
                    *arFunctor->status = BGSMod_Attachment_Mod_Attach3D_NiNode(arFunctor->unk10, candidate, current, *arFunctor->unk18);
            }
        }
        ok = (*arFunctor->status == 0);
    }
}
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_ForEachStackEntry_lambda_1f42233b

// @f4 0x1402f4da0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1402f4e10  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1402f4e80  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSTypedKeywordValueArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSTypedKeywordValueArray(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSTypedKeywordValueArray
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f4f40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESObjectMISC {
// Forward declarations for callees // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(char *buffer, unsigned int *uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(MemoryManagerBuffer *buffer, void *ptr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

// Globals // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager::Instance::`2'::uiinitFence
extern char MemoryManager_Instance_cbuffer; // MemoryManager::Instance::`2'::cbuffer (start)

// Scatter table entry type // src: PDB 1.10.155
struct BSTScatterTableEntry_Mod_MISC // src: PDB 1.10.155
{
    const void *Key;       // +0: BGSMod::Attachment::Mod const *
    void *Value;           // +8: TESObjectMISC *
    BSTScatterTableEntry_Mod_MISC *pNext; // +0x10
};

// The scatter table base // src: PDB 1.10.155
struct BSTScatterTableBase_Mod_MISC // src: PDB 1.10.155
{
    char pad_0;            // +0 (gap0 from PDB)
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x10];
    BSTScatterTableEntry_Mod_MISC *pTable; // +0x20
};

typedef void (__fastcall *FunctorType)(const void **key, void **value);

void __fastcall BSTScatterTableBase_KillTable_TESObjectMISC(
    BSTScatterTableBase_Mod_MISC *table,
    FunctorType aFunctor,
    bool abFreeMemory)
{
    BSTScatterTableEntry_Mod_MISC *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
        }
        if (abFreeMemory)
        {
            pTable = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(
                    (char *)&MemoryManager_Instance_cbuffer,
                    &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((MemoryManagerBuffer *)&MemoryManager_Instance_cbuffer, pTable, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectMISC

// @f4 0x1402f5000  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object

// @f4 0x1402f5170  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2 {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectMISC(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2

// @f4 0x1402f52e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object {
void BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object

// @f4 0x1402f5370  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2 {
void BSTScatterTableBase_Rehash_TESObjectMISC(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESObjectMISC(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2

// @f4 0x1402f5400  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_436208c6 {
struct TraversalVisitor;

int BGSMod_Object_lambda_436208c6_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_436208c6(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BGSMod_Object_lambda_436208c6_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_436208c6(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_436208c6

// @f4 0x1402f54d0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_81b9bb63 {
struct NiNode;
struct NiAVObject {
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNiObject();
    virtual NiNode* IsNode();
    unsigned int m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pkExtra;
    NiNode* m_pkParent;
    float m_kLocal[16], m_kWorld[16], m_kWorldBound[4], m_kPreviousWorld[16];
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char lodState[4];
};
struct NiNode : NiAVObject {
    void* childrenArrayVtable;
    NiAVObject** children;
    uint16_t capacity, size;
};
struct NamedAttachment { void* typeInfo; uint64_t identity; const char* name; };
extern "C" void TESObjectREFR_RemoveAddonNodes(NiNode*);
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueNodeDetach(TaskQueueInterface*, NiAVObject*);

namespace BSVisit {
    enum BSVisitControl { Continue = 0, Stop = 1, Skip = 2 };

    template <class T>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const T& visitor);
}

struct lambda_81b9bb6342bd67f51dbb196da506825f {
    NamedAttachment*& attachment;
    bool& found;
    BSVisit::BSVisitControl operator()(NiNode* node) const {
        if (node->m_kName == attachment->name) {
            found = true;
            TESObjectREFR_RemoveAddonNodes(node);
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, node);
        }
        return found ? BSVisit::Stop : BSVisit::Continue;
    }
};

// src: PC_PDB_2019 0x1402f54d0
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphNodes<lambda_81b9bb6342bd67f51dbb196da506825f>(
    NiAVObject* ap3D, const lambda_81b9bb6342bd67f51dbb196da506825f& visitor)
{
    BSVisitControl result = Continue;
    if (ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            result = visitor(node);
            if (result == Skip) {
                result = Continue;
            } else {
                unsigned int count = node->size;
                for (unsigned int i = 0; i < count; ++i) {
                    if (result == Stop)
                        break;
                    NiAVObject* child = node->children[i];
                    if (child)
                        result = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_81b9bb63

// @f4 0x1402f5840  shared/formcomponents/TESForm.h:206
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable[];

uint64_t ConcreteFormFactory_BGSMod_Attachment_Mod_144_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable);
    IFormFactory_RegisterFormFactory(0x90, self);
    return self;
}

// @f4 0x1402f5870  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable[];
extern unsigned char ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_vftable[];

uint64_t ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable);
    IFormFactory_RegisterFormFactory(0x90, self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_vftable);
    return self;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_ctor

// @f4 0x1402f58d0  shared/tesforms/character/BGSKeyword.h:377
namespace ns_BGSTypedKeywordValueArray_4_dtor {
struct MemoryManager;

struct HeapArray
{
    void* storage;
    uint32_t capacity;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeStorage(void* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
}

void BGSTypedKeywordValueArray_4_dtor(HeapArray* array)
{
    FreeStorage(array->storage);
    array->storage = 0;
    array->capacity = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_4_dtor

// @f4 0x1402f5930  shared/tesforms/character/BGSKeyword.h:377
namespace ns_BGSTypedKeywordValueArray_5_dtor {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_5_dtor(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_5_dtor

// @f4 0x1402f5a10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSTypedKeywordValueArray {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSTypedKeywordValueArray(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->nextFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSTypedKeywordValueArray

// @f4 0x1402f5ad0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESObjectMISC {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESObjectMISC(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESObjectMISC(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESObjectMISC(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectMISC

// @f4 0x1402f5c00  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor {
// Vtable of ConcreteFormFactory<BGSMod::Attachment::Mod, 144>.
extern "C" const unsigned char ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_UnregisterFormFactory(unsigned char formID);

// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern "C" void IFormFactory_dtor(void* factory);

// ConcreteFormFactory<BGSMod::Attachment::Mod, 144>::~ConcreteFormFactory
// src: PDB 1.10.155
extern "C" void ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor(void* factory)
{
	*(const unsigned char**)factory = ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable;
	IFormFactory_UnregisterFormFactory(0x90);
	IFormFactory_dtor(factory);
}
}   // namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor

// @f4 0x1402f5c30
namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_dtor {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable[];

uint64_t ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable);
    IFormFactory_UnregisterFormFactory(0x90);
    return IFormFactory_dtor(self);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_dtor

// @f4 0x1402f5ca4
namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase {
    virtual ~ModPrimaryBase();
    char pad[0x18];
};

struct ModSecondaryBase {
    virtual ~ModSecondaryBase();
};

class Mod : public ModPrimaryBase, public ModSecondaryBase {
public:
    // src: RTTI 0x1402f5ca4
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BGSMod::Attachment::Mod>();
}   // namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object

// @f4 0x1402f5cb0
namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object_2 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase {
    virtual ~ModPrimaryBase();
    char pad[0x28];
};

struct ModSecondaryBase {
    virtual ~ModSecondaryBase();
};

class Mod : public ModPrimaryBase, public ModSecondaryBase {
public:
    // src: RTTI 0x1402f5cb0
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BGSMod::Attachment::Mod>();
}   // namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object_2

// @f4 0x1402f5cbc
namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object_3 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase {
    virtual ~ModPrimaryBase();
    char pad[0x40];
};

struct ModSecondaryBase {
    virtual ~ModSecondaryBase();
};

class Mod : public ModPrimaryBase, public ModSecondaryBase {
public:
    // src: RTTI 0x1402f5cbc
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BGSMod::Attachment::Mod>();
}   // namespace ns_BGSMod_Attachment_Mod_vector_deleting_dtor_BGSMod_Object_3

// @f4 0x1402f5cd0
namespace ns_BGSTypedKeywordValueArray_5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;              // +0x00
    uint32_t f08;           // +0x08

    Cls* BGSTypedKeywordValueArray_5_scalar_deleting_dtor(int flags);
};

Cls* Cls::BGSTypedKeywordValueArray_5_scalar_deleting_dtor(int flags)
{
    void* obj = f00;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, 0);
    f00 = 0;
    f08 = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BGSTypedKeywordValueArray_5_scalar_deleting_dtor

// @f4 0x1402f5d70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSTypedKeywordValueArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableEntry_scalar_deleting_dtor_BGSTypedKeywordValueArray(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry::BSTScatterTableEntry_scalar_deleting_dtor_BGSTypedKeywordValueArray(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSTypedKeywordValueArray

// @f4 0x1402f5dc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC {
struct MemoryManager;
class AttachmentMod;
class TESObjectMISC;

struct AttachmentModEntry
{
    AttachmentMod* key;
    TESObjectMISC* value;
    AttachmentModEntry* next;

    AttachmentModEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

AttachmentModEntry* AttachmentModEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC(uint32_t deletionFlags)
{
    next = nullptr;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectMISC

// @f4 0x1402f5e10
namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMod::Attachment::Mod (form type 0x90).
struct BGSModAttachmentModFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable; // ConcreteFormFactory<BGSMod::Attachment::Mod, 144> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSModAttachmentModFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMod::Attachment::Mod,144> (scalar deleting destructor)
BGSModAttachmentModFormFactory* BGSModAttachmentModFormFactory_DeletingDestructor(BGSModAttachmentModFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable;
    IFormFactory_UnregisterFormFactory(0x90);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_scalar_deleting_dtor

// @f4 0x1402f5e80
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMod {
// Forward declarations for callees
extern void IFormFactory_UnregisterFormFactory(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void IFormFactory_dtor(void *thisPtr);  // IFormFactory::~IFormFactory

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable;  // ConcreteFormFactory vtable
extern void *MemoryManager_Instance_cbuffer;  // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // MemoryManager initFence

// Scalar deleting destructor for ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
// src: PDB 1.10.155
void *ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMod(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable;

    // Unregister the form factory
    IFormFactory_UnregisterFormFactory(0x90);

    // Call base destructor
    IFormFactory_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSMod

// @f4 0x1402f5ef0
namespace ns_BGSMod_Attachment_Mod_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMod_Attachment_Mod_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMod_Attachment_Mod_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMod_Attachment_Mod_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMod_Attachment_Mod_scalar_deleting_dtor

// @f4 0x1402f5f50  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Add_BGSMod_Object(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x1402f6010  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_AddUninitialized_BGSMod_Object {

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_AddUninitialized_BGSMod_Object

// @f4 0x1402f6050  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSTypedKeywordValueArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>>
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSTypedKeywordValueArray(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSTypedKeywordValueArray(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSTypedKeywordValueArray

// @f4 0x1402f60a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectMISC {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>>
struct BGSMod_Attachment_ModTESObjectMISCEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectMISC(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModTESObjectMISCEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectMISC(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BGSMod_Attachment_ModTESObjectMISCEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectMISC

// @f4 0x1402f6130  shared/tesforms/character/BGSKeyword.h:383
namespace ns_BGSTypedKeywordValueArray_4_Clear {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_4_Clear(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_4_Clear

// @f4 0x1402f6190  shared/tesforms/character/BGSKeyword.h:383
namespace ns_BGSTypedKeywordValueArray_5_Clear {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* link, void* context);

void BGSTypedKeywordValueArray_5_Clear(Object* object)
{
    void* link = object->link;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace ns_BGSTypedKeywordValueArray_5_Clear

// @f4 0x1402f6260  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_Create {
class MemoryManager;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMod::Attachment::Mod* BGSMod_Attachment_Mod_ctor_BGSMod_Object(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMod::Attachment::Mod* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMod::Attachment::Mod* ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSMod_Attachment_Mod_ctor_BGSMod_Object(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_Create

// @f4 0x1402f62b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSTypedKeywordValueArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSTypedKeywordValueArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSTypedKeywordValueArray

// @f4 0x1402f62f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectMISC

// @f4 0x1402f6350  shared/tesforms/character/BGSKeyword.h:397
namespace ns_BGSTypedKeywordValueArray_2_FindKeyword {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t id);

struct Cls {
    uint16_t* data;
    uint32_t size;
};

extern "C" uint32_t BGSTypedKeywordValueArray_2_FindKeyword(Cls* self, void* apKeyword)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->size > i) {
        do {
            uint16_t id = self->data[i];
            if (BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, id) == apKeyword) {
                idx = i;
                i = self->size;
            }
            ++i;
        } while (i < self->size);
    }
    return idx;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_FindKeyword

// @f4 0x1402f63b0  shared/tesforms/character/BGSKeyword.h:397
namespace ns_BGSTypedKeywordValueArray_4_FindKeyword {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);

struct Cls {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" uint32_t BGSTypedKeywordValueArray_4_FindKeyword(Cls* self, void* apKeyword)
{
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;
    if (self->unk08 > 0) {
        do {
            uint16_t v = self->data[i];
            void* r = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::InstantiationFilter, v);
            if (r == apKeyword) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx;
}
}   // namespace ns_BGSTypedKeywordValueArray_4_FindKeyword

// @f4 0x1402f6430  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3

// @f4 0x1402f6490  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4

// @f4 0x1402f64f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSTypedKeywordValueArray {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSTypedKeywordValueArray(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSTypedKeywordValueArray

// @f4 0x1402f6590  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectMISC {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESObjectMISC(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectMISC

// @f4 0x1402f6630  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const ENUM_FORM_ID kOMOD = static_cast<ENUM_FORM_ID>(0x90);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMod::Attachment::Mod, kOMOD>*)
{
    return kOMOD;
}
}   // namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_GetFormID

// @f4 0x1402f6640  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMod_Attachment_Mod_144_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMod_Attachment_Mod_144_GetFormName

// @f4 0x1402f6650  shared/tesforms/character/BGSKeyword.h:217
namespace ns_BGSTypedKeywordValue_4_GetKeyword {
struct Object;

struct Object
{
	unsigned short u0;
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void BGSTypedKeywordValue_4_GetKeyword(Object* apThis)
{
	BGSKeyword_GetTypedKeywordByIndex(4, apThis->u0);
}
}   // namespace ns_BGSTypedKeywordValue_4_GetKeyword

// @f4 0x1402f6660  shared/tesforms/character/BGSKeyword.h:217
namespace ns_BGSTypedKeywordValue_5_GetKeyword {
struct Object;

struct Object
{
	unsigned short u0;
};

void BGSKeyword_GetTypedKeywordByIndex(unsigned int, unsigned int);

void BGSTypedKeywordValue_5_GetKeyword(Object* apThis)
{
	BGSKeyword_GetTypedKeywordByIndex(5, apThis->u0);
}
}   // namespace ns_BGSTypedKeywordValue_5_GetKeyword

// @f4 0x1402f6670  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values BGSTypedKeywordValueArray<5>*: the counts of a hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel::BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* apTable)
{
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray

// @f4 0x1402f66d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectMISC {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values TESObjectMISC*: the counts of a hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModTESObjectMISCEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(BGSMod_Attachment_ModTESObjectMISCEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModTESObjectMISCEntry* BGSMod_Attachment_ModTESObjectMISCEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectMISC(BGSMod_Attachment_ModTESObjectMISCEntry* apTable)
{
    BGSMod_Attachment_ModTESObjectMISCEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectMISC

// @f4 0x1402f6750  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSMod {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_CATEGORY_TYPE kModObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    static_cast<OBJECT_TYPE>(110), kModObjectCategory> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ModObjectFactory*)
{
    return kModObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSMod

// @f4 0x1402f6760  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_GetObjectName

// @f4 0x1402f6770  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_TYPE kModObjectType = static_cast<OBJECT_TYPE>(110);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    kModObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ModObjectFactory*)
{
    return kModObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_GetObjectType

// @f4 0x1402f6780  shared/tesforms/objects/BGSMod_Object.h:294
namespace ns_BGSMod_Attachment_Mod_HasFilterKeyword {
struct Mod;

struct Mod
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
    void HasFilterKeyword();
};

void BGSTypedKeywordValueArray_4_HasKeyword(void*);

void Mod::HasFilterKeyword()
{
    BGSTypedKeywordValueArray_4_HasKeyword(&mb0);
}
}   // namespace ns_BGSMod_Attachment_Mod_HasFilterKeyword

// @f4 0x1402f6790  shared/tesforms/character/BGSKeyword.h:414
namespace ns_BGSTypedKeywordValueArray_2_HasKeyword {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int mode, uint16_t value);

struct Cls {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" bool BGSTypedKeywordValueArray_2_HasKeyword(Cls* self, void* apKeyword)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->unk08 > i) {
        do {
            uint16_t value = self->data[i];
            if (BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, value) == apKeyword) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_BGSTypedKeywordValueArray_2_HasKeyword

// @f4 0x1402f6810  shared/tesforms/character/BGSKeyword.h:414
namespace ns_BGSTypedKeywordValueArray_4_HasKeyword {
struct TESForm;
TESForm* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

struct FormIDList {
    bool BGSTypedKeywordValueArray_4_HasKeyword(TESForm* form);

    uint16_t* ids;
    uint32_t count;
};

// Whether the form is one of the listed type-4 forms.
bool FormIDList::BGSTypedKeywordValueArray_4_HasKeyword(TESForm* apKeyword) {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::InstantiationFilter, ids[i]) == apKeyword) {
            index = i;
            i = count;
        }
    }
    return index != 0xffffffff;
}
}   // namespace ns_BGSTypedKeywordValueArray_4_HasKeyword

// @f4 0x1402f6890  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSMod_Attachment_Mod_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSMod_Attachment_Mod_Hash(void* object, void* const& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSMod_Attachment_Mod_Hash

// @f4 0x1402f69b0  shared/tesforms/character/BGSKeyword.h:251
namespace ns_BGSTypedKeywordValue_2_Load_BSStreamer {
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

class TESFile;

class TESForm {
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {
public:
	enum KeywordType {
		KT_NONE = 0,
		KT_COMPONENT_TECH_LEVEL = 1,
		KT_ATTACH_POINT = 2
	};
	static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

namespace BSStreamer {
class ScrapStreamer {
public:
	void* unk00;
	void* unk08;
	const char* pCurrent;
	void* unk18;

	template <class T>
	T Read()
	{
		T kValue;
		char* pDest = (char*)&kValue;
		for (unsigned int i = 0; i < sizeof(T); ++i)
			pDest[i] = *pCurrent++;
		return kValue;
	}
};
}

template <int TYPE>
class BGSTypedKeywordValue {
public:
	unsigned short KeywordIndex;

	void Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1402f69b0
template <>
void BGSTypedKeywordValue<2>::Load(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
	unsigned int uiid = arStream.Read<unsigned int>();
	BGSKeyword* pKeyword;
	if (uiid && apOwner) {
		TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
		pKeyword = (BGSKeyword*)__RTDynamicCast(TESForm::GetFormByNumericID(uiid), 0, (void*)&typeid(TESForm), (void*)&typeid(BGSKeyword), 0);
	} else {
		// not resolved here: keep the raw id (null when no id was saved)
		pKeyword = (BGSKeyword*)(uintptr_t)uiid;
	}
	if (pKeyword)
		KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, BGSKeyword::KT_ATTACH_POINT);
}
}   // namespace ns_BGSTypedKeywordValue_2_Load_BSStreamer

// @f4 0x1402f6a70  shared/tesforms/character/BGSKeyword.h:241
uint64_t TESFile_GetChunkData_uint(uint64_t, uint64_t, uint32_t);
uint64_t BGSTypedKeywordValue_2_Load_uint(uint64_t, uint32_t, uint64_t);

uint64_t BGSTypedKeywordValue_2_Load_TESFile(uint64_t self, uint64_t apFile, uint64_t apOwner)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    TESFile_GetChunkData_uint(apFile, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = BGSTypedKeywordValue_2_Load_uint(self, value3, apOwner);
    return callResult2;
}

// @f4 0x1402f6ac0  shared/tesforms/character/BGSKeyword.h:261
namespace ns_BGSTypedKeywordValue_4_Load {


// The keyword slot table a form id is resolved through.
struct KeywordSlotArray {
    void** slots;
    uint32_t count;
};

void* TESForm_GetFile(KeywordSlotArray* array, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, void* entry);
void* TESForm_GetFormByNumericID(uint32_t formID);
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* keyword, uint32_t mode);

// Resolves a form id to its keyword and stores the keyword's index in the slot array.  src: reasoned name
void LoadKeywordSlot(uint16_t* out, uint32_t formID, KeywordSlotArray* apOwner)
{
    TESForm* form = (TESForm*)(uintptr_t)formID;      // the id is carried in the reference until it resolves
    uint32_t id = (uint32_t)(uintptr_t)form;
    if (id && apOwner) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(apOwner, -1));
        form = dynamic_cast<BGSKeyword*>((TESForm*)TESForm_GetFormByNumericID(id));
    }
    if (form)
        *out = BGSKeyword_GetIndexForTypedKeyword(form, BGSKeyword::InstantiationFilter);
}
}   // namespace ns_BGSTypedKeywordValue_4_Load

// @f4 0x1402f6b40  shared/tesforms/character/BGSKeyword.h:261
namespace ns_BGSTypedKeywordValue_5_Load {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSKeyword_RTTI_Type_Descriptor[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESForm_GetFile(__int64, int);
void TESForm_AddCompileIndex(__int64, __int64);
__int64 BGSKeyword_GetIndexForTypedKeyword(__int64, int);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

__int64 BGSTypedKeywordValue_5_Load(__int64 self, int auiID, __int64 apOwner)
{
    __int64 v1002;
    __int64 v1003;
    int v_lh1;
    unsigned int v1004;
    __int64 v1005;
    __int64 file;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1034;
    __int64 formByNumericID;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (unsigned int)((unsigned int)(auiID));
    v1003 = (__int64)((__int64)(self));
    v_lh1 = (int)((unsigned int)(v1002));
    if ((unsigned int)(auiID) != (unsigned int)0) {
        if ((__int64)(apOwner) != (__int64)0) {
            v1004 = (unsigned int)((int)(-1));
            v1005 = (__int64)((__int64)(apOwner));
            file = (__int64)TESForm_GetFile((__int64)(v1005), (int)((int)(v1004)));
            v1019 = (__int64)((__int64)&v_lh1);
            v1020 = (__int64)(file);
            TESForm_AddCompileIndex((__int64)(v1019), (__int64)(v1020));
            v1034 = (unsigned int)(v_lh1);
            formByNumericID = (__int64)TESForm_GetFormByNumericID((int)((int)(v1034)));
            v1048 = (__int64)((__int64)BGSKeyword_RTTI_Type_Descriptor);
            v1049 = (__int64)((__int64)TESForm_RTTI_Type_Descriptor);
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)(formByNumericID);
            v1002 = (__int64)RTDynamicCast((__int64)(v1051), (int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048), (int)((int)0));
        }
    }
    if (v1002 != (__int64)0) {
        v1064 = (unsigned int)((int)5);
        v1065 = (__int64)(v1002);
        v1002 = (__int64)BGSKeyword_GetIndexForTypedKeyword((__int64)(v1065), (int)((int)(v1064)));
        *(unsigned short*)((char*)(v1003)) = (unsigned short)((unsigned short)(v1002));
    }
    return (__int64)(v1002);
}
}   // namespace ns_BGSTypedKeywordValue_5_Load

// @f4 0x1402f6f00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSTypedKeywordValueArray

// @f4 0x1402f6f10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectMISC {
void BSTScatterTableKernel_NoOpFunctor_TESObjectMISC()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectMISC

// @f4 0x1402f6f20  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_BGSMod(void* value)
{
    return value;
}

// @f4 0x1402f6f30  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BGSMod_Attachment_Mod_TESObjectMISC_QKey(void* value)
{
    return value;
}

// @f4 0x1402f6f40  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSTypedKeywordValueArray(void* value)
{
    return value;
}

// @f4 0x1402f6f50  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_TESObjectMISC(void* value)
{
    return value;
}

// @f4 0x1402f6f60  shared/tesforms/objects/BGSMod_Object.h:274
namespace ns_BGSMod_Attachment_Mod_QLvlsPerTierScaledOffset {
struct Mod
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 strFullName;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 cModel;
    unsigned __int64 pTexturesA;
    unsigned __int64 pMaterialsA;
    unsigned __int64 pAddonsA;
    unsigned __int64 unk70;
    unsigned __int64 pSwapForm;
    unsigned __int64 unk80;
    unsigned __int64 pBuffer;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 AttachParents_pArray;
    unsigned __int64 unka8;
    unsigned __int64 FilterKeywords_pArray;
    unsigned __int64 unkb8;
    unsigned int unkc0;
    unsigned char cLvlsPerTierScaledOffset;
    unsigned char QLvlsPerTierScaledOffset() const;
};

unsigned char Mod::QLvlsPerTierScaledOffset() const
{
    return cLvlsPerTierScaledOffset;
}
}   // namespace ns_BGSMod_Attachment_Mod_QLvlsPerTierScaledOffset

// @f4 0x1402f6f70  shared/tesforms/objects/BGSMod_Object.h:272
namespace ns_BGSMod_Attachment_Mod_QMaxRank {
// An object with a byte flag at offset 0xC3.
struct Mod {
    uint8_t unk000[0xC3];
    bool cMaxRank;

    bool BGSMod_Attachment_Mod_QMaxRank();
};

// Returns the byte flag at 0xC3.
bool Mod::BGSMod_Attachment_Mod_QMaxRank()
{
    return cMaxRank;
}
}   // namespace ns_BGSMod_Attachment_Mod_QMaxRank

// @f4 0x1402f6f80  shared/tesforms/objects/BGSMod_Object.h:128
namespace ns_BGSMod_Attachment_LoadDataT_100_QOwner {
struct Obj {
    char m_pad_0x0[0x330];
    void* m_value;
};

void* BGSMod_Attachment_LoadDataT_100_QOwner(Obj* self) { return self->m_value; }
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_QOwner

// @f4 0x1402f6f90  shared/tesforms/objects/BGSMod_Object.h:126
namespace ns_BGSMod_Attachment_LoadDataT_100_QParent {
struct Obj { char m_pad[1]; };
Obj* BGSMod_Attachment_LoadDataT_100_QParent(Obj* self) { return (Obj*)(self + 0x338); }
}   // namespace ns_BGSMod_Attachment_LoadDataT_100_QParent

// @f4 0x1402f6fa0  bsmain/BSQueuedResourceCollection.h:45
namespace ns_BSQueuedResourceCollectionBase_QParent {
class QueuedFile;
struct BSQueuedResourceCollectionBase {
    uint64_t unk00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    QueuedFile* spParent;
    QueuedFile* QParent();
};

QueuedFile* BSQueuedResourceCollectionBase::QParent() {
    return spParent;
}
}   // namespace ns_BSQueuedResourceCollectionBase_QParent

// @f4 0x1402f6fb0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSMod(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1402f6fc0  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSMod(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x1402f6fd0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSTypedKeywordValueArray[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSTypedKeywordValueArray()
{
    return BSTScatterTableKernel_deadbeef_BGSTypedKeywordValueArray;
}

// @f4 0x1402f6fe0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESObjectMISC[];

void* BSTScatterTableKernel_QTerminatorAddr_TESObjectMISC()
{
    return BSTScatterTableKernel_deadbeef_TESObjectMISC;
}

// @f4 0x1402f6ff0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSTypedKeywordValueArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSTypedKeywordValueArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSTypedKeywordValueArray

// @f4 0x1402f7000  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectMISC

// @f4 0x1402f7010  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSTypedKeywordValueArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSTypedKeywordValueArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSTypedKeywordValueArray

// @f4 0x1402f7020  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESObjectMISC {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESObjectMISC(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESObjectMISC

// @f4 0x1402f7030  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7140  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectMISC {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TESObjectMISC(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectMISC
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7250  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSTypedKeywordValueArray {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSTypedKeywordValueArray(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSTypedKeywordValueArray

// @f4 0x1402f72a0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESObjectMISC {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESObjectMISC(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectMISC

// @f4 0x1402f72f0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSTypedKeywordValueArray {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSTypedKeywordValueArray(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSTypedKeywordValueArray(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSTypedKeywordValueArray

// @f4 0x1402f7310  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESObjectMISC {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_TESObjectMISC(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_TESObjectMISC(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectMISC

// @f4 0x1402f7330  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSTypedKeywordValueArray {
struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t available;
    uint32_t lastFreeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, bool* removed);

bool BSTScatterTableBase_RemoveImpl_BGSMod(HashTable* table, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSTypedKeywordValueArray(table, table->entries, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSTypedKeywordValueArray

// @f4 0x1402f7380  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectMISC {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_TESObjectMISC(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectMISC

// @f4 0x1402f73f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSTypedKeywordValueArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3

// @f4 0x1402f7540  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectMISC(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectMISC(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4

// @f4 0x1402f7690  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSTypedKeywordValueArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_3

// @f4 0x1402f7720  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESObjectMISC(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESObjectMISC(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BGSMod_Object_4

// @f4 0x1429c18b0  shared/tesforms/objects/BGSMod_Object.cpp:162
namespace ns_init_BGSMod_Attachment_AllLooseModMap {
extern uint8_t atexit_BGSMod_Attachment_AllLooseModMap;
void* atexit_atonexit(void*);

void* init_BGSMod_Attachment_AllLooseModMap(void) {
    return atexit_atonexit(&atexit_BGSMod_Attachment_AllLooseModMap);
}
}   // namespace ns_init_BGSMod_Attachment_AllLooseModMap

// @f4 0x1429c18c0  shared/tesforms/objects/BGSMod_Object.cpp:159
extern uint8_t atexit_BGSMod_Attachment_AllModAssociationsMap;
void* atexit_atonexit(void*);

void* init_BGSMod_Attachment_AllModAssociationsMap(void) {
    return atexit_atonexit(&atexit_BGSMod_Attachment_AllModAssociationsMap);
}

// @f4 0x1429c18d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSMod_Object[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMod_Object()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMod_Object, 0);
}

// @f4 0x1429c18e0  shared/tesforms/objects/BGSMod_Object.cpp:166
namespace ns_init_BGSMod_Attachment_FirstPersonSuffix {
class BSFixedString;

extern BSFixedString BGSMod_Attachment_FirstPersonSuffix;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BGSMod_Attachment_FirstPersonSuffix();
extern int atexit_atonexit(void (*cleanup)());

void init_BGSMod_Attachment_FirstPersonSuffix()
{
    BSFixedString_ctor_char(&BGSMod_Attachment_FirstPersonSuffix, "_1st");
    atexit_atonexit(atexit_BGSMod_Attachment_FirstPersonSuffix);
}
}   // namespace ns_init_BGSMod_Attachment_FirstPersonSuffix

// @f4 0x1429c1910  shared/tesforms/objects/BGSMod_Object.cpp:167
namespace ns_init_BGSMod_Attachment_HighResLODSuffix {
extern unsigned char BGSMod_Attachment_HighResLODSuffix[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BGSMod_Attachment_HighResLODSuffix();

void init_BGSMod_Attachment_HighResLODSuffix()
{
    BSFixedString_ctor_char(BGSMod_Attachment_HighResLODSuffix, "_1");
    atexit_atonexit(atexit_BGSMod_Attachment_HighResLODSuffix);
}
}   // namespace ns_init_BGSMod_Attachment_HighResLODSuffix

// @f4 0x1429c1940  shared/tesforms/objects/BGSMod_Object.cpp:59
namespace ns_init_InspectMenu_NullMod {
extern char InspectMenu_NullMod;
extern char str_Indicates_that_a_mod_is_standard_with_a;
extern char atexit_InspectMenu_NullMod;

void BGSDefaultObject_ctor(void* owner, const char* name, unsigned char flag, void* handler);
void atexit_atonexit(void* object);

void init_InspectMenu_NullMod(void)
{
    BGSDefaultObject_ctor(&InspectMenu_NullMod, "InspectMenu_NullMod_DO", 4, &str_Indicates_that_a_mod_is_standard_with_a);
    return atexit_atonexit(&atexit_InspectMenu_NullMod);
}
}   // namespace ns_init_InspectMenu_NullMod

// @f4 0x1429c1980  shared/tesforms/objects/BGSMod_Object.cpp:64
namespace ns_init_ModCreationSkillGlobalList {
extern unsigned char ModCreationSkillGlobalList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ModCreationSkillGlobalList();

void init_ModCreationSkillGlobalList()
{
    BGSDefaultObject_ctor(ModCreationSkillGlobalList, "ModCreationSkillGlobalList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillKeywordList_DO. If a mod/object has the keyword in the other list, the matching global in this list is added to the created mod rank.");
    atexit_atonexit(atexit_ModCreationSkillGlobalList);
}
}   // namespace ns_init_ModCreationSkillGlobalList

// @f4 0x1429c19c0  shared/tesforms/objects/BGSMod_Object.cpp:63
namespace ns_init_ModCreationSkillKeywordList {
extern unsigned char ModCreationSkillKeywordList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ModCreationSkillKeywordList();

void init_ModCreationSkillKeywordList()
{
    BGSDefaultObject_ctor(ModCreationSkillKeywordList, "ModCreationSkillKeywordList_DO", 0x5e, "This form list should contain the same number of items as ModCreationSkillGlobalList_DO. If a mod/object has the keyword in the list, the matching global in the other list is added to the created mod rank.");
    atexit_atonexit(atexit_ModCreationSkillKeywordList);
}
}   // namespace ns_init_ModCreationSkillKeywordList

// @f4 0x1429c1a00  shared/tesforms/objects/BGSMod_Object.cpp:189
extern unsigned char BGSMod_Attachment_OMODregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void BGSMod_Attachment_GetComponentsOMOD();

void init_BGSMod_Attachment_OMODregister()
{
    RegisterComponentAccessFunction_ctor(BGSMod_Attachment_OMODregister, 0x90, BGSMod_Attachment_GetComponentsOMOD);
}

// @f4 0x1429c1a20  shared/tesforms/objects/BGSMod_Object.cpp:164
namespace ns_init_BGSMod_Attachment_iDefaultObjectModKeywordChance {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char BGSMod_Attachment_iDefaultObjectModKeywordChance[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_BGSMod_Attachment_iDefaultObjectModKeywordChance();
int atexit_atonexit(void (*callback)());

// src: string iDefaultObjectModKeywordChance; registers the game setting and its exit handler.
int RegisterIDefaultObjectModKeywordChance() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(BGSMod_Attachment_iDefaultObjectModKeywordChance);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_BGSMod_Attachment_iDefaultObjectModKeywordChance);
}
}   // namespace ns_init_BGSMod_Attachment_iDefaultObjectModKeywordChance

// @f4 0x1429c1a80  shared/tesforms/objects/BGSMod_Object.cpp:69
namespace ns_init_iLootJoyEpicTiersAllowedBelow {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iLootJoyEpicTiersAllowedBelow[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyEpicTiersAllowedBelow();
int atexit_atonexit(void (*callback)());

// src: string iLootJoyEpicTiersAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicTiersAllowedBelow() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iLootJoyEpicTiersAllowedBelow);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iLootJoyEpicTiersAllowedBelow);
}
}   // namespace ns_init_iLootJoyEpicTiersAllowedBelow

// @f4 0x1429c1ae0  shared/tesforms/objects/BGSMod_Object.cpp:66
namespace ns_init_iLootJoyLevelsPerTier {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iLootJoyLevelsPerTier[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyLevelsPerTier();
int atexit_atonexit(void (*callback)());

// src: string iLootJoyLevelsPerTier; registers the game setting and its exit handler.
int RegisterILootJoyLevelsPerTier() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iLootJoyLevelsPerTier);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iLootJoyLevelsPerTier);
}
}   // namespace ns_init_iLootJoyLevelsPerTier

// @f4 0x1429c1b40  shared/tesforms/objects/BGSMod_Object.cpp:67
namespace ns_init_iLootJoyLvlsPerTierScaledOffset {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iLootJoyLvlsPerTierScaledOffset[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyLvlsPerTierScaledOffset();
int atexit_atonexit(void (*callback)());

// src: string iLootJoyLvlsPerTierScaledOffset; registers the game setting and its exit handler.
int RegisterILootJoyLvlsPerTierScaledOffset() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iLootJoyLvlsPerTierScaledOffset);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iLootJoyLvlsPerTierScaledOffset);
}
}   // namespace ns_init_iLootJoyLvlsPerTierScaledOffset

// @f4 0x1429c1ba0  shared/tesforms/objects/BGSMod_Object.cpp:70
namespace ns_init_iLootJoyMaxRankDefault {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iLootJoyMaxRankDefault[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyMaxRankDefault();
int atexit_atonexit(void (*callback)());

// src: string iLootJoyMaxRankDefault; registers the game setting and its exit handler.
int RegisterILootJoyMaxRankDefault() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iLootJoyMaxRankDefault);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iLootJoyMaxRankDefault);
}
}   // namespace ns_init_iLootJoyMaxRankDefault

// @f4 0x1429c1c00  shared/tesforms/objects/BGSMod_Object.cpp:68
namespace ns_init_iLootJoyStandardTiersAllowedBelow {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSetting iLootJoyStandardTiersAllowedBelow;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;
void SettingT_GameSettingCollection_InitCollection();
void atexit_iLootJoyStandardTiersAllowedBelow();
int atexit_atonexit(void (*cleanup)());

int init_iLootJoyStandardTiersAllowedBelow()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&iLootJoyStandardTiersAllowedBelow);
    *context = previous;
    return atexit_atonexit(atexit_iLootJoyStandardTiersAllowedBelow);
}
}   // namespace ns_init_iLootJoyStandardTiersAllowedBelow

// @f4 0x1429c1c60  shared/tesforms/objects/BGSMod_Object.cpp:187
extern void* sObjectModFactory;
extern void* ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_BGSMod_Attachment_sObjectModFactory();
int atexit_atonexit(void (*apFunc)());

void init_BGSMod_Attachment_sObjectModFactory()
{
	IFormFactory_RegisterFormFactory(0x90, &sObjectModFactory);
	sObjectModFactory = ConcreteObjectFormFactory_BGSMod_Attachment_Mod_144_110_1_vftable;
	atexit_atonexit(atexit_BGSMod_Attachment_sObjectModFactory);
}

// @f4 0x1429c1c90  shared/tesforms/objects/BGSMod_Object.cpp:72
namespace ns_init_sRankSuffix00 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix00[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix00();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix00; registers the game setting and its exit handler.
int RegisterSRankSuffix00() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix00);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix00);
}
}   // namespace ns_init_sRankSuffix00

// @f4 0x1429c1cf0  shared/tesforms/objects/BGSMod_Object.cpp:73
namespace ns_init_sRankSuffix01 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix01[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix01();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix01; registers the game setting and its exit handler.
int RegisterSRankSuffix01() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix01);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix01);
}
}   // namespace ns_init_sRankSuffix01

// @f4 0x1429c1d50  shared/tesforms/objects/BGSMod_Object.cpp:74
namespace ns_init_sRankSuffix02 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix02[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix02();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix02; registers the game setting and its exit handler.
int RegisterSRankSuffix02() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix02);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix02);
}
}   // namespace ns_init_sRankSuffix02

// @f4 0x1429c1db0  shared/tesforms/objects/BGSMod_Object.cpp:75
namespace ns_init_sRankSuffix03 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix03[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix03();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix03; registers the game setting and its exit handler.
int RegisterSRankSuffix03() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix03);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix03);
}
}   // namespace ns_init_sRankSuffix03

// @f4 0x1429c1e10  shared/tesforms/objects/BGSMod_Object.cpp:76
namespace ns_init_sRankSuffix04 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix04[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix04();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix04; registers the game setting and its exit handler.
int RegisterSRankSuffix04() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix04);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix04);
}
}   // namespace ns_init_sRankSuffix04

// @f4 0x1429c1e70  shared/tesforms/objects/BGSMod_Object.cpp:77
namespace ns_init_sRankSuffix05 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix05[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix05();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix05; registers the game setting and its exit handler.
int RegisterSRankSuffix05() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix05);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix05);
}
}   // namespace ns_init_sRankSuffix05

// @f4 0x1429c1ed0  shared/tesforms/objects/BGSMod_Object.cpp:78
namespace ns_init_sRankSuffix06 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix06[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix06();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix06; registers the game setting and its exit handler.
int RegisterSRankSuffix06() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix06);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix06);
}
}   // namespace ns_init_sRankSuffix06

// @f4 0x1429c1f30  shared/tesforms/objects/BGSMod_Object.cpp:79
namespace ns_init_sRankSuffix07 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix07[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix07();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix07; registers the game setting and its exit handler.
int RegisterSRankSuffix07() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix07);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix07);
}
}   // namespace ns_init_sRankSuffix07

// @f4 0x1429c1f90  shared/tesforms/objects/BGSMod_Object.cpp:80
namespace ns_init_sRankSuffix08 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix08[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix08();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix08; registers the game setting and its exit handler.
int RegisterSRankSuffix08() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix08);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix08);
}
}   // namespace ns_init_sRankSuffix08

// @f4 0x1429c1ff0  shared/tesforms/objects/BGSMod_Object.cpp:81
namespace ns_init_sRankSuffix09 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix09[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix09();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix09; registers the game setting and its exit handler.
int RegisterSRankSuffix09() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix09);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix09);
}
}   // namespace ns_init_sRankSuffix09

// @f4 0x1429c2050  shared/tesforms/objects/BGSMod_Object.cpp:82
namespace ns_init_sRankSuffix10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffix10[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffix10();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffix10; registers the game setting and its exit handler.
int RegisterSRankSuffix10() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffix10);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffix10);
}
}   // namespace ns_init_sRankSuffix10

// @f4 0x1429c20b0  shared/tesforms/objects/BGSMod_Object.cpp:83
namespace ns_init_sRankSuffixXX {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sRankSuffixXX[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sRankSuffixXX();
int atexit_atonexit(void (*callback)());

// src: string sRankSuffixXX; registers the game setting and its exit handler.
int RegisterSRankSuffixXX() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sRankSuffixXX);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sRankSuffixXX);
}
}   // namespace ns_init_sRankSuffixXX

// @f4 0x142b62dc0
namespace ns_atexit_BGSMod_Attachment_AllLooseModMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_AllLooseModMap_at_8;
void BSTScatterTableBase_dtor_TESObjectMISC(void *object);

void atexit_BGSMod_Attachment_AllLooseModMap() { BSTScatterTableBase_dtor_TESObjectMISC(&BGSMod_Attachment_AllLooseModMap_at_8); }
}   // namespace ns_atexit_BGSMod_Attachment_AllLooseModMap

// @f4 0x142b62dd0
namespace ns_atexit_BGSMod_Attachment_AllModAssociationsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_AllModAssociationsMap_at_8;
void BSTScatterTableBase_dtor_BGSTypedKeywordValueArray(void *object);

void atexit_BGSMod_Attachment_AllModAssociationsMap() { BSTScatterTableBase_dtor_BGSTypedKeywordValueArray(&BGSMod_Attachment_AllModAssociationsMap_at_8); }
}   // namespace ns_atexit_BGSMod_Attachment_AllModAssociationsMap

// @f4 0x142b62de0
namespace ns_atexit_BGSMod_Attachment_FirstPersonSuffix {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_FirstPersonSuffix;
void BSFixedString_dtor(void *object);

void atexit_BGSMod_Attachment_FirstPersonSuffix() { BSFixedString_dtor(&BGSMod_Attachment_FirstPersonSuffix); }
}   // namespace ns_atexit_BGSMod_Attachment_FirstPersonSuffix

// @f4 0x142b62df0
namespace ns_atexit_BGSMod_Attachment_HighResLODSuffix {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMod_Attachment_HighResLODSuffix;
void BSFixedString_dtor(void *object);

void atexit_BGSMod_Attachment_HighResLODSuffix() { BSFixedString_dtor(&BGSMod_Attachment_HighResLODSuffix); }
}   // namespace ns_atexit_BGSMod_Attachment_HighResLODSuffix

// @f4 0x142b62e00
namespace ns_atexit_InspectMenu_NullMod {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectMenu_NullMod;
void BGSDefaultObject_dtor(void *object);

void atexit_InspectMenu_NullMod() { BGSDefaultObject_dtor(&InspectMenu_NullMod); }
}   // namespace ns_atexit_InspectMenu_NullMod

// @f4 0x142b62e10
namespace ns_atexit_ModCreationSkillGlobalList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModCreationSkillGlobalList;
void BGSDefaultObject_dtor(void *object);

void atexit_ModCreationSkillGlobalList() { BGSDefaultObject_dtor(&ModCreationSkillGlobalList); }
}   // namespace ns_atexit_ModCreationSkillGlobalList

// @f4 0x142b62e20
namespace ns_atexit_ModCreationSkillKeywordList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModCreationSkillKeywordList;
void BGSDefaultObject_dtor(void *object);

void atexit_ModCreationSkillKeywordList() { BGSDefaultObject_dtor(&ModCreationSkillKeywordList); }
}   // namespace ns_atexit_ModCreationSkillKeywordList

// @f4 0x142b62e30
namespace ns_atexit_BGSMod_Attachment_iDefaultObjectModKeywordChance {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting BGSMod_Attachment_iDefaultObjectModKeywordChance;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_BGSMod_Attachment_iDefaultObjectModKeywordChance()
{
    BGSMod_Attachment_iDefaultObjectModKeywordChance.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&BGSMod_Attachment_iDefaultObjectModKeywordChance);
    Setting_dtor(&BGSMod_Attachment_iDefaultObjectModKeywordChance);
}
}   // namespace ns_atexit_BGSMod_Attachment_iDefaultObjectModKeywordChance

// @f4 0x142b62e70
namespace ns_atexit_iLootJoyEpicTiersAllowedBelow {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLootJoyEpicTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iLootJoyEpicTiersAllowedBelow;

void SettingDestructor_iLootJoyEpicTiersAllowedBelow()
{
    iLootJoyEpicTiersAllowedBelow = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iLootJoyEpicTiersAllowedBelow);

    Setting_dtor(&iLootJoyEpicTiersAllowedBelow);
}
}   // namespace ns_atexit_iLootJoyEpicTiersAllowedBelow

// @f4 0x142b62eb0
namespace ns_atexit_iLootJoyLevelsPerTier {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLootJoyLevelsPerTier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iLootJoyLevelsPerTier;

void SettingDestructor_iLootJoyLevelsPerTier()
{
    iLootJoyLevelsPerTier = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iLootJoyLevelsPerTier);

    Setting_dtor(&iLootJoyLevelsPerTier);
}
}   // namespace ns_atexit_iLootJoyLevelsPerTier

// @f4 0x142b62ef0
namespace ns_atexit_iLootJoyLvlsPerTierScaledOffset {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLootJoyLvlsPerTierScaledOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iLootJoyLvlsPerTierScaledOffset;

void SettingDestructor_iLootJoyLvlsPerTierScaledOffset()
{
    iLootJoyLvlsPerTierScaledOffset = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iLootJoyLvlsPerTierScaledOffset);

    Setting_dtor(&iLootJoyLvlsPerTierScaledOffset);
}
}   // namespace ns_atexit_iLootJoyLvlsPerTierScaledOffset

// @f4 0x142b62f30
namespace ns_atexit_iLootJoyMaxRankDefault {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLootJoyMaxRankDefault" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iLootJoyMaxRankDefault;

void SettingDestructor_iLootJoyMaxRankDefault()
{
    iLootJoyMaxRankDefault = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iLootJoyMaxRankDefault);

    Setting_dtor(&iLootJoyMaxRankDefault);
}
}   // namespace ns_atexit_iLootJoyMaxRankDefault

// @f4 0x142b62f70
namespace ns_atexit_iLootJoyStandardTiersAllowedBelow {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLootJoyStandardTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *iLootJoyStandardTiersAllowedBelow;

void SettingDestructor_iLootJoyStandardTiersAllowedBelow()
{
    iLootJoyStandardTiersAllowedBelow = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&iLootJoyStandardTiersAllowedBelow);

    Setting_dtor(&iLootJoyStandardTiersAllowedBelow);
}
}   // namespace ns_atexit_iLootJoyStandardTiersAllowedBelow

// @f4 0x142b62fb0
extern unsigned char ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable[];
extern void* sObjectModFactory;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void atexit_BGSMod_Attachment_sObjectModFactory()
{
    sObjectModFactory = ConcreteFormFactory_BGSMod_Attachment_Mod_144_vftable;
    IFormFactory_UnregisterFormFactory(0x90);
    IFormFactory_dtor(&sObjectModFactory);
}

// @f4 0x142b62fe0
namespace ns_atexit_sRankSuffix00 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix00" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix00;

void SettingDestructor_sRankSuffix00()
{
    sRankSuffix00 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix00);

    Setting_dtor(&sRankSuffix00);
}
}   // namespace ns_atexit_sRankSuffix00

// @f4 0x142b63020
namespace ns_atexit_sRankSuffix01 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix01" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix01;

void SettingDestructor_sRankSuffix01()
{
    sRankSuffix01 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix01);

    Setting_dtor(&sRankSuffix01);
}
}   // namespace ns_atexit_sRankSuffix01

// @f4 0x142b63060
namespace ns_atexit_sRankSuffix02 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix02" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix02;

void SettingDestructor_sRankSuffix02()
{
    sRankSuffix02 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix02);

    Setting_dtor(&sRankSuffix02);
}
}   // namespace ns_atexit_sRankSuffix02

// @f4 0x142b630a0
namespace ns_atexit_sRankSuffix03 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix03" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix03;

void SettingDestructor_sRankSuffix03()
{
    sRankSuffix03 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix03);

    Setting_dtor(&sRankSuffix03);
}
}   // namespace ns_atexit_sRankSuffix03

// @f4 0x142b630e0
namespace ns_atexit_sRankSuffix04 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix04" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix04;

void SettingDestructor_sRankSuffix04()
{
    sRankSuffix04 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix04);

    Setting_dtor(&sRankSuffix04);
}
}   // namespace ns_atexit_sRankSuffix04

// @f4 0x142b63120
namespace ns_atexit_sRankSuffix05 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix05" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix05;

void SettingDestructor_sRankSuffix05()
{
    sRankSuffix05 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix05);

    Setting_dtor(&sRankSuffix05);
}
}   // namespace ns_atexit_sRankSuffix05

// @f4 0x142b63160
namespace ns_atexit_sRankSuffix06 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix06" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix06;

void SettingDestructor_sRankSuffix06()
{
    sRankSuffix06 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix06);

    Setting_dtor(&sRankSuffix06);
}
}   // namespace ns_atexit_sRankSuffix06

// @f4 0x142b631a0
namespace ns_atexit_sRankSuffix07 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix07" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix07;

void SettingDestructor_sRankSuffix07()
{
    sRankSuffix07 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix07);

    Setting_dtor(&sRankSuffix07);
}
}   // namespace ns_atexit_sRankSuffix07

// @f4 0x142b631e0
namespace ns_atexit_sRankSuffix08 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix08" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix08;

void SettingDestructor_sRankSuffix08()
{
    sRankSuffix08 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix08);

    Setting_dtor(&sRankSuffix08);
}
}   // namespace ns_atexit_sRankSuffix08

// @f4 0x142b63220
namespace ns_atexit_sRankSuffix09 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix09" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix09;

void SettingDestructor_sRankSuffix09()
{
    sRankSuffix09 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix09);

    Setting_dtor(&sRankSuffix09);
}
}   // namespace ns_atexit_sRankSuffix09

// @f4 0x142b63260
namespace ns_atexit_sRankSuffix10 {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffix10" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffix10;

void SettingDestructor_sRankSuffix10()
{
    sRankSuffix10 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffix10);

    Setting_dtor(&sRankSuffix10);
}
}   // namespace ns_atexit_sRankSuffix10

// @f4 0x142b632a0
namespace ns_atexit_sRankSuffixXX {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sRankSuffixXX" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sRankSuffixXX;

void SettingDestructor_sRankSuffixXX()
{
    sRankSuffixXX = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sRankSuffixXX);

    Setting_dtor(&sRankSuffixXX);
}
}   // namespace ns_atexit_sRankSuffixXX
