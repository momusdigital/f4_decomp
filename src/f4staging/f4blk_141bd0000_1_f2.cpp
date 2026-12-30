// src/f4staging/f4blk_141bd0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bd1440
namespace f4m_141bd1440 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiFloatExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Float Data).
class NiFloatExtraData : public NiExtraData
{
public:
    bool FUN_141bd1440(NiObject* object);

    float floatData;   // 018
};

bool NiFloatExtraData::FUN_141bd1440(NiObject* object)
{
    if (!object)
        return false;
    if (floatData != static_cast<NiFloatExtraData*>(object)->floatData)
        return false;
    return true;
}
}   // namespace f4m_141bd1440

// @f4 0x141bd1880
namespace f4m_141bd1880 {
// Stand-in layouts for the NiMain base chain; only the members this function
// touches are named, at their recorded offsets. The vtable pointer sits at
// offset 0 of NiObject.
class NiFloatsExtraData : public NiExtraData
{
public:
    unsigned int m_uiSize;      // 0x18  number of stored floats
    float* m_pfValue;           // 0x20  the stored float array

    virtual bool IsEqual(NiObject* pObject);
};

// Compares count and contents of the float array against another extra-data
// object. A null array on only one side is a difference; both null compares
// equal once the counts are equal.
// src: PC_PDB_2019 0x141bd1880
bool NiFloatsExtraData::IsEqual(NiObject* pObject)
{
    NiFloatsExtraData* pkOther = (NiFloatsExtraData*)pObject;
    if (!pkOther)
        return false;

    if (m_uiSize != pkOther->m_uiSize)
        return false;

    if (m_pfValue && !pkOther->m_pfValue)
        return false;

    if (!m_pfValue && pkOther->m_pfValue)
        return false;

    if (m_pfValue)
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
        {
            if (m_pfValue[i] != pkOther->m_pfValue[i])
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141bd1880

// @f4 0x141bd1f00
namespace f4m_141bd1f00 {
// Reference: saved FNV nifogproperty.cpp equality logic; target compares two three-float color values. No inherited volatile casts used.
struct Color {float red,green,blue;bool operator==(const Color& other)const{return red==other.red && green==other.green && blue==other.blue;}};
struct Object {void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short flags,field2a;float depth;Color first,second;bool Enabled()const{return ((unsigned char)flags&1)!=0;}unsigned Function()const{return flags&6;}bool FUN_141baaf30(const Object*);bool FUN_141bd1f00(const Object*);};
bool Object::FUN_141bd1f00(const Object* other){if(FUN_141baaf30(other) && other->Enabled()==Enabled() && depth==other->depth && other->Function()==Function() && first==other->first && second==other->second)return true;return false;}
}   // namespace f4m_141bd1f00
