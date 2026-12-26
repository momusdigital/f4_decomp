// src/f4staging/f4blk_141bc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141bcd180
namespace f4m_141bcd180 {
// The NiSkinData vtable and the NiRefObject base vtable.  src: RTTI (class keys)
extern "C" uint8_t DAT_142e18fa8[];
extern "C" uint8_t DAT_142c4cc38[];

// The memory-manager state word: 2 means the manager is running normally.
extern "C" uint32_t DAT_1438cce00;

// The memory manager itself.  src: reasoned name (global used by the
// engine's allocation routines)
extern "C" uint8_t DAT_1438cc980[];

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The live reference-counted engine object counter.  src: reasoned name
extern "C" volatile long DAT_145c08e70;

// Releases the object's per-bone data.  src: reasoned name
extern "C" void FUN_141bcd5b0(void* self);

// Brings the memory manager back to a usable state.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, void* state);

// A skin binding: the base vtable at 0, the bone-data block at 0x50.
// src: RTTI (??_7NiSkinData@@6B@)
struct NiSkinDataObject
{
    void* vtable;      // 0x00
    char pad08[0x48];
    void* boneData;    // 0x50
};

// Releases the skin data and its bone-data block, then returns to the
// NiRefObject base and drops the live-object count.  src: reasoned name
void NiSkinData_Destroy(NiSkinDataObject* self)
{
    self->vtable = DAT_142e18fa8;

    FUN_141bcd5b0(self);

    void* boneData = self->boneData;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    ((MemoryManager*)DAT_1438cc980)->Deallocate(boneData, false);

    self->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141bcd180

// @f4 0x141bcd1f0
namespace f4m_141bcd1f0 {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        struct Access : MemoryManager {
            static void Init() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
        };
        Access::Init();
    }
    return *(MemoryManager*)DAT_1438cc980;
}

class NiSkinData {
public:
    struct BoneVertData {
        unsigned short m_usVert;
        float m_fWeight;
        BoneVertData() : m_usVert(0), m_fWeight(0) {}
        static void* operator new[](size_t aeSize) { return GetMemoryManager().Allocate(aeSize, 0, false); }
        static void operator delete[](void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    };
    struct BoneData {
        char m_pad[0x50];
        BoneVertData* m_pkBoneVertData;
        unsigned short m_usVerts;
    };

    bool RemoveUnusedVertices(const int* piOldToNew);

    char m_pad[0x50];
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd1f0
bool NiSkinData::RemoveUnusedVertices(const int* piOldToNew)
{
    bool bAllBonesHaveVerts = true;
    for (unsigned int i = 0; i < m_uiBones; i++) {
        BoneVertData* pkOld = m_pkBoneData[i].m_pkBoneVertData;
        unsigned int uiKept = 0;
        for (unsigned int j = 0; j < m_pkBoneData[i].m_usVerts; j++) {
            if (piOldToNew[pkOld[j].m_usVert] >= 0)
                uiKept++;
        }
        if (uiKept == 0)
            bAllBonesHaveVerts = false;

        BoneVertData* pkNew = new BoneVertData[uiKept];
        unsigned int uiNext = 0;
        for (unsigned int j = 0; j < m_pkBoneData[i].m_usVerts; j++) {
            int iNew = piOldToNew[pkOld[j].m_usVert];
            if (iNew >= 0) {
                pkNew[uiNext].m_usVert = (unsigned short)iNew;
                pkNew[uiNext].m_fWeight = pkOld[j].m_fWeight;
                uiNext++;
            }
        }
        GetMemoryManager().Deallocate(pkOld, false);
        m_pkBoneData[i].m_pkBoneVertData = pkNew;
        m_pkBoneData[i].m_usVerts = (unsigned short)uiKept;
    }
    return bAllBonesHaveVerts;
}
}   // namespace f4m_141bcd1f0

// @f4 0x141bcd3d0
namespace f4m_141bcd3d0 {
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
    friend class NiSkinData;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

extern "C" int DAT_141bccea0(const void* first, const void* second);

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject
{
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

class NiSkinData : public NiObject
{
public:
    class BoneVertData;
    friend class BoneVertData;
    class BoneVertData
    {
    public:
        BoneVertData() : m_usVert(0), m_fWeight(0.0f) {}

        static void* operator new[](size_t size)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            return DAT_1438cc980.Allocate(size, 0, false);
        }
        static void operator delete[](void* memory)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }

        unsigned short m_usVert;
        float m_fWeight;
    };

