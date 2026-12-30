// Functions of gamebryo/corelibs/nianimation/NiTextKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "shared/Member8_Object.h"

// @f4 0x141c56aa0  gamebryo/corelibs/nianimation/NiTextKey.cpp:24
namespace ns_NiTextKey_ctor_float {
struct NiTextKey;

struct NiTextKey
{
	float m_fTime;
	char pad04[0x4];
	Member8_Object k8;
};

void BSFixedString_ctor(void*);
void BSFixedString_operator_assign(void*, unsigned __int64);

NiTextKey* NiTextKey_ctor_float(NiTextKey* apThis, float fTime, unsigned __int64 kText)
{
	BSFixedString_ctor(&apThis->k8);
	apThis->m_fTime = fTime;
	BSFixedString_operator_assign(&apThis->k8, kText);
	return apThis;
}
}   // namespace ns_NiTextKey_ctor_float

// @f4 0x141c56b00  gamebryo/corelibs/nianimation/NiTextKey.cpp:30
namespace ns_NiTextKey_dtor {
struct NiTextKey;

struct NiTextKey
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_dtor(void*);

void NiTextKey_dtor(NiTextKey* apArg1)
{
    BSFixedString_dtor(&apArg1->m8);
}
}   // namespace ns_NiTextKey_dtor

// @f4 0x141c56b10  gamebryo/corelibs/nianimation/NiTextKey.cpp:34
struct NiTextKey;

struct NiTextKey
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void SetText();
};

void BSFixedString_operator_assign(void*);

void NiTextKey::SetText()
{
    BSFixedString_operator_assign(&m8);
}

// @f4 0x141c56b20  gamebryo/corelibs/nianimation/NiTextKey.cpp:39
namespace ns_NiTextKey_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    void* pData;
};

class NiTextKey
{
public:
    NiTextKey* Copy();

    static void* operator new(size_t aSize) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
    }

    float m_fTime;              // 0x00
    BSFixedString m_kText;      // 0x08
};

// src: PC_PDB_2019 0x141c56b20
NiTextKey* NiTextKey::Copy()
{
    NiTextKey* pCopy = new NiTextKey;
    pCopy->m_fTime = m_fTime;
    pCopy->m_kText = m_kText;
    return pCopy;
}
}   // namespace ns_NiTextKey_Copy

// @f4 0x141c56ba0  gamebryo/corelibs/nianimation/NiTextKey.cpp:51
namespace ns_NiTextKey_LoadBinary {
class Object;

class NiBinaryStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(Object* object, uint32_t count);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    void LoadFixedString(BSFixedString& string);

    uint8_t unknown000[0x398];
    NiBinaryStream* interface398;
};

class Object
{
public:
    void NiTextKey_LoadBinary(NiStream& stream);

    uint8_t unknown000[0x8];
    BSFixedString string008;
    uint8_t Seek[0x388];
    NiBinaryStream* interface398;
};

void Object::NiTextKey_LoadBinary(NiStream& stream)
{
    NiBinaryStream* reader = stream.interface398;
    uint64_t result = reader->DoRead(this, 4);
    reader->m_uiAbsoluteCurrentPos += result;
    stream.LoadFixedString(string008);
}
}   // namespace ns_NiTextKey_LoadBinary

// @f4 0x141c56c00  gamebryo/corelibs/nianimation/NiTextKey.cpp:57
namespace ns_NiTextKey_SaveBinary {
struct NiTextKey
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(NiTextKey* result, int count);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

void NiStream_SaveFixedString(NiStream* source, uint8_t* data);

void NiTextKey_SaveBinary(NiTextKey* result, NiStream& stream)
{
    NiBinaryStream* accumulator = stream.m_pkOstr;
    uint64_t added = accumulator->DoWrite(result, 4);
    accumulator->m_uiAbsoluteCurrentPos += added;
    NiStream_SaveFixedString(&stream, &result->unknown008);
}
}   // namespace ns_NiTextKey_SaveBinary

// @f4 0x141c56c60  gamebryo/corelibs/nianimation/NiTextKey.cpp:63
namespace ns_NiTextKey_RegisterStreamables {
class NiStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void RegisterFixedString(uint8_t* value);
};

struct NiTextKey
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
    void RegisterStreamables(NiStream& object);
};

void NiTextKey::RegisterStreamables(NiStream& stream)
{
    stream.RegisterFixedString(&unknown008);
}
}   // namespace ns_NiTextKey_RegisterStreamables
