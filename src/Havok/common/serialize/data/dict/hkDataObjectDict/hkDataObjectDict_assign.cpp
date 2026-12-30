#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkDataObjectImpl.h"

struct _hkDataObject_MemberHandle;

struct hkTypeManager
{
    enum SubType
    {
        SUB_CSTRING = 5
    };
};

class hkDataClassDict;


class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_memberHandle;
        const char* m_value;
    };

    struct MemberAccess
    {
        MemberData* m_data;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

char* hkString_strDup(const char* src);

// src: PC_PDB_2019 0x1417d2b80
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const char* value)
{
    MemberAccess mem;
    _writeAccess(handle, hkTypeManager::SUB_CSTRING);
    const char* newValue = value ? hkString_strDup(value) : 0;
    m_memberData[mem.m_index].m_value = newValue;
}
