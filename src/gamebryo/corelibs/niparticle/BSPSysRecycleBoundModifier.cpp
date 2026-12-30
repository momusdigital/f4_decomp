// Functions of gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/NiColorA.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/NiParticleSystem.h"
#include "types/NiRTTI.h"
#include "types/BSPSysRecycleBoundModifier.h"

// @f4 0x141c7eba0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:92
extern "C" void NiPSysModifier_CopyMembers(void* self, void* other);

struct Obj_141c7eba0 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

extern "C" void BSPSysRecycleBoundModifier_CopyMembers(Obj_141c7eba0* self, Obj_141c7eba0* other)
{
    NiPSysModifier_CopyMembers(self, other);
    other->unk30 = self->unk30;
    other->unk34 = self->unk34;
    other->unk38 = self->unk38;
    other->unk3c = self->unk3c;
    other->unk40 = self->unk40;
    other->unk44 = self->unk44;
}

// @f4 0x141c7ebf0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:132
namespace ns_BSPSysRecycleBoundModifier_LoadBinary {
struct BSPSysRecycleBoundModifier;


struct Member3c_Object
{
	char data[0x8];
};

struct BSPSysRecycleBoundModifier
{
	char pad00[0x30];
	NiPoint3 BoundOffset;
	Member3c_Object BoundExtents;
};

void NiPSysModifier_LoadBinary();
void NiPoint3_LoadBinary(void*, unsigned __int64);
void NiStream_ReadLinkID(unsigned __int64);

void BSPSysRecycleBoundModifier_LoadBinary(BSPSysRecycleBoundModifier* apThis, unsigned __int64 arStream)
{
	NiPSysModifier_LoadBinary();
	NiPoint3_LoadBinary(&apThis->BoundOffset, arStream);
	NiPoint3_LoadBinary(&apThis->BoundExtents, arStream);
	NiStream_ReadLinkID(arStream);
}
}   // namespace ns_BSPSysRecycleBoundModifier_LoadBinary

// @f4 0x141c7ec40  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:143
namespace ns_BSPSysRecycleBoundModifier_LinkObject {


// The stream objects are loaded from.
class NiStream {
public:
    NiRefObject* NiStream_GetObjectFromLinkID();
};

// The modifier base.  src: Gamebryo naming
class NiPSysModifier {
public:
    void NiPSysModifier_LinkObject(NiStream& stream);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkTarget;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// A particle modifier that recycles particles leaving a bound around a target object.  src: RTTI
class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    void BSPSysRecycleBoundModifier_LinkObject(NiStream& stream);

    NiPointer<NiRefObject> target;
};

// Links the modifier after loading: the base's links, then the target object from the stream.
void BSPSysRecycleBoundModifier::BSPSysRecycleBoundModifier_LinkObject(NiStream& arStream)
{
    NiPSysModifier_LinkObject(arStream);
    target = arStream.NiStream_GetObjectFromLinkID();
}
}   // namespace ns_BSPSysRecycleBoundModifier_LinkObject

// @f4 0x141c7eca0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:153
extern "C" bool NiPSysModifier_RegisterStreamables(void* self, void* arg);

struct Cls_141c7eca0 {
    uint8_t unk00[0x48];
    void* ptr48;
};

extern "C" bool BSPSysRecycleBoundModifier_RegisterStreamables(Cls_141c7eca0* self, void* arg)
{
    bool result = NiPSysModifier_RegisterStreamables(self, arg);
    if (result) {
        void* obj = self->ptr48;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtbl[0x1d]);
            fn(obj, arg);
        }
    }
    return result;
}

// @f4 0x141c7ecf0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:121
namespace ns_BSPSysRecycleBoundModifier_SaveBinary {
struct BSPSysRecycleBoundModifier;
class NiStream;


struct NiPoint3
{
	char data[0xc];
};

struct BSPSysRecycleBoundModifier
{
	char pad00[0x30];
	NiPoint3 BoundOffset;
	NiPoint3 BoundExtents;
	unsigned __int64 spBound;
};

class NiStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void RegisterFixedString();
	virtual void RegisterSaveObject();
	virtual void ChangeObject();
	virtual void GetLinkIDFromObject();
	virtual void SaveLinkID(unsigned __int64);
};

void NiPSysModifier_SaveBinary();
void NiPoint3_SaveBinary(void*, NiStream*);

