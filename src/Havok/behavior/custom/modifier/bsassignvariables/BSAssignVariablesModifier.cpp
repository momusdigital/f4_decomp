// Functions of Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/BSAssignVariablesModifier.h"

// @f4 0x141f5ce30  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.cpp:70
namespace ns_BSAssignVariablesModifier_ctor {
struct BSAssignVariablesModifier;

struct BSAssignVariablesModifier
{
	void** pVtable;
	char pad08[0x48];
	unsigned char m_enable;
	char pad51[0x7];
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
	unsigned __int64 u108;
	unsigned __int64 u110;
};

extern void* BSAssignVariablesModifier_vftable[];
void hkbNode_ctor_hkbNodeType(BSAssignVariablesModifier*, unsigned int);

BSAssignVariablesModifier* BSAssignVariablesModifier_ctor(BSAssignVariablesModifier* apThis)
{
	hkbNode_ctor_hkbNodeType(apThis, 0x7d);
	apThis->m_enable = 1;
	apThis->pVtable = BSAssignVariablesModifier_vftable;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
	apThis->u108 = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace ns_BSAssignVariablesModifier_ctor

// @f4 0x141f5cf00  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.cpp:77
namespace ns_BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f5cf00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);
    virtual ~hkbNode();
    uint8_t pad08[0x50];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag c0) : hkbNode(c0) {}


};

class BSAssignVariablesModifier : public hkbModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag);

    float m_floatVariable1;   // 58
    float m_floatValue1;   // 5C
    float m_floatVariable2;   // 60
    float m_floatValue2;   // 64
    float m_floatVariable3;   // 68
    float m_floatValue3;   // 6C
    float m_floatVariable4;   // 70
    float m_floatValue4;   // 74
    float m_floatVariable5;   // 78
    float m_floatValue5;   // 7C
    float m_floatVariable6;   // 80
    float m_floatValue6;   // 84
    float m_floatVariable7;   // 88
    float m_floatValue7;   // 8C
    float m_floatVariable8;   // 90
    float m_floatValue8;   // 94
    float m_floatVariable9;   // 98
    float m_floatValue9;   // 9C
    float m_floatVariable10;   // A0
    float m_floatValue10;   // A4
    float m_floatVariable11;   // A8
    float m_floatValue11;   // AC
    float m_floatVariable12;   // B0
    float m_floatValue12;   // B4
    float m_floatVariable13;   // B8
    float m_floatValue13;   // BC
    float m_floatVariable14;   // C0
    float m_floatValue14;   // C4
    float m_floatVariable15;   // C8
    float m_floatValue15;   // CC
    float m_floatVariable16;   // D0
    float m_floatValue16;   // D4
    float m_floatVariable17;   // D8
    float m_floatValue17;   // DC
    float m_floatVariable18;   // E0
    float m_floatValue18;   // E4
    float m_floatVariable19;   // E8
    float m_floatValue19;   // EC
    float m_floatVariable20;   // F0
    float m_floatValue20;   // F4
    int m_intVariable1;   // F8
    int m_intValue1;   // FC
    int m_intVariable2;   // 100
    int m_intValue2;   // 104
    int m_intVariable3;   // 108
    int m_intValue3;   // 10C
    int m_intVariable4;   // 110
    int m_intValue4;   // 114
};

BSAssignVariablesModifier::BSAssignVariablesModifier(hkFinishLoadedObjectFlag aFlag)
    : hkbModifier(aFlag)
{
    if (aFlag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = (uint8_t)0x7d;
    }
}
}   // namespace ns_BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5cf40  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.cpp:142
namespace ns_BSAssignVariablesModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct hkMemoryAllocator {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct LocalBSAssignVariablesModifier;

void* BSAssignVariablesModifier_ctor_2(void* memory, const LocalBSAssignVariablesModifier* source);

// src: RTTI (slot 15 of BSAssignVariablesModifier's vtable); the function's name is not known. Clones the modifier: a
// 0x118-byte block from the thread's heap, copy-constructed with BSAssignVariablesModifier_ctor_2 (null when out of memory).
void* BSAssignVariablesModifier_cloneNode(const LocalBSAssignVariablesModifier* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<hkMemoryAllocator**>(router + 0x58))->BlockAlloc(0x118);
    if (memory) {
        return BSAssignVariablesModifier_ctor_2(memory, object);
    }
    return 0;
}
}   // namespace ns_BSAssignVariablesModifier_cloneNode

// @f4 0x141f5cf90  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.cpp:148
void BSAssignVariablesModifier_activate(int64_t self)

{

  if (((fields::BSAssignVariablesModifier *)self)->m_enable_m_bool != '\0') {

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable1 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue1;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable2 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue2;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable3 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue3;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable4 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue4;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable5 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue5;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable6 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue6;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable7 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue7;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable8 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue8;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable9 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue9;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable10 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue10;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable11 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue11;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable12 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue12;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable13 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue13;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable14 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue14;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable15 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue15;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable16 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue16;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable17 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue17;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable18 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue18;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable19 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue19;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatVariable20 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue20;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intVariable1 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue1;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intVariable2 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue2;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intVariable3 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue3;

    *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intVariable4 = *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue4;

  }

  return;

}

// @f4 0x141f5d0b0  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.cpp:136
extern uint8_t hkbModifier_vftable[];
extern uint8_t BSAssignVariablesModifier_vftable[];
void hkbNode_ctor();

