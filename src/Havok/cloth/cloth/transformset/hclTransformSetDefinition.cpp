// Functions of Havok/cloth/cloth/transformset/hclTransformSetDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141f8f200  Havok/cloth/cloth/transformset/hclTransformSetDefinition.cpp:18
// src: RTTI (??_7hclTransformSetDefinition@@6B@ at 0x142e8ec08)
extern "C" void hkStringPtr_ctor_char(void* string, const char* text);

class hclTransformSetDefinition {
public:
    hclTransformSetDefinition();
    virtual void UnknownVirtual();

    int32_t flags;
    uint64_t name;
    void* link;
};

hclTransformSetDefinition::hclTransformSetDefinition()
{
    flags = -65535;
    hkStringPtr_ctor_char(&name, "Unnamed");
    memset(&link, 0, sizeof(link));
}

// @f4 0x141f8f240  Havok/cloth/cloth/transformset/hclTransformSetDefinition.cpp:23
namespace ns_hclTransformSetDefinition_checkTransformSetValidity {
struct hkOstream
{
    char reserved[0x20];
};

void hkErrStream_ctor(hkOstream* stream, char* buffer, int size) throw();
hkOstream* hkOstream_operator_shl_char_2(hkOstream* stream, const char* text) throw();
hkOstream* hkOstream_operator_shl_uint(hkOstream* stream, int value) throw();
void hkError_messageWarning(uint32_t id, const char* message, const char* file, int line) throw();
void hkErrStream_dtor(hkOstream* stream) throw();

struct hclTransformSet
{
    char pad[0x18];
    int32_t m_transforms_m_size;                      // 0x18
};


struct hclTransformSetDefinition
{
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hkBool checkTransformSetValidity(const hclTransformSet* input);

    char pad08[0x14];
    int32_t numTransforms;              // 0x1c
};

hkBool hclTransformSetDefinition::checkTransformSetValidity(const hclTransformSet* transformSet)
{
    int32_t actual = transformSet->m_transforms_m_size;
    hkBool result = true;
    if (actual != numTransforms)
    {
        char assertBuf[0x200];
        hkOstream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&ostr, "Invalid number of transforms ("), actual),
                                    "). Expected "), numTransforms), " transforms.");
        hkError_messageWarning(0xc1014116, assertBuf, "TransformSet\\hclTransformSetDefinition.cpp", 0x1e);
        hkErrStream_dtor(&ostr);
        result = false;
    }
    return result;
}
}   // namespace ns_hclTransformSetDefinition_checkTransformSetValidity
