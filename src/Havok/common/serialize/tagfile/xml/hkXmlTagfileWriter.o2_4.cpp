// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"

// @f4 0x1417f46c0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:673
// src: RTTI
class hkDataClassImpl
{
public:
    virtual void unk00();
    virtual void getWorld();
    virtual const char* getName() const;
};

// src: RTTI
class hkDataObjectImpl
{
public:
    virtual void unk00();
    virtual hkDataObject_Handle getHandle() const;
    virtual hkDataClassImpl* getClass() const;
};

// src: PC_PDB_2019 hkDataObject
class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

// src: RTTI

void hkOstream_printf(void*,const char*,...);

extern const char str_s_object_id_04i_type_s[];
extern const char str_s_object[];

struct HandleMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

int hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(const HandleMap* map, hkDataObject_Handle key, int def);

namespace
{
    // src: PC_PDB_2019 0x1417f46c0
    struct Context
    {
        void writeObject(const hkDataObject& obj, hkOstream& os);

        const char* unk00;
        void* unk08;
        void* unk10;
        HandleMap unk18;
    };
}

void Context_writeObjectMembers(Context* ctx, const hkDataObject& obj, hkOstream& os);

// src: PC_PDB_2019 0x1417f46c0
void Context::writeObject(const hkDataObject& obj, hkOstream& os)
{
    hkDataObject_Handle nullHandle = { 0, 0 };
    int id = hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(&unk18, obj.m_impl ? obj.m_impl->getHandle() : nullHandle, -1);
    hkOstream_printf(&os, str_s_object_id_04i_type_s, unk00, id, obj.m_impl->getClass()->getName());
    Context_writeObjectMembers(this, obj, os);
    hkOstream_printf(&os, str_s_object, unk00);
}
