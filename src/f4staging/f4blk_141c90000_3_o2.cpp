// src/f4staging/f4blk_141c90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x141c93010
namespace f4m_141c93010 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141c92d00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141c93010(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141c92d00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141c93010

// @f4 0x141c93160
namespace f4m_141c93160 {
struct HashMap_141c93160
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141c92660(HashMap_141c93160* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141c92e30(HashMap_141c93160* map);

void FUN_141c93160(HashMap_141c93160* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141c92660(map, map->entries, keyHash, key, value, &result))
        FUN_141c92e30(map);
}
}   // namespace f4m_141c93160

// @f4 0x141c937e0
namespace f4m_141c937e0 {
struct SelfLinkedObject
{
    uint8_t objectState[0x110];
    SelfLinkedObject* activeLink;

    bool FUN_141c937e0();
};

bool SelfLinkedObject::FUN_141c937e0()
{
    activeLink = this;
    return true;
}
}   // namespace f4m_141c937e0

// @f4 0x141c937f0
namespace f4m_141c937f0 {
// Stand-in for INISettingCollection.
struct SettingCollection141c937f0 {
    char pad000[0x110];
    void* handle;  // 110

    bool FUN_141c937f0();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection141c937f0::FUN_141c937f0()
{
    handle = NULL;
    return true;
}
}   // namespace f4m_141c937f0

// @f4 0x141c93870
namespace f4m_141c93870 {
struct NamedEntry {
    void FUN_141c93870(char* prefix);

    uint8_t unk00[0x10];
    const char* name;
};

// Copies the part of the name before the first ':' (or all of it).
void NamedEntry::FUN_141c93870(char* prefix) {
    if (!prefix) {
        return;
    }
    *prefix = 0;
    const char* text = name;
    if (text) {
        const char* colon = strchr(text, ':');
        size_t span = colon ? static_cast<size_t>(colon - text) : strlen(text);
        uint32_t length = static_cast<uint32_t>(span);
        strncpy_s(prefix, length + static_cast<size_t>(1), text, length);
        prefix[length] = 0;
    }
}
}   // namespace f4m_141c93870

// @f4 0x141c938f0
namespace f4m_141c938f0 {
struct NiAVObject
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual NiAVObject* GetChildren() = 0;

    char pad8[0xb4];
    float fltBC;
    char padC0[0x48];
    volatile unsigned __int64 flags;
    char pad110[0x18];
    void** children;
    char pad130[2];
    unsigned short count;
};

// src: PC_PDB_2019 0x141c938f0
extern "C" void FUN_141c938f0(NiAVObject* obj)
{
    if (!obj)
        return;
    obj->flags |= 0x800;
    obj->fltBC = 1.0f;
    obj->flags |= 0x2000;
    NiAVObject* owner = obj->GetChildren();
    if (!owner)
        return;
    for (unsigned int i = 0; i < owner->count; ++i)
        FUN_141c938f0((NiAVObject*)owner->children[i]);
}
}   // namespace f4m_141c938f0

// @f4 0x141c93980
namespace f4m_141c93980 {
// src: PC_PDB_2019 0x141c93980

extern "C" const BSFixedString DAT_14609a098;
extern "C" const void* DAT_145c08f18;

class NiAVObject;

class BSBoneMap : public NiExtraData {
public:
    bool GetBone(const BSFixedString& name, NiAVObject*& out) const;
};

class NiRTTI;
class NiNode;
class BSFlattenedBoneTree;

class NiAVObject {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual NiNode* IsNode();
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void v158() {}
    virtual void v160() {}
    virtual void v168() {}
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class NiObjectNET : public NiAVObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiNode : public NiAVObject {
public:
    char f08[0x120];
    NiAVObject** m_pChildren; // 0x128
    unsigned short m_usSize;  // 0x130
    unsigned short m_usCount; // 0x132
};

class BSFlattenedBoneTree : public NiNode {
public:
    NiNode* GetOrCreateBoneNode(const BSFixedString& name, bool& created);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool b1, bool b2);
};

NiAVObject* BSUtilities::GetObjectByName(NiAVObject* root, const BSFixedString& name, bool b1, bool b2) {
    NiAVObject* out = 0;
    if (root) {
        if (name.QLength() != 0) {
            BSBoneMap* bm = (BSBoneMap*)((NiObjectNET*)root)->GetExtraData(DAT_14609a098);
            if (!bm || !bm->GetBone(name, out)) {
                if (root->GetRTTI() == (const NiRTTI*)&DAT_145c08f18) {
                    bool created = b2;
                    out = (NiAVObject*)((BSFlattenedBoneTree*)root)->GetOrCreateBoneNode(name, created);
                } else if (!b2 && root->IsNode() && ((NiNode*)root)->m_usCount > 0) {
                    NiAVObject* c0 = ((NiNode*)root)->m_pChildren[0];
                    if (c0 && c0->GetRTTI() == (const NiRTTI*)&DAT_145c08f18) {
                        bool created = false;
                        out = (NiAVObject*)((BSFlattenedBoneTree*)c0)->GetOrCreateBoneNode(name, created);
                    }
                }
                if (!out && b1) {
                    return root->GetObjectByName(name);
                }
            }
        }
        return out;
    }
    return 0;
}
}   // namespace f4m_141c93980

// @f4 0x141c93ad0
namespace f4m_141c93ad0 {
struct NiAVObject;
struct NiNode;

// Gamebryo scene-graph object pointer. // src: PDB 1.10.155
struct NiPointerAVObject
{
	NiAVObject* m_pObject;
};

// NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >. // src: PDB 1.10.155
struct NiTArrayNiAVObject
{
	void* __vftable;
	NiPointerAVObject* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};

// unsigned __int64 flag word of a scene-graph object. // src: PDB 1.10.155
struct NiTFlags_u64
{
	volatile unsigned __int64 Flags;
};

// Scene-graph object with world transform and flags. // src: PDB 1.10.155
struct NiAVObject
{
	virtual ~NiAVObject() = 0;
	virtual void Unk_01() = 0;
	virtual void Unk_02() = 0;
	virtual void Unk_03() = 0;
	virtual NiNode* GetAsNode() = 0; // src: CommonLibF4

	char pad08[0x100];
	NiTFlags_u64 m_uFlags;  // 0x108
	char pad110[0x10];
};

// Interior node holding a child list. // src: PDB 1.10.155
struct NiNode : NiAVObject
{
	NiTArrayNiAVObject m_kChildren;  // 0x120
	unsigned int DirtyState;
	float fMeshLODFadeAmount;
};

// Recurses the selective-update flags over an object and its descendants. // src: PDB 1.10.155
struct BSUtilities
{
	static void ProcessSelectiveUpdate(NiAVObject* apObject);
};

void BSUtilities::ProcessSelectiveUpdate(NiAVObject* apObject)
{
	if ( apObject != nullptr ) {
		apObject->m_uFlags.Flags = (apObject->m_uFlags.Flags & ~0x10ui64) | 6;

		NiNode* pkNode = apObject->GetAsNode();
		if ( pkNode != nullptr ) {
			for ( unsigned int uiChild = 0; uiChild < pkNode->m_kChildren.m_usSize; ++uiChild ) {
				ProcessSelectiveUpdate(pkNode->m_kChildren.m_pBase[uiChild].m_pObject);
			}
		}
	}
}
}   // namespace f4m_141c93ad0

// @f4 0x141c93da0
namespace f4m_141c93da0 {
extern __m128 DAT_142c4a520;
extern __m128 DAT_142c49380;

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

struct BasisDirection {
    union {
        __m128 v;
        float xyz[4];
    };

    __m128 get() const { return _mm_load_ps(xyz); }
    void put(__m128 value) { v = value; }
    BasisDirection &normalize() {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
        unit = _mm_and_ps(unit, nonzero);
        v = _mm_and_ps(unit, finite);
        return *this;
    }
    BasisDirection crossFrom(const BasisDirection &other) const {
        __m128 byzx = permute<0xc9>(other.v);
        __m128 azxy = permute<0xd2>(v);
        __m128 ayzx = permute<0xd2>(azxy);
        __m128 bzxy = permute<0xc9>(byzx);
        __m128 positive = _mm_mul_ps(azxy, byzx);
        __m128 negative = _mm_mul_ps(ayzx, bzxy);
        BasisDirection result;
        result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DAT_142c49380);
        return result;
    }
};

void FUN_141c93da0(const BasisDirection &input, BasisDirection *axes) {
    BasisDirection seed[2];
    BasisDirection &normal = seed[0];
    BasisDirection &tangent = seed[1];
    BasisDirection unit = input;
    unit.normalize();
    __m128 reversed = _mm_sub_ps(_mm_setzero_ps(), unit.get());
    _mm_store_ps(normal.xyz, unit.v);
    tangent.put(_mm_max_ps(_mm_move_ss(reversed, reversed), unit.get()));
    if (!(tangent.xyz[0] > tangent.xyz[1]) && !(tangent.xyz[0] > tangent.xyz[2])) {
        tangent.xyz[0] = 0.0f;
        tangent.xyz[1] = -normal.xyz[2];
        tangent.xyz[2] = normal.xyz[1];
    } else if (!(tangent.xyz[1] > tangent.xyz[0]) && !(tangent.xyz[1] > tangent.xyz[2])) {
        tangent.xyz[0] = -normal.xyz[2];
        tangent.xyz[1] = 0.0f;
        tangent.xyz[2] = normal.xyz[0];
    } else {
        tangent.xyz[0] = -normal.xyz[1];
        tangent.xyz[1] = normal.xyz[0];
        tangent.xyz[2] = 0.0f;
    }
    // Complete the orthonormal frame from the least-aligned coordinate axis.
    tangent.normalize();
    BasisDirection side = unit.crossFrom(tangent);
    side.normalize();
    BasisDirection up = unit.crossFrom(side);
    up.normalize();
    axes[0].v = _mm_and_ps(up.get(), DAT_142c49380);
    axes[1].v = _mm_and_ps(side.get(), DAT_142c49380);
    axes[2].v = _mm_and_ps(unit.get(), DAT_142c49380);
}
}   // namespace f4m_141c93da0

