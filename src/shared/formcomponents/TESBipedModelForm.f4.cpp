// Functions of shared/formcomponents/TESBipedModelForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BGSMessageIcon.h"

// @f4 0x14014d570  shared/formcomponents/TESBipedModelForm.cpp:49
namespace ns_TESBipedModelForm_dtor {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    virtual ~BGSModelMaterialSwap();
    char data[0x40 - 8];
};

class TESTexture : public BaseFormComponent
{
public:
    virtual ~TESTexture();
    char data[0x10 - 8];
};


class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char data[0x30 - 8];
};

class TESModelRDT : public TESModel
{
public:
    char data2[0x40 - 0x30];
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    // src: PC_PDB_2019 0x14014d570
    virtual ~TESBipedModelForm() throw();

    BGSModelMaterialSwap worldModel[2];     // 0x08
    TESTexture inventoryIcon[2];            // 0x88
    BGSMessageIcon messageIcon[2];          // 0xa8
    TESModelRDT ConstraintTemplate;         // 0xd8
};

TESBipedModelForm::~TESBipedModelForm() throw()
{
    BaseFormComponent* world0 = &worldModel[0];
    world0->ClearDataComponent();
    BaseFormComponent* world1 = &worldModel[1];
    world1->ClearDataComponent();
    BaseFormComponent* icon0 = &inventoryIcon[0];
    icon0->ClearDataComponent();
    BaseFormComponent* icon1 = &inventoryIcon[1];
    icon1->ClearDataComponent();
    BaseFormComponent* constraint = &ConstraintTemplate;
    constraint->ClearDataComponent();
}
}   // namespace ns_TESBipedModelForm_dtor
