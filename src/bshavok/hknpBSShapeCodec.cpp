// Functions of bshavok/hknpBSShapeCodec in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "types/hknpBSShapeCodec.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141dd76e0  bshavok/hknpBSShapeCodec.cpp:23
struct hknpShape;
struct hknpBody;
struct hknpQueryFilterData;
struct Object4;
struct Object5;
struct Object6;

struct hknpShape
{
    uint8_t pad0[0x20];
    hkRefCountedProperties* m_properties; // +0x20
};

struct hknpBody
{
    uint8_t pad0[0x44];
    int m_collisionFilterInfo; // +0x44
};

struct hknpQueryFilterData
{
    uint8_t pad0[0x4];
    int m_collisionFilterInfo; // +0x4
    void* m_userData; // +0x8
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

Object4* hkRefCountedProperties_accessProperty(void*, int, void*, void*);

void hknpBSShapeCodec_decode(const hknpBSShapeCodec* apArg1, unsigned short aShapeTag, void* apArg3, hknpBody* apBody, const hknpShape* apArg5, hknpShape* apParentShape, void* apArg7, Object6* apShape, hknpQueryFilterData* apDecodedDataOut)
{
    Object4* value2;
    if (apParentShape->m_properties == 0)
    {
        value2 = 0;
    }
    else
    {
        Object4* result = (Object4*)(hkRefCountedProperties_accessProperty(apParentShape->m_properties, 0xf601, apArg3, apBody));
        value2 = result;
    }
    if (apBody != 0)
    {
        apDecodedDataOut->m_collisionFilterInfo = apBody->m_collisionFilterInfo;
    }
    if ((value2 != 0 && value2->m18 > 0) && aShapeTag != 0xffff)
    {
        Object5* value4 = (Object5*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)aShapeTag) * 3) * 8);
        apDecodedDataOut->m_userData = (void*)(unsigned __int64)(unsigned int)(*(int*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)aShapeTag) * 3) * 8 + 0x14));
        if ((apDecodedDataOut->m_collisionFilterInfo & 0x7f) != 0x1e)
        {
            return;
        }
        apDecodedDataOut->m_collisionFilterInfo = value4->m10;
        return;
    }
    if (apShape != 0)
    {
        apDecodedDataOut->m_userData = apShape->m18;
    }
}