// @f4 0x141c93fd0
namespace f4m_141c93fd0 {
// Runtime type description of a NetImmerse object.  // src: CommonLibF4
struct NiRTTI
{
	const char* name;   // 00
	NiRTTI*     baseRTTI; // 08
};

class NiTexture : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const;  // 02

	BSFixedString name;          // 10
};

extern "C" unsigned char DAT_145c08f78[];     // NiTexture::ms_RTTI
extern "C" void* FUN_141b41fe0(const BSFixedString* apName);

// Returns the name of a texture object, or null when it is not one.
void* FUN_141c93fd0(NiTexture* apTexture)
{
	NiTexture* texture = nullptr;
	if (apTexture != nullptr) {
		const NiRTTI* rtti = apTexture->GetRTTI();
		char isTexture;
		if (rtti != nullptr) {
			do {
				if (rtti == reinterpret_cast<const NiRTTI*>(DAT_145c08f78)) {
					isTexture = 1;
					goto haveResult;
				}
				rtti = rtti->baseRTTI;
			} while (rtti != nullptr);
		}
		isTexture = 0;
	haveResult:
		texture = isTexture ? apTexture : nullptr;
	}

	if (texture == nullptr)
		return nullptr;
	return FUN_141b41fe0(&texture->name);
}
}   // namespace f4m_141c93fd0
