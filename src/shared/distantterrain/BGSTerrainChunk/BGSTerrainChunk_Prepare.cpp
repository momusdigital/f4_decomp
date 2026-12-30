#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "types/BGSTerrainNode.h"

// src: PDB 1.10.155 (operator new and its parameter)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (enumeration, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_LOD_LAND = 0x52
};

// src: PDB 1.10.155 (member, constructor, destructor, Enter, Leave and their parameters); the thread's memory context
// is the shared thread-local word
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiUpdateData;

// src: PDB 1.10.155 (primary vtable slots 2 to 39; the slots this function does not call are named by their offset)
class NiAVObject : public NiObject
{
};

// src: PDB 1.10.155 (the member, the constructors, the destructor and the assignments)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base)
class NiTexture : public NiObject
{
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    uint8_t unknown008[0x30];
};

// src: reasoned (the land material's texture slots, past the shader material base; its full layout is unproven here)
class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    uint8_t unknown038[0x98];
    NiPointer<NiTexture> spNoiseTexture;
    NiPointer<NiTexture> spDetailNormalTexture;
};

// src: PDB 1.10.155 (primary vtable slots 40 to 42, the member at 0x58 and SetMaterial)
class BSShaderProperty : public NiObject
{
public:
    virtual int Type() const;
    virtual void Update(NiUpdateData& arData);
    virtual bool SetupGeometry(BSGeometry* apGeometry);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    uint8_t unknown010[0x48];
    BSShaderMaterial* pMaterial;
    uint8_t unknown060[0x10];
};

// src: PDB 1.10.155 (the member at 0x70)
class BSWaterShaderProperty : public BSShaderProperty
{
public:
    BSWaterShaderProperty();

    unsigned int uiWaterFlags;
    uint8_t unknown074[0x4c];
};

// src: PDB 1.10.155 (base; the constructor and destructor the loop calls)
class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    BSWaterShaderMaterial();
    virtual ~BSWaterShaderMaterial();

    uint8_t unknown038[0x130];
};

// src: reasoned (the shader property slot at 0x138)
class BSGeometry : public NiAVObject
{
public:
    uint8_t unknown010[0x128];
    NiPointer<BSShaderProperty> spShaderProperty;
};

// src: reasoned (the child array, its base pointer at 0x128 and its count word at 0x134)
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short unknown132;
    unsigned short m_usSize;
    unsigned short unknown136;
};

class BSMultiBoundNode : public NiAVObject
{
public:
    uint8_t unknown010[0x110];
    NiTArray<NiPointer<NiAVObject> > m_children;
};

// src: PDB 1.10.155 (member, Get); the member is volatile as the PDB declares it
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

// src: PDB 1.10.155 (the texture database's traits, declared only)
namespace BSTextureDB
{
struct DBTraits;
}

namespace BSResource
{
// src: PDB 1.10.155 (enumerators)
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000
};

// src: PDB 1.10.155 (the entry database and its traits' argument type, declared only)
template <class Traits>
class EntryDB;

template <class Traits, class Database>
struct EntryDBTraits
{
    struct CArgs;
};

// src: PDB 1.10.155 (members, QCtrl); a private stand-in until include/ has it
struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl.Get(); }

    uint8_t unknown000[0xC];
    BSTAtomicValue<volatile unsigned int> Ctrl;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, QData); a private stand-in until include/ has it
template <class T, class Arguments>
class Entry : public EntryBase
{
public:
    const T& QData() const { return Data; }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

// src: PDB 1.10.155 (member, GetPtr, the arrow operator); a private stand-in until include/ has it
template <class EntryType, class Database>
class RHandleType
{
public:
    EntryType* GetPtr() const { return pEntry; }
    EntryType* operator->() const { return pEntry; }

    EntryType* pEntry;
};

// src: PDB 1.10.155 (QAvailable and its parameter): whether the handle's entry is loaded (available or being released)
template <class EntryType, class Database>
bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
{
    if (!arHandle.GetPtr())
        return false;
    unsigned int state = arHandle->QCtrl() & RS_MASK;
    return state == RS_AVAILABLE || state == RS_RELEASING;
}
}

// NoiseTextureHandle (src: PDB 1.10.155), the noise texture's resource handle: a file-static global the shared map does
// not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    NoiseTextureHandle;

// DetailNormalTextureHandle (src: PDB 1.10.155), the detail normal texture's resource handle: a file-static global the
// shared map does not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    DetailNormalTextureHandle;

extern bool TESWaterSystem_bUseWaterReflections_uValue_str;
extern bool TESWaterSystem_bUseCubeMapReflections_uValue_str;


// src: PDB 1.10.155 (member layout, the private function Prepare)
class BGSTerrainChunk
{
private:
    void Prepare();

    BGSTerrainNode* pNode;
    NiPointer<BSGeometry> spLandMesh;
    NiPointer<BSMultiBoundNode> spWaterNode;
    NiPointer<BSMultiBoundNode> spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b9fb0
void BGSTerrainChunk::Prepare()
{
    AutoMemContext kMemContext(MC_LOD_LAND, false, __FILE__, __LINE__);
    if (!bPrepared && (spLandMesh || spWaterNode))
    {
        if (spLandMesh)
        {
            NiPointer<BSShaderProperty> spProperty;   // Q14: the land mesh's shader property, kept for the bytes (the PDB lists no such local); without it, going through the land mesh each time, 664 B and the copy, refresh and release sequences are lost
            spProperty = spLandMesh->spShaderProperty;
            spProperty->SetMaterial(spProperty->pMaterial, true);
            if (BSResource::QAvailable(NoiseTextureHandle))
            {
                BSLightingShaderMaterialBase* pMaterial = static_cast<BSLightingShaderMaterialBase*>(spProperty->pMaterial);   // Q14: the property's material, kept for the bytes (the PDB lists no such local); the cast written at each texture assignment gives 729 B against 728 B
                pMaterial->spNoiseTexture = NoiseTextureHandle->QData();
                if (BSResource::QAvailable(DetailNormalTextureHandle))
                    pMaterial->spDetailNormalTexture = static_cast<NiTexture*>(DetailNormalTextureHandle->QData());
            }
            spProperty = spLandMesh->spShaderProperty;
        }

        if (spWaterNode)
        {
            unsigned int uiCount = spWaterNode->m_children.m_usSize;
            for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
            {
                BSGeometry* pGeometry = spWaterNode->m_children.m_pBase[uiIndex]->IsGeometry();
                if (pGeometry)
                {
                    BSWaterShaderProperty* pWaterProperty = new BSWaterShaderProperty;
                    pWaterProperty->uiWaterFlags |= 2;
                    if (TESWaterSystem_bUseWaterReflections_uValue_str)
                        pWaterProperty->uiWaterFlags |= 0x40;
                    else
                        pWaterProperty->uiWaterFlags &= ~0x40;
                    if (TESWaterSystem_bUseCubeMapReflections_uValue_str)
                        pWaterProperty->uiWaterFlags |= 0x2000;
                    else
                        pWaterProperty->uiWaterFlags &= ~0x2000;
                    pWaterProperty->SetupGeometry(pGeometry);
                    pGeometry->spShaderProperty = pWaterProperty;
                    BSWaterShaderMaterial mat;
                    pWaterProperty->SetMaterial(&mat, false);
                }
            }
        }
        bPrepared = true;
    }
}
