// Functions of Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f5b420  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.cpp:55
// Havok part of the modifier (an interface class); its out-of-line set-up builds the base object.
class __declspec(novtable) hkbAlignBoneModifier {
public:
    hkbAlignBoneModifier()
    {
        hkbNode_ctor_hkFinishLoadedObjectFlag();
    }
    void hkbNode_ctor_hkFinishLoadedObjectFlag();
    virtual void Update();

    char pad08[0x43 - 8];
    uint8_t flags;          // 43
    char pad44[0x60 - 0x44];
};

// Alignment mode, passed by value as a one-field struct.
struct AlignMode {
    int value;
};

struct AlignTarget {
    AlignTarget(AlignMode mode)
    {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(mode);
    }
    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(AlignMode mode);

    void* data;
};

// src: RTTI (BSAlignBoneModifier vtable); the Havok base hkbAlignBoneModifier is reasoned from the RTTI names
class BSAlignBoneModifier : public hkbAlignBoneModifier {
public:
    BSAlignBoneModifier(AlignMode mode);
    virtual void Update();

    AlignTarget target;    // 60
};

// Builds the modifier; a non-zero mode also sets the 0x7e flag bits.
BSAlignBoneModifier::BSAlignBoneModifier(AlignMode mode) : target(mode)
{
    if (mode.value)
        flags = 0x7e;
}

// @f4 0x141f5b470  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.cpp:89
namespace ns_BSAlignBoneModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct hkMemoryAllocator {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct LocalBSAlignBoneModifier;

void* BSAlignBoneModifier_ctor(void* memory, const LocalBSAlignBoneModifier* source);

// src: RTTI (slot 15 of BSAlignBoneModifier's vtable); the function's name is not known. Clones the modifier: a
// 0xE0-byte block from the thread's heap, copy-constructed with BSAlignBoneModifier_ctor (null when out of memory).
void* BSAlignBoneModifier_cloneNode(const LocalBSAlignBoneModifier* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<hkMemoryAllocator**>(router + 0x58))->BlockAlloc(0xE0);
    if (memory) {
        return BSAlignBoneModifier_ctor(memory, object);
    }
    return 0;
}
}   // namespace ns_BSAlignBoneModifier_cloneNode

// @f4 0x141f5baa0
namespace ns_BSAlignBoneModifier_dtor {
// BSAlignBoneModifier_dtor: runs hkStringPtr_dtor on its part at +0x60, then hkbNode_dtor on itself.
// src: reasoned (name unknown)
struct hkStringPtr {
    uint64_t m_stringAndFlag;  // 00

    void hkStringPtr_dtor();
};

struct BSAlignBoneModifier {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_variableBindingSet;  // 10
    uint64_t m_cachedBindables_m_data;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t m_userData;  // 30
    uint64_t m_name;  // 38
    uint64_t unk40;  // 40
    uint64_t m_nodeInfo;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    hkStringPtr part;  // 60

    void hkbNode_dtor();
    void BSAlignBoneModifier_dtor();
};

void BSAlignBoneModifier::BSAlignBoneModifier_dtor()
{
    part.hkStringPtr_dtor();
    hkbNode_dtor();
}
}   // namespace ns_BSAlignBoneModifier_dtor

// @f4 0x141f5bac0  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.h:29
namespace ns_BSAlignBoneModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSAlignBoneModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSAlignBoneModifier_operator_new

// @f4 0x141f5baf0  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.h:29
namespace ns_BSAlignBoneModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSAlignBoneModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSAlignBoneModifier_operator_delete

// @f4 0x141f5bb50
namespace ns_BSAlignBoneModifier_scalar_deleting_dtor {
struct BSAlignBoneModifier;
struct Result2;
class hkMemoryAllocator;

struct hkStringPtr
{
	char data[0x8];
};

struct BSAlignBoneModifier
{
	char pad00[0xa];
	unsigned short ua;
	char pad0c[0x54];
	hkStringPtr m_targetName;
};

struct Result2
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(BSAlignBoneModifier*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
void hkbNode_dtor(BSAlignBoneModifier*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

BSAlignBoneModifier* BSAlignBoneModifier_scalar_deleting_dtor(BSAlignBoneModifier* apThis, unsigned int auiArg1)
{
	hkStringPtr_dtor(&apThis->m_targetName);
	hkbNode_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0xe0;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r2->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_BSAlignBoneModifier_scalar_deleting_dtor

// @f4 0x141f5bbc0  Havok/behavior/custom/modifier/bsalignbone/BSIAlignBoneModifierSingleton.h:44
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64, unsigned int, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

extern Type* BSIAlignBoneModifierSingleton_pInstanceS;

void BSIAlignBoneModifierSingleton_GetTargetInfo(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned __int64 auiArg8)
{
	Type* v0 = BSIAlignBoneModifierSingleton_pInstanceS;
	if (v0)
	{
	v0->V1(auiArg0, (unsigned int)auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4, auiArg5, auiArg6, auiArg7, auiArg8);
	}
}