    class BoneData
    {
    public:
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData* m_pkBoneVertData;
        unsigned short m_usVerts;
    };

    void SortAndMergeBoneData();

    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd3d0
void NiSkinData::SortAndMergeBoneData()
{
    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        BoneData* pkBoneData = &m_pkBoneData[i];
        qsort(pkBoneData->m_pkBoneVertData, pkBoneData->m_usVerts, sizeof(BoneVertData), DAT_141bccea0);

        unsigned int uiNewVerts = 1;
        for (unsigned int j = 1; j < pkBoneData->m_usVerts; j++)
        {
            if (pkBoneData->m_pkBoneVertData[j - 1].m_usVert != pkBoneData->m_pkBoneVertData[j].m_usVert)
                uiNewVerts++;
        }

        if (uiNewVerts == pkBoneData->m_usVerts)
            continue;

        BoneVertData* pkNewVertData = new BoneVertData[uiNewVerts];

        unsigned int uiSrc = 0;
        for (unsigned int j = 0; j < uiNewVerts; j++)
        {
            unsigned short usVert = pkBoneData->m_pkBoneVertData[uiSrc].m_usVert;
            float fWeight = 0.0f;
            do
            {
                fWeight += pkBoneData->m_pkBoneVertData[uiSrc].m_fWeight;
                uiSrc++;
            } while (uiSrc < pkBoneData->m_usVerts && pkBoneData->m_pkBoneVertData[uiSrc].m_usVert == usVert);
            pkNewVertData[j].m_fWeight = fWeight;
            pkNewVertData[j].m_usVert = usVert;
        }

        delete[] pkBoneData->m_pkBoneVertData;
        pkBoneData->m_pkBoneVertData = pkNewVertData;
        pkBoneData->m_usVerts = (unsigned short)uiNewVerts;
    }
}
}   // namespace f4m_141bcd3d0

// @f4 0x141bcd5b0
namespace f4m_141bcd5b0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;       // the allocator's initialization state; 2 once ready
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the allocator, initializing it on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Entry_141bcd5b0
{
    char pad00[0x50];
    void* buffer;                   // 0x50
    char pad58[0x60 - 0x58];
};

struct Owner_141bcd5b0
{
    void FUN_141bcd5b0();

    char pad00[0x50];
    Entry_141bcd5b0* entries;       // 0x50
    uint32_t entryCount;            // 0x58
};

// Frees the buffer of every entry and clears the pointers.
void Owner_141bcd5b0::FUN_141bcd5b0()
{
    if (entries)
    {
        for (uint32_t i = 0; i < entryCount; ++i)
        {
            void* buffer = entries[i].buffer;
            GetMemoryManager().Deallocate(buffer, false);
            entries[i].buffer = 0;
        }
    }
}
}   // namespace f4m_141bcd5b0

// @f4 0x141bcd850
namespace f4m_141bcd850 {
// src: PC_PDB_2019 (class key); only what this function needs
class NiObject : public NiRefObject {
protected:
    NiObject();                                                                           // 0x141b94ee0
};

struct NiPoint4 {
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        const float fW = arOther.w;
        const float fZ = arOther.z;
        const float fY = arOther.y;
        const float fX = arOther.x;
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
        return *this;
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (class key): three rows of four floats
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = arOther.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

extern NiMatrix3 DAT_143848810;   // NiMatrix3::IDENTITY
extern NiPoint3 DAT_145c08da0;    // NiPoint3::ZERO

// src: PC_PDB_2019 (class key; field names from the modding community)
class NiTransform {
public:
    NiTransform() { m_fScale = 1.0f; }