void BSPSysRecycleBoundModifier_SaveBinary(BSPSysRecycleBoundModifier* apThis, NiStream& arStream)
{
	NiPSysModifier_SaveBinary();
	NiPoint3_SaveBinary(&apThis->BoundOffset, &arStream);
	NiPoint3_SaveBinary(&apThis->BoundExtents, &arStream);
	arStream.SaveLinkID(apThis->spBound);
}
}   // namespace ns_BSPSysRecycleBoundModifier_SaveBinary

// @f4 0x141c7edc0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:116
namespace ns_BSPSysRecycleBoundModifier_CreateObject {
// Allocates and constructs a 0x50-byte object with the TLS allocation context set to 62 for the duration
// (restored by an RAII guard).

extern __declspec(thread) int32_t etMemContextS;

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct NiObject
{
	NiObject* BSPSysRecycleBoundModifier_ctor() throw();

};

struct AllocContextGuard
{
	AllocContextGuard(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	~AllocContextGuard() { etMemContextS = saved; }

	int32_t saved;
};

NiObject* BSPSysRecycleBoundModifier_CreateObject()
{
	AllocContextGuard guard(62);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	void* mem = MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x50, 0, false);
	return mem ? static_cast<NiObject*>(mem)->BSPSysRecycleBoundModifier_ctor() : 0;
}
}   // namespace ns_BSPSysRecycleBoundModifier_CreateObject

// @f4 0x141c7ee50  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:24
namespace ns_BSPSysRecycleBoundModifier_ctor {
// The particle-system modifier constructor this type chains to.  src: reasoned name
extern "C" void NiPSysModifier_ctor_BSFixedString(void* self, const void* pName, uint32_t uiSize);

// The vtable of BSPSysRecycleBoundModifier.  src: RTTI
extern "C" char BSPSysRecycleBoundModifier_vftable[];

// The bounds of the two radius triples.  src: reasoned name
extern "C" const float NiPoint3_ZERO;
extern "C" const float NiPoint3_ZERO_y;
extern "C" const float NiPoint3_ZERO_z;

// The parameter block passed to the base constructor.  src: reasoned name
extern "C" char BSPSysRecycleBoundModifier_ModifierTagS[];

// A recycle-bound modifier: two radius triples and a trailing pointer.
// src: RTTI (BSPSysRecycleBoundModifier)
struct BSPSysRecycleBoundModifier
{
    void*  m_pVtable;      // +0x00
    char   m_auGap08[0x28];
    float  m_fBound0;      // +0x30
    float  m_fBound1;      // +0x34
    float  m_fBound2;      // +0x38
    float  m_fBound3;      // +0x3c
    float  m_fBound4;      // +0x40
    float  m_fBound5;      // +0x44
    NiAVObject*  m_pOwner;       // +0x48
};

// Builds a recycle-bound modifier with both radius triples at their defaults.
// src: reasoned name
BSPSysRecycleBoundModifier* BSPSysRecycleBoundModifier_ctor(BSPSysRecycleBoundModifier* self)
{
    NiPSysModifier_ctor_BSFixedString(self, BSPSysRecycleBoundModifier_ModifierTagS, 0x1964);
    self->m_pVtable = BSPSysRecycleBoundModifier_vftable;

    self->m_fBound0 = NiPoint3_ZERO;
    self->m_fBound1 = NiPoint3_ZERO_y;
    self->m_fBound2 = NiPoint3_ZERO_z;
    self->m_fBound3 = NiPoint3_ZERO;
    self->m_fBound4 = NiPoint3_ZERO_y;
    self->m_fBound5 = NiPoint3_ZERO_z;

    self->m_pOwner = NULL;
    return self;
}
}   // namespace ns_BSPSysRecycleBoundModifier_ctor

// @f4 0x141c7eee0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:29
namespace ns_BSPSysRecycleBoundModifier_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BSPSysRecycleBoundModifier
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* spBound;
};
extern void* BSPSysRecycleBoundModifier_vftable[];
void NiPSysModifier_dtor(BSPSysRecycleBoundModifier* apThis);

void BSPSysRecycleBoundModifier_dtor(BSPSysRecycleBoundModifier* apThis)
{
	apThis->pVtable = BSPSysRecycleBoundModifier_vftable;
	if (NiRefObject* p48 = apThis->spBound)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
}
}   // namespace ns_BSPSysRecycleBoundModifier_dtor

// @f4 0x141c7ef20  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:39
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPSysRecycleBoundModifier_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern "C" float fmodf(float, float);

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
  NiMatrix3 &rotation = dest.m_Rotate;
  const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
  __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  __m128 translation = _mm_load_ps(&world.m_Translate.x);
  __m128 abLow = _mm_shuffle_ps(a, b, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee);
  __m128 cdLow = _mm_shuffle_ps(c, fourth, 0x44);
  __m128 x = _mm_shuffle_ps(abLow, cdLow, 0x88);
  __m128 y = _mm_shuffle_ps(abLow, cdLow, 0xdd);
  __m128 cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  __m128 z = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
  // Q14: Broadcast the scale before storing the transposed rows.
  const __m128& scale = _mm_shuffle_ps(translation, translation, 0xff);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, x);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, y);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, z);
  __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, scale);
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
  __m128 xPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0x00), x);
  __m128 yPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0x55), y);
  __m128 zPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0xaa), z);
  __m128 offset = _mm_add_ps(_mm_add_ps(xPart, yPart), zPart);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline NiPoint3A operator*(const NiPoint3A& v, float scalar) {
    __declspec(align(16)) NiPoint3A result;
    _mm_store_ps(&result.x, _mm_mul_ps(_mm_load_ps(&v.x), _mm_set1_ps(scalar)));
    return result;
}
static inline NiPoint3A operator+(const NiPoint3A& a, const NiPoint3A& b) {
    __declspec(align(16)) NiPoint3A result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
    return result;
}

struct SceneTransform {
  NiTransform value;
  SceneTransform() { value.m_fScale = 1.0f; }
  SceneTransform& operator=(const SceneTransform& src) {
    _mm_store_ps(value.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(value.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(value.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&value.m_Translate.x, _mm_load_ps(&src.value.m_Translate.x));
    return *this;
  }
  NiPoint3A Rotate(const NiPoint3& point) const {
    NiPoint3A rotated;
    const NiMatrix3& rot = value.m_Rotate;
    rotated.x = point.x * rot.m_pEntry[0].v.x + point.y * rot.m_pEntry[1].v.x + point.z * rot.m_pEntry[2].v.x;
    rotated.y = point.x * rot.m_pEntry[0].v.y + point.y * rot.m_pEntry[1].v.y + point.z * rot.m_pEntry[2].v.y;
    rotated.z = point.x * rot.m_pEntry[0].v.z + point.y * rot.m_pEntry[1].v.z + point.z * rot.m_pEntry[2].v.z;
    return rotated;
  }
  NiPoint3A operator*(const NiPoint3 &point) const {
    __declspec(align(16)) NiPoint3A origin(value.m_Translate);
    __declspec(align(16)) NiPoint3A rotated = Rotate(point);
    return rotated * value.m_fScale + origin;
  }
  // The aligned product adds the translation in a separate register.
  NiPoint3A operator*(const NiPoint3A &point) const {
    __declspec(align(16)) NiPoint3A origin(value.m_Translate);
    __declspec(align(16)) NiPoint3A rotated = Rotate(point);
    const NiPoint3A scaled = rotated * value.m_fScale;
    return NiPoint3A(_mm_add_ps(origin, scaled));
  }
};

class NiAVObject : public NiRefObject {
public:
  unsigned char objectState[0x20];
  SceneTransform m_kLocal;
  SceneTransform m_kWorld;
};

class NiPSysData {
public:
  unsigned char geometryState[0x14];
  unsigned short m_usActiveCount;
  unsigned short GetActiveVertexCount() const { return m_usActiveCount; }
};

struct BSPSysRecycleBoundModifier {
  unsigned char modifierState[0x28];
  NiPoint3 BoundOffset, BoundExtents;
  NiPointer<NiAVObject> spBound;
  virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
};

static inline float wrapCoordinate(float coordinate, float extent) {
  return fmodf(fmodf(coordinate, extent) + extent, extent);
}

// src: PC_PDB_2019 0x141c7ef20
bool BSPSysRecycleBoundModifier::Update(float, NiPSysData *apData,
                                        NiPoint3 *apVerts, NiPoint3 *,
                                        NiColorA *) {
  if (spBound) {
    SceneTransform boundWorld;
    boundWorld = spBound->m_kWorld;
    NiPoint3 offset = boundWorld.value.m_Rotate * BoundOffset;
    boundWorld.value.m_Translate.x += offset.x;
    boundWorld.value.m_Translate.y += offset.y;
    boundWorld.value.m_Translate.z += offset.z;
    SceneTransform boundInvWorld;
    InvertTransform(boundInvWorld.value, boundWorld.value);
    for (unsigned short i = 0; i < apData->GetActiveVertexCount(); ++i) {
      NiPoint3 local = boundInvWorld * apVerts[i];
      NiPoint3A wrapped;
      wrapped.x = wrapCoordinate(local.x, BoundExtents.x);
      wrapped.y = wrapCoordinate(local.y, BoundExtents.y);
      wrapped.z = wrapCoordinate(local.z, BoundExtents.z);
      apVerts[i] = boundWorld * wrapped;
    }
  }
  return true;
}
}   // namespace ns_BSPSysRecycleBoundModifier_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7f450  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:102
namespace ns_BSPSysRecycleBoundModifier_ProcessClone {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}




template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* FindEntry(Entry* entries, unsigned int hash, const Key& key) const {
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = &entries[(size - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;

protected:
    bool GetAt(const Key& key, Value& value) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : BSTHashMapTraits<Key, Value>, private Table<Key, Value> {
public:
    using Table<Key, Value>::GetAt;
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    BSTHashMap<NiObject*, bool> m_kProcessMap;
};

class NiPSysModifier : public NiObject {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    virtual void ProcessClone(NiCloningProcess& process);

private:
    NiPoint3 m_kBoundMin;
    NiPoint3 m_kBoundMax;
    NiPointer<NiAVObject> m_spBoundObject;
};

// src: PC_PDB_2019 0x141c7f450
void BSPSysRecycleBoundModifier::ProcessClone(NiCloningProcess& arCloning) {
    static_assert(sizeof(NiPSysModifier) == 0x30, "NiPSysModifier layout");
    static_assert(sizeof(BSTHashMap<NiObject*, NiObject*>) == 0x30, "clone map layout");
    NiPSysModifier::ProcessClone(arCloning);

    NiObject* clone = nullptr;
    arCloning.m_kCloneMap.GetAt(this, clone);
    NiObject* boundClone = nullptr;
    arCloning.m_kCloneMap.GetAt(m_spBoundObject, boundClone);
    static_cast<BSPSysRecycleBoundModifier*>(clone)->m_spBoundObject = static_cast<NiAVObject*>(boundClone);
}
}   // namespace ns_BSPSysRecycleBoundModifier_ProcessClone

// @f4 0x141c7f560  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:116
namespace ns_CreateNS_BSPSysRecycleBoundModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysRecycleBoundModifier_CreateObject();

void CreateNS_BSPSysRecycleBoundModifier_Create(void)
{
    BSPSysRecycleBoundModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPSysRecycleBoundModifier_Create

// @f4 0x141c7f570
namespace ns_BSPSysRecycleBoundModifier_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSPSysRecycleBoundModifier
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* spBound;
};
extern void* BSPSysRecycleBoundModifier_vftable[];
void NiPSysModifier_dtor(BSPSysRecycleBoundModifier* apThis);

BSPSysRecycleBoundModifier* BSPSysRecycleBoundModifier_scalar_deleting_dtor(BSPSysRecycleBoundModifier* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BSPSysRecycleBoundModifier_vftable;
	if (NiRefObject* p48 = apThis->spBound)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSPSysRecycleBoundModifier_scalar_deleting_dtor

// @f4 0x141c7f5f0  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.h:28
extern const NiRTTI BSPSysRecycleBoundModifier_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysRecycleBoundModifier::GetRTTI() const
{
    return &BSPSysRecycleBoundModifier_ms_RTTI;
}

// @f4 0x142af3f60  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:16
namespace ns_init_BSPSysRecycleBoundModifier_ModifierTagS {
class BSFixedString;

extern BSFixedString BSPSysRecycleBoundModifier_ModifierTagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPSysRecycleBoundModifier_ModifierTagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPSysRecycleBoundModifierFixedString()
{
    BSFixedString_ctor_char(&BSPSysRecycleBoundModifier_ModifierTagS, "BSPSysRecycleBoundModifier");
    atexit_atonexit(atexit_BSPSysRecycleBoundModifier_ModifierTagS);
}
}   // namespace ns_init_BSPSysRecycleBoundModifier_ModifierTagS

// @f4 0x142af3f90  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:18
namespace ns_init_BSPSysRecycleBoundModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysRecycleBoundModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysRecycleBoundModifier type by name.  src: STRING "BSPSysRecycleBoundModifier"
void init_BSPSysRecycleBoundModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysRecycleBoundModifier_ms_RTTI, "BSPSysRecycleBoundModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSPSysRecycleBoundModifier_ms_RTTI

// @f4 0x142bfe2c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPSysRecycleBoundModifier_ModifierTagS;
void BSFixedString_dtor(void *object);

void atexit_BSPSysRecycleBoundModifier_ModifierTagS() { BSFixedString_dtor(&BSPSysRecycleBoundModifier_ModifierTagS); }
