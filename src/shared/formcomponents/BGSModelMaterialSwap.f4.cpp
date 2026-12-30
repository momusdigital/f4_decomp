// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "types/BGSMaterialSwap.h"
#include "types/TESModel.h"

// @f4 0x140052f20  shared/formcomponents/BGSModelMaterialSwap.cpp:177
namespace ns_BGSModelMaterialSwap_CopyComponent {
extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext
{
    int32_t previous;

    AutoMemContext(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previous;
    }
};

// src: RTTI



// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x140052f20
void BGSModelMaterialSwap::CopyComponent(BaseFormComponent* apCopyFC)
{
    AutoMemContext context(0x62);
    TESModel::CopyComponent(apCopyFC);
    BGSModelMaterialSwap* pOther = dynamic_cast<BGSModelMaterialSwap*>(apCopyFC);
    if (pOther) {
        fColorRemappingIndex = pOther->fColorRemappingIndex;
    }
}
}   // namespace ns_BGSModelMaterialSwap_CopyComponent

// @f4 0x1429a2920  shared/formcomponents/BGSModelMaterialSwap.cpp:78
namespace ns_init_bRenamePropertiesOnMaterialSwap {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace ns_init_bRenamePropertiesOnMaterialSwap

// @f4 0x142b52890
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
