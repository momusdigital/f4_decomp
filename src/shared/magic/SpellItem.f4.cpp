// Functions of shared/magic/SpellItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "types/BGSEquipSlot.h"
#include "enums/MagicSystem.h"

// @f4 0x14007d340  shared/magic/SpellItem.cpp:54
namespace ns_SpellItem_ctor {
class BGSPerk;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};

class TESFullName : public BaseFormComponent
{
public:
    void* fullName;
};


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t pKeywordsA;
    uint64_t unk18;
    uint64_t unk20;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    MagicItem();

    virtual void InitializeData();

    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pAVEffectSetting;
    uint64_t unkC0;
    uint64_t spPreloadedItem_pPtr;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipType();

    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
    virtual void GetEquipSlot();
    virtual void SetEquipSlot(BGSEquipSlot* apSlot);

    BGSEquipSlot* pEquipSlot;
};

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    BGSMenuDisplayObject();

    TESBoundObject* pMenuDisplayObject;
};

class TESDescription : public BaseFormComponent
{
public:
    TESDescription();

    uint64_t unk08;
    uint64_t unk10;
};

// The default equip slot for spells.
extern BGSEquipSlot* SpellEquipSlot_pForm;

enum
{
    FORM_TYPE_SPELL = 0x19
};

class SpellItem : public MagicItem, public BGSEquipType, public BGSMenuDisplayObject, public TESDescription
{
public:
    struct Data
    {
        Data() : iCostOverride(-1), uiFlags(0), eSpellType(0), fChargeTime(0.0f), eCastingType(3), eDelivery(5), fCastDuration(0.0f) { uint64_t* p = (uint64_t*)&fCastDuration; *p = 0; }

        int32_t iCostOverride;
        uint32_t uiFlags;
        int32_t eSpellType;
        float fChargeTime;
        int32_t eCastingType;
        int32_t eDelivery;
        float fCastDuration;
        float fRange;
        BGSPerk* pCastingPerk;
    };

    SpellItem();

    Data data;
};

// src: PC_PDB_2019 0x14007d340
SpellItem::SpellItem()
{
    formType = FORM_TYPE_SPELL;
    data.iCostOverride = -1;
    data.uiFlags = 0;
    data.eSpellType = MagicSystem::SPELL;
    data.fChargeTime = 0.0f;
    data.eCastingType = 3;
    data.eDelivery = MagicSystem::DELIVERY_COUNT;
    data.fRange = 0.0f;
    data.pCastingPerk = 0;
    MagicItem::InitializeData();
    BGSEquipType* pEquipType = this;
    pEquipType->SetEquipSlot(SpellEquipSlot_pForm);
}
}   // namespace ns_SpellItem_ctor

// @f4 0x14007e450  shared/fileio/TESFile.h:638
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
void SpellItem_Data_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_SpellItem_Data(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        SpellItem_Data_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x142b542e0
namespace ns_atexit_sSpellItemFactory {
// Destroys the global ConcreteFormFactory<SpellItem, 25>: clears the factory slot of form type 25 (0x19), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class SpellItem;  // src: RTTI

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

// The global factory for SpellItem (form type 25).
extern ConcreteFormFactory<SpellItem, 25> sSpellItemFactory;

// Destroys the global factory at shutdown.
void atexit_sSpellItemFactory()
{
    sSpellItemFactory.ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSpellItemFactory
