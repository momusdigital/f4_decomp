// Functions of gamebryo/corelibs/nimain/NiSkinData in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <type_traits>
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include "NiMatrix3.h"
#include "types/NiRTTI.h"

// @f4 0x141bccb10  gamebryo/corelibs/nimain/NiSkinData.cpp:318
void NiObject_LinkObject();

void NiSkinData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141bccb20  gamebryo/corelibs/nimain/NiSkinData.cpp:324
unsigned char NiObject_RegisterStreamables();

bool NiSkinData_RegisterStreamables()
{
    unsigned char result = NiObject_RegisterStreamables();
    return result != 0;
}

// @f4 0x141bccb40  gamebryo/corelibs/nimain/NiSkinData.cpp:333
namespace ns_NiSkinData_SaveBinary {
// src: PC_PDB_2019 0x141bccb40

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiTransform
{
public:
    float rotation[12];
    float translation[3];
    float scale;
    void SaveBinary(NiStream&);
};
class NiBound
{
public:
    float center[3];
    float radius;
    void SaveBinary(NiStream&);
};
class NiSkinData : public NiObject
{
public:
    struct BoneVertData
    {
        unsigned short vertexIndex;
        float weight;
    };
    struct BoneData
    {
        NiTransform skinToBone;
        NiBound bound;
        BoneVertData* vertices;
        unsigned short vertexCount;
    };
    virtual void SaveBinary(NiStream& kStream);
    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};
static_assert(sizeof(NiSkinData::BoneData) == 96, "bone layout");

void NiSkinData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    m_kRootParentToSkin.SaveBinary(kStream);
    kStream.m_pkOstr->Write(m_uiBones);
    bool bBoneVertData = m_pkBoneData[0].vertices != 0;
    kStream.m_pkOstr->Write(bBoneVertData);
    for (unsigned int i = 0; i < m_uiBones; ++i)
    {
        BoneData& bone = m_pkBoneData[i];
        bone.skinToBone.SaveBinary(kStream);
        bone.bound.SaveBinary(kStream);
        kStream.m_pkOstr->Write(bone.vertexCount);
        if (bBoneVertData)
        {
            for (unsigned int j = 0; j < bone.vertexCount; ++j)
            {
                BoneVertData& vertex = bone.vertices[j];
                kStream.m_pkOstr->Write(vertex.vertexIndex);
                kStream.m_pkOstr->Write(vertex.weight);
            }
        }
    }
}
}   // namespace ns_NiSkinData_SaveBinary

// @f4 0x141bccdf0  gamebryo/corelibs/nimain/NiSkinData.cpp:252
namespace ns_NiSkinData_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kSkinData = 0x3d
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


class NiSkinData : public NiObject
{
public:
    static NiObject* CreateObject();
    __declspec(nothrow) NiSkinData();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

private:
    char skinDataState[80];
};

// src: PC_PDB_2019 0x141bccdf0
NiObject* NiSkinData::CreateObject()
{
    AutoMemContext context(kSkinData);
    return new NiSkinData;
}
}   // namespace ns_NiSkinData_CreateObject

// @f4 0x141bccea0  gamebryo/corelibs/nimain/NiSkinData.cpp:99
namespace ns_NiSkinData_BoneVertData_Compare {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned short m0; // +0x0
};


int NiSkinData_BoneVertData_Compare(Object* pv0, Object2* pv1)
{
    if (pv0->m0 < pv1->m0)
    {
        return -1;
    }
    return (pv0->m0 > pv1->m0);
}
}   // namespace ns_NiSkinData_BoneVertData_Compare

// @f4 0x141bcced0  gamebryo/corelibs/nimain/NiSkinData.cpp:30
namespace ns_NiSkinData_BoneData_ctor {

// A row of four floats, copied member by member.
struct NiPoint4
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
	float w;  // 0C

	void Set(float a_x, float a_y, float a_z, float a_w)
	{
		x = a_x;
		y = a_y;
		z = a_z;
		w = a_w;
	}

	NiPoint4& operator=(const NiPoint4& a_other)
	{
		Set(a_other.x, a_other.y, a_other.z, a_other.w);
		return *this;
	}
};

// A rotation as three rows of four floats.
struct NiMatrix3
{
	NiPoint4 m_rows[3];  // 00
};

// The global zero point and identity rotation (zero-initialised storage, set elsewhere).
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_ZERO;

// The object set up here: a transform (rotation, translation, scale), a point and three cleared values.
struct BoneData
{
	NiMatrix3 m_rotate;        // 00
	NiPoint3 m_translate;      // 30
	float m_scale;             // 3C
	NiPoint3 m_point;          // 40
	int m_value4C;             // 4C
	void* m_value50;           // 50
	unsigned short m_value58;  // 58

	BoneData* NiSkinData_BoneData_ctor();
};

// Sets the object up: the point at the origin, the values cleared, the transform reset to the identity rotation
// and the origin with a scale of 0; returns the object.
BoneData* BoneData::NiSkinData_BoneData_ctor()
{
	m_scale = 1.0f;
	m_point = NiPoint3_ZERO;
	m_value4C = 0;
	m_value50 = 0;
	m_value58 = 0;
	m_scale = 0.0f;
	m_rotate = NiMatrix3_ZERO;
	m_translate = NiPoint3_ZERO;
	return this;
}
}   // namespace ns_NiSkinData_BoneData_ctor

// @f4 0x141bccfe0  gamebryo/corelibs/nimain/NiSkinData.cpp:39
namespace ns_NiSkinData_BoneData_SortAndMerge {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        struct Access : MemoryManager {
            static void Init() { UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
        };
        Access::Init();
    }
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

extern "C" int NiSkinData_BoneVertData_Compare(const void* a, const void* b);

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

        void SortAndMerge();
    };
};

// src: PC_PDB_2019 0x141bccfe0
void NiSkinData::BoneData::SortAndMerge()
{
    qsort(m_pkBoneVertData, m_usVerts, sizeof(BoneVertData), NiSkinData_BoneVertData_Compare);

    unsigned int uiNewVerts = 1;
    for (unsigned int i = 1; i < m_usVerts; i++) {
        if (m_pkBoneVertData[i - 1].m_usVert != m_pkBoneVertData[i].m_usVert)
            uiNewVerts++;
    }

    if (uiNewVerts != m_usVerts) {
        BoneVertData* pkNew = new BoneVertData[uiNewVerts];
        unsigned int uiOld = 0;
        for (unsigned int i = 0; i < uiNewVerts; i++) {
            unsigned short usVert = m_pkBoneVertData[uiOld].m_usVert;
            float fWeight = 0.0f;
            do {
                fWeight += m_pkBoneVertData[uiOld].m_fWeight;
                uiOld++;
            } while (uiOld < m_usVerts && m_pkBoneVertData[uiOld].m_usVert == usVert);
            pkNew[i].m_usVert = usVert;
            pkNew[i].m_fWeight = fWeight;
        }
        delete[] m_pkBoneVertData;
        m_pkBoneVertData = pkNew;
        m_usVerts = (unsigned short)uiNewVerts;
    }
}
}   // namespace ns_NiSkinData_BoneData_SortAndMerge

// @f4 0x141bcd180  gamebryo/corelibs/nimain/NiSkinData.cpp:129
namespace ns_NiSkinData_dtor {
// The NiSkinData vtable and the NiRefObject base vtable.  src: RTTI (class keys)
extern "C" uint8_t NiSkinData_vftable[];
extern "C" uint8_t NiRefObject_vftable[];

// The memory-manager state word: 2 means the manager is running normally.
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The memory manager itself.  src: reasoned name (global used by the
// engine's allocation routines)
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// The engine's heap.  src: symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
typedef class
{
public:
    void Deallocate(void* block, bool flag);
} MemoryManager;

// The live reference-counted engine object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// Releases the object's per-bone data.  src: reasoned name
extern "C" void NiSkinData_FreeBoneVertData(void* self);

// Brings the memory manager back to a usable state.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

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
    self->vtable = NiSkinData_vftable;

    NiSkinData_FreeBoneVertData(self);

    void* boneData = self->boneData;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(boneData, false);

    self->vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiSkinData_dtor

// @f4 0x141bcd1f0  gamebryo/corelibs/nimain/NiSkinData.cpp:178
namespace ns_NiSkinData_RemoveUnusedVertices {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        struct Access : MemoryManager {
            static void Init() { UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
        };
        Access::Init();
    }
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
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
}   // namespace ns_NiSkinData_RemoveUnusedVertices

// @f4 0x141bcd3d0  gamebryo/corelibs/nimain/NiSkinData.cpp:241
namespace ns_NiSkinData_SortAndMergeBoneData {
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
    friend class NiSkinData;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" int NiSkinData_BoneVertData_Compare(const void* first, const void* second);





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
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
        }
        static void operator delete[](void* memory)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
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
        qsort(pkBoneData->m_pkBoneVertData, pkBoneData->m_usVerts, sizeof(BoneVertData), NiSkinData_BoneVertData_Compare);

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
}   // namespace ns_NiSkinData_SortAndMergeBoneData

// @f4 0x141bcd5b0  gamebryo/corelibs/nimain/NiSkinData.cpp:136
namespace ns_NiSkinData_FreeBoneVertData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;       // the allocator's initialization state; 2 once ready
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the allocator, initializing it on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BoneData
{
    char pad00[0x50];
    void* buffer;                   // 0x50
    char pad58[0x60 - 0x58];
};

struct NiSkinData
{
    void NiSkinData_FreeBoneVertData();

    char pad00[0x50];
    BoneData* entries;       // 0x50
    uint32_t m_uiBones;            // 0x58
};

// Frees the buffer of every entry and clears the pointers.
void NiSkinData::NiSkinData_FreeBoneVertData()
{
    if (entries)
    {
        for (uint32_t i = 0; i < m_uiBones; ++i)
        {
            void* buffer = entries[i].buffer;
            GetMemoryManager().Deallocate(buffer, false);
            entries[i].buffer = 0;
        }
    }
}
}   // namespace ns_NiSkinData_FreeBoneVertData

// @f4 0x141bcd670  gamebryo/corelibs/nimain/NiSkinData.cpp:155
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiSkinData_ComputeBoneBounds {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) throw()
    {
        InitialReserve(auiReserve);
    }
    ~BSTArray() throw()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem) throw()
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

private:
    bool InitialReserve(uint32_t auiCount) throw()
    {
        return BSTArrayBase::InitialReserve(Functor(this), auiCount, sizeof(T));
    }
    uint32_t AddUninitialized() throw()
    {
        return BSTArrayBase::AddUninitialized(Functor(this), this->capacity, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) throw() : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class NiSkinData : public NiObject {
public:
    class BoneVertData {
    public:
        uint16_t m_usVert;
        float m_fWeight;
    };

    class BoneData {
    public:
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData* m_pkBoneVertData;
        uint16_t m_usVerts;
    };

protected:
    void ComputeBoneBounds(const NiPoint3* pkVerts) throw();

    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd670
void NiSkinData::ComputeBoneBounds(const NiPoint3* pkVerts) throw()
{
    for (unsigned int i = 0; i < m_uiBones; i++) {
        unsigned int uiVerts = m_pkBoneData[i].m_usVerts;
        if (uiVerts == 0)
            continue;

        BSScrapArray<NiPoint3> verts(uiVerts);
        for (unsigned int j = 0; j < uiVerts; j++)
            verts.Add(pkVerts[m_pkBoneData[i].m_pkBoneVertData[j].m_usVert]);

        m_pkBoneData[i].m_kBound.ComputeFromData(uiVerts, static_cast<NiPoint3*>(verts.data));
        m_pkBoneData[i].m_kBound.Update(m_pkBoneData[i].m_kBound, m_pkBoneData[i].m_kSkinToBone);
    }
}
}   // namespace ns_NiSkinData_ComputeBoneBounds
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141bcd850  gamebryo/corelibs/nimain/NiSkinData.inl:19
namespace ns_NiSkinData_ctor {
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

extern NiMatrix3 NiMatrix3_IDENTITY;   // NiMatrix3::IDENTITY
extern NiPoint3 NiPoint3_ZERO;    // NiPoint3::ZERO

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
    m_kRootParentToSkin.m_Rotate = NiMatrix3_IDENTITY;
    m_kRootParentToSkin.m_Translate.x = NiPoint3_ZERO.x;
    m_kRootParentToSkin.m_Translate.y = NiPoint3_ZERO.y;
    m_kRootParentToSkin.m_Translate.z = NiPoint3_ZERO.z;
}
}   // namespace ns_NiSkinData_ctor

// @f4 0x141bcd950  gamebryo/corelibs/nimain/NiSkinData.h:39
namespace ns_NiSkinData_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiSkinData_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_NiSkinData_operator_new

// @f4 0x141bcd9a0  gamebryo/corelibs/nimain/NiSkinData.h:39
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiSkinData_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}

// @f4 0x141bcd9e0
namespace ns_NiSkinData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiSkinData_dtor(void*, int);

void* NiSkinData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiSkinData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiSkinData_scalar_deleting_dtor

// @f4 0x141bcda80  gamebryo/corelibs/nimain/NiSkinData.h:35
namespace ns_NiSkinData_GetRTTI {
extern const NiRTTI NiSkinData_ms_RTTI;

class NiSkinData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinData::GetRTTI() const
{
    return &NiSkinData_ms_RTTI;
}
}   // namespace ns_NiSkinData_GetRTTI

// @f4 0x141bcda90  gamebryo/corelibs/nisystem/NiMessageBox.inl:37
typedef uint64_t (*HelperCallback141bcda90_e)();

extern uint64_t NiMessageBox_ms_pfnMessageBox;

uint64_t NiMessageBox()
{
    const uint64_t value1 = NiMessageBox_ms_pfnMessageBox;
    if (!(value1 != 0)) {
        return value1;
    } else {
        return reinterpret_cast<HelperCallback141bcda90_e>(value1)();
    }
}

// @f4 0x142aefc40  gamebryo/corelibs/nimain/NiSkinData.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinData type by name.  src: STRING "NiSkinData"
void init_NiSkinData_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinData_ms_RTTI, "NiSkinData", &NiObject_ms_RTTI);
}