uint64_t * BSAssignVariablesModifier_ctor_2(uint64_t *self,int64_t arCopy)

{
  hkbNode_ctor();
  *self = (uint64_t)hkbModifier_vftable;
  *(uint8_t *)(self + 10) = *(uint8_t *)(arCopy + 0x50);
  *self = (uint64_t)BSAssignVariablesModifier_vftable;
  *(uint32_t *)(self + 0xb) = *(uint32_t *)(arCopy + 0x58);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue1 = *(uint32_t *)(arCopy + 0x5c);
  *(uint32_t *)(self + 0xc) = *(uint32_t *)(arCopy + 0x60);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue2 = *(uint32_t *)(arCopy + 100);
  *(uint32_t *)(self + 0xd) = *(uint32_t *)(arCopy + 0x68);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue3 = *(uint32_t *)(arCopy + 0x6c);
  *(uint32_t *)(self + 0xe) = *(uint32_t *)(arCopy + 0x70);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue4 = *(uint32_t *)(arCopy + 0x74);
  *(uint32_t *)(self + 0xf) = *(uint32_t *)(arCopy + 0x78);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue5 = *(uint32_t *)(arCopy + 0x7c);
  *(uint32_t *)(self + 0x10) = *(uint32_t *)(arCopy + 0x80);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue6 = *(uint32_t *)(arCopy + 0x84);
  *(uint32_t *)(self + 0x11) = *(uint32_t *)(arCopy + 0x88);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue7 = *(uint32_t *)(arCopy + 0x8c);
  *(uint32_t *)(self + 0x12) = *(uint32_t *)(arCopy + 0x90);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue8 = *(uint32_t *)(arCopy + 0x94);
  *(uint32_t *)(self + 0x13) = *(uint32_t *)(arCopy + 0x98);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue9 = *(uint32_t *)(arCopy + 0x9c);
  *(uint32_t *)(self + 0x14) = *(uint32_t *)(arCopy + 0xa0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue10 = *(uint32_t *)(arCopy + 0xa4);
  *(uint32_t *)(self + 0x15) = *(uint32_t *)(arCopy + 0xa8);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue11 = *(uint32_t *)(arCopy + 0xac);
  *(uint32_t *)(self + 0x16) = *(uint32_t *)(arCopy + 0xb0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue12 = *(uint32_t *)(arCopy + 0xb4);
  *(uint32_t *)(self + 0x17) = *(uint32_t *)(arCopy + 0xb8);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue13 = *(uint32_t *)(arCopy + 0xbc);
  *(uint32_t *)(self + 0x18) = *(uint32_t *)(arCopy + 0xc0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue14 = *(uint32_t *)(arCopy + 0xc4);
  *(uint32_t *)(self + 0x19) = *(uint32_t *)(arCopy + 200);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue15 = *(uint32_t *)(arCopy + 0xcc);
  *(uint32_t *)(self + 0x1a) = *(uint32_t *)(arCopy + 0xd0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue16 = *(uint32_t *)(arCopy + 0xd4);
  *(uint32_t *)(self + 0x1b) = *(uint32_t *)(arCopy + 0xd8);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue17 = *(uint32_t *)(arCopy + 0xdc);
  *(uint32_t *)(self + 0x1c) = *(uint32_t *)(arCopy + 0xe0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue18 = *(uint32_t *)(arCopy + 0xe4);
  *(uint32_t *)(self + 0x1d) = *(uint32_t *)(arCopy + 0xe8);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue19 = *(uint32_t *)(arCopy + 0xec);
  *(uint32_t *)(self + 0x1e) = *(uint32_t *)(arCopy + 0xf0);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_floatValue20 = *(uint32_t *)(arCopy + 0xf4);
  *(uint32_t *)(self + 0x1f) = *(uint32_t *)(arCopy + 0xf8);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue1 = *(uint32_t *)(arCopy + 0xfc);
  *(uint32_t *)(self + 0x20) = *(uint32_t *)(arCopy + 0x100);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue2 = *(uint32_t *)(arCopy + 0x104);
  *(uint32_t *)(self + 0x21) = *(uint32_t *)(arCopy + 0x108);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue3 = *(uint32_t *)(arCopy + 0x10c);
  *(uint32_t *)(self + 0x22) = *(uint32_t *)(arCopy + 0x110);
  *(uint32_t *)&((fields::BSAssignVariablesModifier *)self)->m_intValue4 = *(uint32_t *)(arCopy + 0x114);
  return self;
}

// @f4 0x141f5d310  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.h:29
namespace ns_BSAssignVariablesModifier_operator_new {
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
void* BSAssignVariablesModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSAssignVariablesModifier_operator_new

// @f4 0x141f5d340  Havok/behavior/custom/modifier/bsassignvariables/BSAssignVariablesModifier.h:29
namespace ns_BSAssignVariablesModifier_operator_delete {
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
void BSAssignVariablesModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSAssignVariablesModifier_operator_delete

// @f4 0x141f5d390
namespace ns_BSAssignVariablesModifier_scalar_deleting_dtor {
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




extern void hkbNode_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSAssignVariablesModifier_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbNode_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x118);
    }
    return self;
}
}   // namespace ns_BSAssignVariablesModifier_scalar_deleting_dtor
