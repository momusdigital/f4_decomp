// Functions of Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <xmmintrin.h>
#include "shared/HkReferencedObject.h"
#include "fields/hkbModifierWrapper.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141ef0f80  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:16
namespace ns_hkbModifierWrapper_ctor_hkbNodeType {
// src: PC_PDB_2019 0x141ef0f80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char hkbModifierWrapper_vftable[];

void* hkbNode_ctor_hkbNodeType(void* self, hkbNodeType);

class hkbModifierWrapper
{
protected:
    hkbModifierWrapper(hkbNodeType);

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t m_enable_m_bool;   // 50
    uint8_t pad51[0x7];
    struct { uint64_t unk00; } m_modifier;   // 58 hkRefPtr<hkbModifier>
};

hkbModifierWrapper::hkbModifierWrapper(hkbNodeType nodeType)
{
    hkbNode_ctor_hkbNodeType(this, nodeType);
    m_enable_m_bool = (uint8_t)0x1;
    ((void**)this)[0] = hkbModifierWrapper_vftable;
    m_modifier.unk00 = 0;
}
}   // namespace ns_hkbModifierWrapper_ctor_hkbNodeType

// @f4 0x141ef0fc0  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:22
namespace ns_hkbModifierWrapper_ctor {



struct hkArrayHeader {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;   // +0x10
    hkArrayHeader m_cachedBindables; // +0x18
    bool m_areBindablesCached;    // +0x28
    bool m_hasEnableChanged;      // +0x29
};

class hkbNode : public hkbBindable {
public:
    uint64_t m_userData; // +0x30
    const char* m_name;  // +0x38
    int16_t m_id;        // +0x40
    int8_t m_cloneState; // +0x42
    int8_t m_type;       // +0x43
    hkbNodeInfo* m_nodeInfo;    // +0x48

protected:
    hkbNode(const hkbNode& node);
};

class hkbModifier : public hkbNode {
public:
    bool m_enable;           // +0x50
    bool m_padModifier[3];   // +0x51

protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod) { m_enable = mod.m_enable; }
};

class hkbModifierWrapper : public hkbModifier {
public:
    hkRefPtr<hkbModifier> m_modifier; // +0x58

protected:
    hkbModifierWrapper(const hkbModifierWrapper& mod);
};

// Copies the wrapper, taking a new reference on the wrapped modifier.
hkbModifierWrapper::hkbModifierWrapper(const hkbModifierWrapper& mod) // src: PC_PDB_2019 0x141ef0fc0
    : hkbModifier(mod), m_modifier(mod.m_modifier) {}
}   // namespace ns_hkbModifierWrapper_ctor

// @f4 0x141ef1050  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:27
namespace ns_hkbModifierWrapper_dtor {
struct hkbModifierWrapper;

struct hkbModifierWrapper
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
};

extern unsigned char hkbModifierWrapper_vftable[];
void hkbNode_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbModifierWrapper_dtor(hkbModifierWrapper* apArg1)
{
    apArg1->m0 = hkbModifierWrapper_vftable;
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbModifierWrapper_dtor

// @f4 0x141ef10c0  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:31
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbModifierWrapper_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  if (*(int64_t *)&((fields::hkbModifierWrapper *)self)->m_modifier_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must provide a child modifier."));
    return 0;
  }
  return 1;
}

// @f4 0x141ef10f0  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:42
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbModifierWrapper_cloneNode();
};

int BGSActionData::hkbModifierWrapper_cloneNode() {
    return 0;
}

// @f4 0x141ef1100  Havok/behavior/behavior/modifier/wrapper/hkbModifierWrapper.cpp:49
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbModifier : public hkReferencedObject
{
};

class hkbModifierWrapper : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141ef1100
void hkbModifierWrapper::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}
