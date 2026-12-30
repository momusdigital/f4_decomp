// Functions of shared/tesforms/objects/TESFurniture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESFullName.h"
#include "types/TESWaterForm.h"

// @f4 0x140314270  shared/tesforms/objects/TESFurniture.cpp:171
namespace ns_TESFurniture_ctor {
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
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// An activator.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
                      public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectACTI();
    virtual ~TESObjectACTI();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSSoundDescriptorForm* pSoundLoop;      // +128
    BGSSoundDescriptorForm* pSoundActivate;  // +130
    TESWaterForm* pWaterForm;                // +138
    uint16_t uiFlags;                        // +140
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// A BSTArray on the heap (of EntryPointData, of BSFurnitureMarker).  src: PC_PDB_2019 (class name BSTArray)
struct FurnitureArray {
    FurnitureArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    // Frees the block and empties the array.  src: reasoned (the game inlines BSTArray::clear)
    void Clear() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// The parents a form can attach to.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    ~BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A workbench's type.  src: PC_PDB_2019 (class name); layout src: reasoned (one byte, cleared)
struct WorkbenchData {
    WorkbenchData() : benchType(0) {}
    uint8_t benchType;
};

// A piece of furniture.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESFurniture : public TESObjectACTI {
public:
    // src: PC_PDB_2019 (bound name)
    TESFurniture();
    virtual ~TESFurniture();

    FurnitureArray EntryPointDataArray;   // +148  src: PC_PDB_2019 (layout)
    BGSAttachParentArray AttachParents;   // +160  src: PC_PDB_2019 (layout)
    WorkbenchData WBData;                 // +178  src: PC_PDB_2019 (layout)
    uint32_t iFurnFlags;                  // +17C  src: PC_PDB_2019 (layout)
    TESForm* pAssociatedForm;             // +180  src: PC_PDB_2019 (layout)
    FurnitureArray MarkersArray;          // +188  src: PC_PDB_2019 (layout)
};

// Builds empty furniture: no entry points or markers, then the activator's data defaults, and marks it initialized.
// src: PC_PDB_2019 0x140314270
TESFurniture::TESFurniture()
{
    formType = 0x2a;
    iFurnFlags = 0;
    pAssociatedForm = 0;
    MarkersArray.Clear();
    TESObjectACTI::InitializeData();
    SetInitialized(true);
}
}   // namespace ns_TESFurniture_ctor
