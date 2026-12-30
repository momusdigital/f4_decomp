// Functions of shared/regions/TESRegionDataLandscape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "fields/TESRegionDataLandscape.h"

// @f4 0x14028cd30  shared/regions/TESRegionDataLandscape.cpp:36
namespace ns_TESRegionDataLandscape_ctor_2 {
class MemoryManager;
uint8_t * TESRegionDataLandscape_ctor_2(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend uint8_t * TESRegionDataLandscape_ctor_2(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t TESRegionDataLandscape_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t TESTexture_ctor(uint8_t *);
uint8_t TESRegionData_ctor_2(uint8_t *, uint8_t *);

uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * TESRegionDataLandscape_ctor_2(uint8_t *self,uint8_t *aData)
{
    int64_t pCanopyShadowTexture2;
    uint8_t *this_00;
    uint64_t v3;
    char *v4;

    TESRegionData_ctor_2(self,aData);
    *(uint8_t ***)self = (uint8_t **)(&TESRegionDataLandscape_vftable);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x10, 0, false)));
    v3 = 0;
    *(uint64_t *)&((fields::TESRegionDataLandscape *)self)->pCanopyShadowTexture = (this_00 != (uint8_t *)0x0 ? TESTexture_ctor(this_00) : v3);
    v4 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(aData + 0x10) + 8)))->QString()));
    pCanopyShadowTexture2 = *(int64_t *)&((fields::TESRegionDataLandscape *)self)->pCanopyShadowTexture;
    MemoryContextScope ctx0(0x62);
    BSFixedString_operator_shl((uint8_t *)(pCanopyShadowTexture2 + 8),v4);
    return self;
}
}   // namespace ns_TESRegionDataLandscape_ctor_2

// @f4 0x14028ce00  shared/regions/TESRegionDataLandscape.cpp:44
namespace ns_TESRegionDataLandscape_ctor_TESRegionData {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const char* apString);
    void* pData;
};
// A texture file name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    BSFixedString textureName;
};

// One kind of data a region has (objects, weather, map, landscape, grass, sound).  src: PC_PDB_2019 (class name,
// field names); virtual function names src: reasoned
class TESRegionData {
public:
    // src: PC_PDB_2019 (bound name)
    TESRegionData(const TESRegionData& arData);
    virtual ~TESRegionData();
    virtual void Init();
    virtual void Clear();
    virtual unsigned int GetType() const = 0;
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

// A region's landscape texture.  src: PC_PDB_2019 (class name, field name)
class TESRegionDataLandscape : public TESRegionData {
public:
    // src: PC_PDB_2019 (bound name)
    TESRegionDataLandscape(const TESRegionData& aData);
    TESTexture* pCanopyShadowTexture;
};

TESRegionDataLandscape::TESRegionDataLandscape(const TESRegionData& aData) : TESRegionData(aData)
{
    pCanopyShadowTexture = new TESTexture();
    if (aData.GetType() == 5) {
        const char* pName = static_cast<const TESRegionDataLandscape&>(aData).pCanopyShadowTexture->textureName.QString();
        TESTexture* pNew = pCanopyShadowTexture;
        MemoryContextScope context(0x62);
        pNew->textureName = pName;
    }
}
}   // namespace ns_TESRegionDataLandscape_ctor_TESRegionData
