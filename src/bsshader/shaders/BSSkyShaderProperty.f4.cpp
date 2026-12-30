// Functions of bsshader/shaders/BSSkyShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/NiStream.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"
#include "types/BSShaderProperty.h"

// @f4 0x14287c1b0  bsshader/shaders/BSSkyShaderProperty.cpp:61
namespace ns_BSSkyShaderProperty_PostLinkObject {

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_5A = 0x5A
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};
class NiTexture;


class NiObjectNET {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
};




class BSShaderManager {
public:
    static void GetTexture(const char* name, bool demand, NiPointer<NiTexture>& texture, bool normalMap, bool srgb, bool mipmaps);
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    virtual void PostLinkObject(NiStream& stream);

    uint64_t unk70;
    uint64_t unk78;
    NiPointer<NiTexture> spBaseTexture;   // +0x80
    uint64_t unk88;
    uint64_t unk90;
    BSFixedString BaseTextureName;        // +0x98
    uint64_t unkA0;
    uint32_t eSkyObjectType;              // +0xA8
};

// src: PC_PDB_2019 0x14287c1b0
void BSSkyShaderProperty::PostLinkObject(NiStream& kStream)
{
    AutoMemContext context(MC_UNK_5A, false, 0, 0);
    NiObjectNET::PostLinkObject(kStream);
    if (BaseTextureName.QLength() != 0 && eSkyObjectType != 3) {
        BSShaderManager::GetTexture(BaseTextureName.QString(), true, spBaseTexture, false, true, false);
    }
}
}   // namespace ns_BSSkyShaderProperty_PostLinkObject
