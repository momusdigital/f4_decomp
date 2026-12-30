// Functions of shared/tesforms/objects/TESObjectARMO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/TESMagicTargetForm.h"

// @f4 0x140331710  shared/tesforms/objects/TESObjectARMO.cpp:80
namespace ns_TESObjectARMO_ctor {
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

// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESEnchantableForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESEnchantableForm();
    virtual ~TESEnchantableForm();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESBipedModelForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESBipedModelForm();
    virtual ~TESBipedModelForm();
    uint8_t pad08[0x100];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBipedObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBipedObjectForm();
    virtual ~BGSBipedObjectForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBlockBashData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBlockBashData();
    virtual ~BGSBlockBashData();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInstanceNamingRulesForm();
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad08[0x8];
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};
// The base of an object's instance data.  src: PC_PDB_2019 (class name)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A piece of armor or clothing.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectARMO();
    virtual ~TESObjectARMO();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // The armor's own instance data.  src: PC_PDB_2019 (class name); layout src: reasoned
    class InstanceData : public TBO_InstanceData {
    public:
        InstanceData()
            : enchantments(0), materialSwaps(0), blockBashData(0), keywords(0), damageTypes(0), actorValues(0),
              weight(0.0f), colorRemappingIndex(3.402823466e+38f), value(0), health(0), rating(0), stagger(0)
        {
        }
        void* enchantments;          // +10
        void* materialSwaps;         // +18
        void* blockBashData;         // +20
        void* keywords;              // +28
        void* damageTypes;           // +30
        void* actorValues;           // +38
        float weight;                // +40
        float colorRemappingIndex;   // +44
        uint32_t value;              // +48
        uint32_t health;             // +4C
        uint32_t rating;             // +50
        uint32_t stagger;            // +54
    };

    InstanceData data;                                      // +250
    // BSTArray<TESObjectARMO::ArmorAddon>; the element type is not needed here.
    BSTArray<void*, BSTArrayHeapAllocator> ModelArray;      // +2A8
    TESObjectARMO* pTemplate;                               // +2C0
    BGSAttachParentArray AttachParents;                     // +2C8
};

// Builds an empty armor form and sets its data to the defaults.
// src: PC_PDB_2019 0x140331710
TESObjectARMO::TESObjectARMO()
{
    formType = 0x1d;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESObjectARMO::InitializeData();
}
}   // namespace ns_TESObjectARMO_ctor

// @f4 0x140332660  shared/tesforms/objects/TESObjectARMO.cpp:318
namespace ns_TESObjectARMO_CopyHelper {
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at BSTArrayBase_IAllocatorFunctor_vftable) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int uiIndex) const { return GetData()[uiIndex]; }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Makes room for one more element and returns its index, or -1 when the array could not grow.
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }

    unsigned int Add(const T& arValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF) {
            new (GetData() + uiIndex) T(arValue);
        }
        return uiIndex;
    }
};

class TESObjectARMA;

class TESObjectARMO {
public:
    // The values of one armor instance.
    struct InstanceData {
        const InstanceData& operator=(const InstanceData& arOther);

        char unk00[0x58];
    };

    // One of the armor's models, with the index it is attached at.
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    void CopyHelper(TESObjectARMO* apCopy);

    char unk000[0x250];
    InstanceData Data;
    BSTArray<ArmorAddon> ModelArray;
};

// src: PC_PDB_2019 0x140332660
void TESObjectARMO::CopyHelper(TESObjectARMO* apCopy)
{
    Data = apCopy->Data;
    ModelArray.Clear();
    for (unsigned int i = 0; i < apCopy->ModelArray.GetSize(); ++i) {
        ModelArray.Add(apCopy->ModelArray[i]);
    }
}
}   // namespace ns_TESObjectARMO_CopyHelper