    NiMatrix3 m_Rotate;                   // 0x00
    NiPoint3 m_Translate;                 // 0x30
    float m_fScale;                       // 0x3c
};

// src: PC_PDB_2019 (layout)
class NiSkinData : public NiObject {
public:
    class BoneData;

    NiSkinData();
    virtual ~NiSkinData();

    NiTransform m_kRootParentToSkin;      // 0x10
    BoneData* m_pkBoneData;               // 0x50
    unsigned int m_uiBones;               // 0x58
};

// src: PC_PDB_2019 0x141bcd850
NiSkinData::NiSkinData()
    : m_pkBoneData(0)
    , m_uiBones(0)
{
    // Reset the root transform to identity.
    m_kRootParentToSkin.m_fScale = 1.0f;
    m_kRootParentToSkin.m_Rotate = DAT_143848810;
    m_kRootParentToSkin.m_Translate.x = DAT_145c08da0.x;
    m_kRootParentToSkin.m_Translate.y = DAT_145c08da0.y;
    m_kRootParentToSkin.m_Translate.z = DAT_145c08da0.z;
}
}   // namespace f4m_141bcd850

// @f4 0x141bcd950
namespace f4m_141bcd950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bcd950(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141bcd950

// @f4 0x141bcd9a0
namespace f4m_141bcd9a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bcd9a0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141bcd9a0

// @f4 0x141bcd9e0
namespace f4m_141bcd9e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bcd180(void*, int);

void* FUN_141bcd9e0(void* apArg1, int apArg2)
{
    FUN_141bcd180(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bcd9e0

// @f4 0x141bcda80
namespace f4m_141bcda80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a418;

class NiSkinData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinData::GetRTTI() const
{
    return &DAT_145c0a418;
}
}   // namespace f4m_141bcda80

// @f4 0x141bcda90
namespace f4m_141bcda90 {
typedef uint64_t (*HelperCallback141bcda90_e)();

extern uint64_t DAT_1438cc7e8;

uint64_t FUN_141bcda90()
{
    const uint64_t value1 = DAT_1438cc7e8;
    if (!(value1 != 0)) {
        return value1;
    } else {
        return reinterpret_cast<HelperCallback141bcda90_e>(value1)();
    }
}
}   // namespace f4m_141bcda90

// @f4 0x141bcdab0
namespace f4m_141bcdab0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned char FUN_141bce790();
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_141bced20(unsigned __int64);
void FUN_141bcdb60(unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_141bce8b0(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_141bcdab0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_141bce790();
	if (!(unsigned char)r0)
	{
	return auiArg0;
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x98, 0x10, true);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = FUN_141bced20(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	FUN_141bcdb60(auiArg0, v0, auiArg1);
	FUN_141bce8b0(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141bcdab0

// @f4 0x141bcdb60
namespace f4m_141bcdb60 {
class NiCloningProcess;
class NiObject;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiSkinInstance;
struct NiSkinData;
struct NiSkinPartition;

class NiObject
{
public:
    // src: PC_PDB_2019 0x141b949a0
    void CopyMembers(NiObject*, NiCloningProcess&);

    uint8_t unknown000[0x10];
};

class NiSkinInstance : public NiObject
{
public:
    void CopyMembers(NiSkinInstance*, NiCloningProcess&);

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
};

struct NiSkinData : NiRefObject
{
};

struct NiSkinPartition : NiRefObject
{
};

// src: PC_PDB_2019 0x141bcdb60 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiSkinInstance::CopyMembers(NiSkinInstance* dest, NiCloningProcess& cloning)
{
    NiObject::CopyMembers(dest, cloning);
    dest->m_spSkinData = this->m_spSkinData;
    dest->m_spSkinPartition = this->m_spSkinPartition;
}
}   // namespace f4m_141bcdb60

// @f4 0x141bcdbf0
namespace f4m_141bcdbf0 {
void FUN_141b94a40(void*, void*);
void FUN_141bb9fe0(void*);
void FUN_141bba070(void*);

void FUN_141bcdbf0(void* apArg1, void* apArg2)
{
    FUN_141b94a40(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
    FUN_141bb9fe0(apArg2);
    FUN_141bb9fe0(apArg2);
    FUN_141bba070(apArg2);
}
}   // namespace f4m_141bcdbf0

// @f4 0x141bcdc30
namespace f4m_141bcdc30 {
// src: PC_PDB_2019 0x141bcdc30 (declaration types; members are read and written at byte offsets)

uint32_t FUN_141bba200(uint8_t*);
uint8_t* FUN_141b3d6c0(uint64_t);
uint8_t* FUN_141bba1a0(uint8_t*);
void FUN_141b94a50();

void FUN_141bcdc30(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint8_t* v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint32_t r7;
    uint8_t* r8;
    uint8_t* r9;
    uint64_t t10;
    uint32_t t11;
    uint8_t* r12;
    FUN_141b94a50();
    r0 = FUN_141bba1a0(a1);
    t1 = *(uint64_t*)(self + 0x10);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = FUN_141bba1a0(a1);
    t4 = *(uint64_t*)(self + 0x18);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = FUN_141bba1a0(a1);
    *(uint64_t*)(self + 0x20) = (uint64_t)r6;
    r7 = FUN_141bba200(a1);
    r8 = FUN_141b3d6c0(((uint64_t)r7 * (uint64_t)8));
    *(uint64_t*)(self + 0x28) = (uint64_t)r8;
    if ((r7 != 0)) {
        v2 = 0;
        v3 = (uint64_t)r7;
        do {
            r9 = FUN_141bba1a0(a1);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(v2 + (uint64_t)8) + *(uint64_t*)(self + 0x28)) - 0x8) = (uint64_t)r9;
            v2 = (v2 + (uint64_t)8);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v3;
        v5 = v2;
        v6 = r9;
    } else {
        v4 = 0;
        v5 = 0;
        v6 = r8;
    }
    t10 = *(uint64_t*)(self + 0x10);
    t11 = *(uint32_t*)((uint8_t*)(uint8_t*)t10 + 0x58);
    r12 = FUN_141b3d6c0(((uint64_t)t11 * (uint64_t)8));
    *(uint64_t*)(self + 0x30) = (uint64_t)r12;
    if ((t11 != 0)) {
        v7 = 0;
        v8 = (uint64_t)t11;
        do {
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)v7 + *(uint64_t*)(self + 0x28))) != (uint64_t)0)) {
                v9 = (*(uint64_t*)(((uint8_t*)(uint8_t*)v7 + *(uint64_t*)(self + 0x28))) + (uint64_t)0x70);
            } else {
                v9 = (uint64_t)0;
            }
            *(uint64_t*)(((uint8_t*)(uint8_t*)(v7 + (uint64_t)8) + *(uint64_t*)(self + 0x30)) - 0x8) = v9;
            v7 = (v7 + (uint64_t)8);
            v8 = (v8 - (uint64_t)1);
        } while ((v8 != (uint64_t)0));
        return;
    } else {
        return;
    }
}
}   // namespace f4m_141bcdc30

// @f4 0x141bcdd60
namespace f4m_141bcdd60 {
// Registers a skin instance and then its skin data, partition, skeleton root and every bone with the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a60(NiStream& stream);   // NiObject::RegisterStreamables, the base class's own

    unsigned char unknown008[0x8];
};

class NiAVObject : public NiObject
{
};

// src: RTTI (NiSkinData); the bone count at +0x58.
class NiSkinData : public NiObject
{
public:
    unsigned char unknown010[0x48];
    uint32_t boneCount;
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    bool FUN_141bcdd60(NiStream& stream);

    NiSkinData* skinData;
    NiObject* skinPartition;
    NiAVObject* skeletonRoot;
    NiAVObject** bones;
};

bool NiSkinInstance::FUN_141bcdd60(NiStream& stream)
{
    if (!NiObject::FUN_141b94a60(stream))
        return false;
    skinData->RegisterStreamables(stream);
    if (skinPartition)
        skinPartition->RegisterStreamables(stream);
    skeletonRoot->RegisterStreamables(stream);
    const uint32_t count = skinData->boneCount;
    for (uint32_t i = 0; i < count; ++i)
        bones[i]->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141bcdd60

// @f4 0x141bcde10
namespace f4m_141bcde10 {
// Writes a skin instance: its base class's data, links to its skin data, partition and skeleton root, the bone
// count, then a link for each bone.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    void FUN_141b94a80(NiStream& stream);   // NiObject::SaveBinary, the base class's own

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class NiAVObject : public NiObject
{
};

// src: RTTI (NiSkinData); the bone count at +0x58.
class NiSkinData : public NiObject
{
public:
    unsigned char unknown010[0x48];
    uint32_t boneCount;
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    void FUN_141bcde10(NiStream& stream);

    NiSkinData* skinData;
    NiObject* skinPartition;
    NiAVObject* skeletonRoot;
    NiAVObject** bones;
};

void NiSkinInstance::FUN_141bcde10(NiStream& stream)
{
    NiObject::FUN_141b94a80(stream);
    stream.SaveLinkID(skinData);
    stream.SaveLinkID(skinPartition);
    stream.SaveLinkID(skeletonRoot);
    uint32_t count = skinData->boneCount;
    stream.ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        stream.SaveLinkID(bones[i]);
}
}   // namespace f4m_141bcde10

// @f4 0x141bcdec0
namespace f4m_141bcdec0 {
// Compares a skin instance with another: equal when their base objects, their skin data and their skin partitions
// (both absent, or equal) are equal.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool FUN_141b94a90(NiObject* object);   // NiObject::IsEqual, the base class's own

    unsigned char unknown008[0x8];
};

// src: RTTI (NiSkinInstance); a private stand-in until include/ has the type.
class NiSkinInstance : public NiObject
{
public:
    bool FUN_141bcdec0(NiObject* object);

    NiObject* skinData;
    NiObject* skinPartition;
};

bool NiSkinInstance::FUN_141bcdec0(NiObject* object)
{
    if (!NiObject::FUN_141b94a90(object))
        return false;
    NiSkinInstance* other = static_cast<NiSkinInstance*>(object);
    if (!skinData->IsEqual(other->skinData))
        return false;
    if (skinPartition && !skinPartition->IsEqual(other->skinPartition))
        return false;
    if (!skinPartition && other->skinPartition)
        return false;
    return true;
}
}   // namespace f4m_141bcdec0

// @f4 0x141bcdfd0
namespace f4m_141bcdfd0 {
class NiCloningProcess;

extern const void* DAT_1436dba00;
extern BSFixedString DAT_145c08f00;
extern const void* const DAT_142e191b8[];

void FUN_141b94ee0(void* object);
void FUN_141b41d70(BSFixedString* self, const BSFixedString& other);

class NiSkinInstance
{
public:
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint32_t unk70;
    uint32_t unk74;
    const void* unk78;
    void* unk80;
    void* unk88;
    BSFixedString name;

    NiSkinInstance* FUN_141bcdfd0(NiSkinInstance* source, NiCloningProcess& process);
    void FUN_141bcdb60(NiSkinInstance* clone, NiCloningProcess& process);
    void FUN_141bce8b0(NiSkinInstance* clone, NiCloningProcess& process);
};

// Builds a clone of source in this memory: base construction, default fields, then the clone copy steps.
NiSkinInstance* NiSkinInstance::FUN_141bcdfd0(NiSkinInstance* source, NiCloningProcess& process)
{
    FUN_141b94ee0(this);
    const void* const** vtableSlot = &vtable;
    *vtableSlot = DAT_142e191b8;
    unk10 = 0;
    unk18 = 0;
    unk20 = 0;
    unk28 = 0;
    unk30 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    uint32_t* indexSlot = &unk38;
    *indexSlot = 0xFFFFFFFF;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = &DAT_1436dba00;
    unk88 = 0;
    FUN_141b41d70(&name, DAT_145c08f00);
    source->FUN_141bcdb60(this, process);
    source->FUN_141bce8b0(this, process);
    return this;
}
}   // namespace f4m_141bcdfd0
