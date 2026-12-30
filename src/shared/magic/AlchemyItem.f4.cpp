// Functions of shared/magic/AlchemyItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/BGSLocalizedString.h"

// @f4 0x140069920  shared/magic/AlchemyItem.cpp:63
namespace ns_AlchemyItem_ctor {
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
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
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

// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's message icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMessageIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    uint8_t pad08[0x10];
};
// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's equip slot type.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's pick-up and put-down sounds.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A form's crafting sound.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSCraftingUseSound : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSCraftingUseSound();
    virtual ~BGSCraftingUseSound();
    uint8_t pad08[0x8];
};
// A form's description.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

class SpellItem;
class BGSSoundDescriptorForm;
// A form with magic effects.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    MagicItem();
    virtual ~MagicItem();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // The data every magic item has.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
    struct Data {
        Data() : iCostOverride(-1), iFlags(0) {}
        int iCostOverride;
        unsigned int iFlags;
    };
    uint8_t pad98[0x38];
};

// A potion, food or drug.  src: PC_PDB_2019 (class name, bases, field names)
class AlchemyItem : public MagicItem, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon, public TESWeightForm,
                    public BGSEquipType, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds,
                    public BGSCraftingUseSound, public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    AlchemyItem();
    virtual ~AlchemyItem();
    // Clears the data, then the magic item's.  src: reasoned
    virtual void InitializeData()
    {
        data.Clear();
        MagicItem::InitializeData();
    }

    // The potion's data.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
    struct Data : public MagicItem::Data {
        Data() { Clear(); }
        // src: reasoned
        void Clear()
        {
            iCostOverride = -1;
            iFlags = 0;
            pAddictionItem = 0;
            fAddictionChance = 0;
            pConsumptionSound = 0;
        }
        SpellItem* pAddictionItem;
        float fAddictionChance;
        BGSSoundDescriptorForm* pConsumptionSound;
        BGSLocalizedString AddictionName;
    };

    Data data;                     // +1A8
    TESIcon MessageIcon;           // +1D0
};

// Builds an empty potion.
// src: PC_PDB_2019 0x140069920
AlchemyItem::AlchemyItem()
{
    formType = 0x30;
#ifdef __clang__
    MagicItem::InitializeData();
#else
    InitializeData();
#endif
}
}   // namespace ns_AlchemyItem_ctor

// @f4 0x14006a610  shared/fileio/TESFile.h:638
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
void AlchemyItem_Data_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_AlchemyItem_Data(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        AlchemyItem_Data_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x142b52aa0
namespace ns_atexit_sAlchemyFactory {
// Destroys the global ConcreteFormFactory<AlchemyItem, 48>: clears the factory slot of form type 48 (0x30), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class AlchemyItem;  // src: RTTI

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

// The global factory for AlchemyItem (form type 48).
extern ConcreteFormFactory<AlchemyItem, 48> sAlchemyFactory;

// Destroys the global factory at shutdown.
void atexit_sAlchemyFactory()
{
    sAlchemyFactory.ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAlchemyFactory
