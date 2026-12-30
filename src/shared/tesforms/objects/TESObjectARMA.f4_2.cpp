// Functions of shared/tesforms/objects/TESObjectARMA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "TESForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/OBJ_ARMA.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSListForm.h"
#include "types/BGSFootstepSet.h"
#include "types/TESObject.h"
#include "types/TESRace.h"

// @f4 0x14032df20  shared/tesforms/objects/TESObjectARMA.cpp:58
namespace ns_TESObjectARMA_dtor {
// The base of every form and form component.  src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

class TESFile;




// src: PC_PDB_2019 TESRaceForm
class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};






// src: PC_PDB_2019 0x141b10fc0 (BSTArrayBase::~BSTArrayBase)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// src: PC_PDB_2019 0x141b11250 (BSTArrayHeapAllocator::~BSTArrayHeapAllocator)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 BSTArray<T,BSTArrayHeapAllocator>
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BGSTextureSet;
class BGSArtObject;

// An armor addon: the models a piece of armor shows on each race.  src: PC_PDB_2019 TESObjectARMA
class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    virtual ~TESObjectARMA();

    OBJ_ARMA data;  // +0x40
    BGSModelMaterialSwap bipedModel[2];  // +0x50
    BGSModelMaterialSwap bipedModelFacebones[2];  // +0xd0
    BGSModelMaterialSwap bipedModel1stPerson[2];  // +0x150
    BGSTextureSet* pSkinTexturesA[2];  // +0x1d0
    BGSListForm* pSkinTextureSwapListsA[2];  // +0x1e0
    BSTArray<TESRace*> AdditionalRaces;  // +0x1f0
    BGSFootstepSet* pFootstepSet;  // +0x208
    BGSArtObject* pArtObject;  // +0x210
    void* pScaleModifiers[2];  // +0x218  BSTHashMap<BSFixedString,NiPoint3>* (not touched here)
};

// src: PC_PDB_2019 0x14032df20
TESObjectARMA::~TESObjectARMA()
{
    bipedModel[0].ClearDataComponent();
    bipedModel[1].ClearDataComponent();
    bipedModelFacebones[0].ClearDataComponent();
    bipedModelFacebones[1].ClearDataComponent();
    bipedModel1stPerson[0].ClearDataComponent();
    bipedModel1stPerson[1].ClearDataComponent();
}
}   // namespace ns_TESObjectARMA_dtor
