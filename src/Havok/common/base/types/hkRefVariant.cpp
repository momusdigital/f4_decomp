// Functions of Havok/common/base/types/hkRefVariant in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x1418e1ea0  Havok/common/base/types/hkRefVariant.cpp:40
struct Object {
    uint64_t unk00;
    uint16_t refCount;
    uint16_t flags;
};

struct RefPtr {
    Object* object;
};

RefPtr* hkRefVariant_ctor(RefPtr* self, Object** source)
{
    Object* incoming = *source;

    if (incoming == 0 || incoming->flags == 0)
    {
        self->object = incoming;
        return self;
    }

    while (true)
    {
        uint32_t oldValue = *(uint32_t*)&incoming->refCount;
        uint32_t newValue = oldValue ^ (((oldValue + 1) ^ oldValue) & 0xffffu);
        if (_InterlockedCompareExchange((long*)&incoming->refCount, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }

    self->object = incoming;
    return self;
}

// @f4 0x1418e1ef0  Havok/common/base/types/hkRefVariant.cpp:34
namespace ns_hkRefVariant_ctor_hkClass {


// A variant holding a reference to a Havok object.
class hkRefVariant
{
public:
	hkRefVariant(void* o, hkClass const* k);  // src: PC_PDB_2019 0x1418e1ef0

	hkReferencedObject* m_object;  // 00
};

hkRefVariant::hkRefVariant(void* o, hkClass const* k)
{
	if (o && static_cast<hkReferencedObject*>(o)->getMemorySizeAndFlags() != 0) {
		static_cast<hkReferencedObject*>(o)->addReference();
		m_object = static_cast<hkReferencedObject*>(o);
	} else {
		m_object = static_cast<hkReferencedObject*>(o);
	}
}
}   // namespace ns_hkRefVariant_ctor_hkClass

// @f4 0x1418e1f40  Havok/common/base/types/hkRefVariant.cpp:45
namespace ns_hkRefVariant_set {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e1f40
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefVariant_set

// @f4 0x1418e1fd0  Havok/common/base/types/hkRefVariant.cpp:51
namespace ns_hkRefVariant_getClass {
// src: PC_PDB_2019 0x1418e1fd0

class hkVtableClassRegistry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual const void* GetClassOf(const void* type);   // +0x30
};

extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;

class hkRefVariant
{
public:
    const void* getClass() const;

    const hkReferencedObject* m_pType;   // +0x00
};

const void* hkRefVariant::getClass() const
{
    if (m_pType)
        return hkSingleton_hkVtableClassRegistry_s_instance->GetClassOf(m_pType);
    return 0;
}
}   // namespace ns_hkRefVariant_getClass
