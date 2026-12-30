// Functions of bsshader/shaders/BSGrassShaderProperty in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "types/BSLight.h"
#include "types/BSRenderPass.h"

// @f4 0x1428254a0  bsshader/shaders/BSGrassShaderProperty.cpp:154
namespace ns_BSGrassShaderProperty_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kGrass = 0x1c
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& kCloning);

protected:
    unsigned char m_padding[232 - 16];
};

class BSRenderPass;
class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    __declspec(nothrow) BSGrassShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

private:
    void* TextureFilename;
    int TextureClampMode;
    float fWavePeriod;
    float fPreviousTimer;
    unsigned char m_pad0[4];
    BSRenderPass* pDepthRenderPass;
    unsigned char m_pad1[48];
};

static_assert(sizeof(BSGrassShaderProperty) == 312, "layout");

// src: PC_PDB_2019 0x1428254a0
NiObject* BSGrassShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kGrass);
    BSGrassShaderProperty* clone = new BSGrassShaderProperty;
    BSLightingShaderProperty::CopyMembers(clone, arCloneData);
    clone->TextureClampMode = TextureClampMode;
    clone->fWavePeriod = fWavePeriod;
    return clone;
}
}   // namespace ns_BSGrassShaderProperty_CreateClone

// @f4 0x142825790  bsshader/shaders/BSGrassShaderProperty.cpp:125
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGrassShaderProperty_dtor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142825790 (function name)
// src: PDB 1.10.155 (class, base, member and method names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.



// src: PDB 1.10.155 (the destructor; the size, 0x8)
class BSFixedString
{
public:
    ~BSFixedString();

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor and Clear with its parameter);
// both with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the light list; the counters before it are not used here)
class BSShaderPropertyLightData
{
public:
    uint8_t unknown000[0x10];
    BSTArray<BSLight*, BSTArrayHeapAllocator> lLightList;
};

// src: PDB 1.10.155 (the nested pass array, the virtual destructor); a private stand-in until include/ has it
class BSShaderProperty
{
public:
    class RenderPassArray;

    virtual ~BSShaderProperty();
};

// src: PDB 1.10.155 (member, the destructor and Clear); the destructor with the body of the game's own copy
// (0x1427bcb10)
class BSShaderProperty::RenderPassArray
{
public:
    ~RenderPassArray() { Clear(); }

    void Clear();

private:
    BSRenderPass* pPassList;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0xE8); a private stand-in until include/ has it
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSLightingShaderProperty();

private:
    uint8_t unknown008[0xE0];
};

// src: PDB 1.10.155 (members, the virtual destructor); a private stand-in until include/ has it
class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    virtual ~BSGrassShaderProperty();

private:
    BSFixedString TextureFilename;
    uint8_t unknown0f0[0x18];
    BSShaderPropertyLightData kLightData;
    BSShaderProperty::RenderPassArray kDepthRenderPassList;
};

// The grass property's members are released by their own destructors: the depth passes, the light list and the
// texture's name.
BSGrassShaderProperty::~BSGrassShaderProperty()
{
}
}   // namespace ns_BSGrassShaderProperty_dtor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
