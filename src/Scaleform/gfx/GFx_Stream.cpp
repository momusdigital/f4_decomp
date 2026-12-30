// Functions of Scaleform/gfx/GFx_Stream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdarg.h>
#include "shared/ArrData.h"
#include "shared/RefCounted.h"

// @f4 0x1422f9d80  Scaleform/gfx/GFx_Stream.cpp:38
namespace ns_Scaleform_GFx_Stream_ctor_File {
struct Stream;

struct Stream
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
};

extern unsigned char Scaleform_GFx_Stream_vftable[];
void Scaleform_StringDH_ctor_MemoryHeap_SF_String(void*, void*);
void Scaleform_GFx_Stream_Initialize(void*, void*, void*, void*);

void* Scaleform_GFx_Stream_ctor_File(Stream* apThis, void* pinput, void* pheap, void* plog, void* pparseControl)
{
    apThis->m0 = Scaleform_GFx_Stream_vftable;
    (&apThis->m20)[0] = 0;
    Scaleform_StringDH_ctor_MemoryHeap_SF_String(&apThis->m30, pheap);
    apThis->m60 = &apThis->m6c;
    apThis->m68 = 0x200;
    Scaleform_GFx_Stream_Initialize(apThis, pinput, plog, pparseControl);
    return apThis;
}
}   // namespace ns_Scaleform_GFx_Stream_ctor_File

// @f4 0x1422f9df0  Scaleform/gfx/GFx_Stream.cpp:48
// src: PC_PDB_2019 0x1422f9df0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_Stream_vftable[];
void Scaleform_RefCountImpl_Release(uint8_t*);
void Scaleform_StringDH_ctor_MemoryHeap_SF_String(uint8_t*, uint8_t*);
void Scaleform_String_Clear(uint8_t*);

uint8_t* Scaleform_GFx_Stream_ctor_uchar(uint8_t* self, uint64_t pbuffer, uint32_t bufSize, uint64_t pheap, uint64_t plog, uint64_t pparseControl)
{
    uint64_t v0;
    uint32_t v1;
    uint64_t v2;
    uint32_t t0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_Stream_vftable;
    *(uint64_t*)((self + 0x30) - 0x10) = (uint64_t)0;
    Scaleform_StringDH_ctor_MemoryHeap_SF_String((self + 0x30), (uint8_t*)pheap);
    *(uint64_t*)(self + 0x60) = pbuffer;
    if ((pbuffer != (uint64_t)0)) {
        *(uint32_t*)(self + 0x68) = bufSize;
        v0 = pbuffer;
    } else {
        *(uint32_t*)(self + 0x68) = 0;
        v0 = (uint64_t)0;
    }
    if ((*(uint64_t*)(self + 0x20) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(self + 0x20));
    }
    *(uint64_t*)(self + 0x20) = (uint64_t)0;
    *(uint64_t*)(self + 0x8) = plog;
    *(uint64_t*)(self + 0x10) = pparseControl;
    if ((pparseControl != (uint64_t)0)) {
        v1 = *(uint32_t*)((uint8_t*)(uint8_t*)pparseControl + 0x18);
        v2 = pparseControl;
    } else {
        v1 = 0;
        v2 = (uint64_t)0;
    }
    *(uint32_t*)(self + 0x18) = v1;
    *(uint16_t*)(self + 0x28) = (uint16_t)0x0;
    Scaleform_String_Clear((self + 0x30));
    *(uint64_t*)(self + 0x44) = (uint64_t)0;
    *(uint32_t*)(self + 0x40) = 0;
    t0 = ((uint32_t*)(self + 0x68))[0];
    *(uint32_t*)(self + 0x4c) = 0;
    *(uint8_t*)(self + 0x58) = (uint8_t)0x0;
    *(uint32_t*)(self + 0x50) = t0;
    *(uint32_t*)(self + 0x54) = t0;
    return self;
}

// @f4 0x1422f9f80  Scaleform/gfx/GFx_Stream.cpp:62
namespace ns_Scaleform_GFx_Stream_dtor {
extern const void* const Scaleform_GFx_Stream_vftable[];
extern const void* const Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable[];
extern void* Scaleform_Memory_pGlobalHeap;

struct Stream
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* owner;
    uint64_t unk28;
    void* refCounted;
    uint64_t unk38;
};


struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
};

extern "C" void Scaleform_RefCountImpl_Release(void* owner);

void Scaleform_GFx_Stream_dtor(Stream* holder)
{
    RefCounted* counted = (RefCounted*)((uintptr_t)holder->refCounted & 0xfffffffffffffffc);
    holder->vtable = Scaleform_GFx_Stream_vftable;

    if (_InterlockedDecrement(&counted->refCount) == 0)
    {
        MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        manager->unk68();
    }

    if (holder->owner != 0)
        Scaleform_RefCountImpl_Release(holder->owner);

    holder->vtable = Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable;
}
}   // namespace ns_Scaleform_GFx_Stream_dtor

// @f4 0x1422f9ff0
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_LogBase_Scaleform_GFx_Stream_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_Stream_scalar_deleting_dtor

// @f4 0x1422fa020
namespace ns_Scaleform_GFx_Stream_scalar_deleting_dtor {
struct Stream;
struct Object2;
struct MemoryHeap;

struct Stream
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable[];
extern unsigned char Scaleform_GFx_Stream_vftable[];
void* operator_delete_BGSAIWorldLocation(Stream*);
void* Scaleform_RefCountImpl_Release(void*);

Stream* Scaleform_GFx_Stream_scalar_deleting_dtor(Stream* apArg1, int apArg2)
{
    unsigned __int64 value = ((unsigned __int64)apArg1->m30) & 0xfffffffffffffffc;
    apArg1->m0 = Scaleform_GFx_Stream_vftable;
    Object2* sub = (Object2*)value;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m0 = Scaleform_GFx_LogBase_Scaleform_GFx_Stream_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Stream_scalar_deleting_dtor

// @f4 0x1422fa090
namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_StringReader_scalar_deleting_dtor {
struct StringReader;

struct StringReader
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_String_InitStruct_vftable[];
void operator_delete_BGSAIWorldLocation(StringReader*, unsigned char);

void* Scaleform_GFx_Stream_ReadStringWithLength_StringReader_scalar_deleting_dtor(StringReader* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_String_InitStruct_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_StringReader_scalar_deleting_dtor

// @f4 0x1422fa0e0  Scaleform/gfx/GFx_Stream.cpp:530
namespace ns_Scaleform_GFx_Stream_CloseTag {
namespace Scaleform { namespace GFx {
class Stream {
public:
    void CloseTag();
    void SetPosition(int pos);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t UnusedBits;            // 29
    uint16_t unk2a;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    int TagStack[2];               // 40
    unsigned TagStackEntryCount;   // 48
};
}}

// src: PC_PDB_2019 0x1422fa0e0
void Scaleform::GFx::Stream::CloseTag() {
    --TagStackEntryCount;
    SetPosition(TagStack[TagStackEntryCount]);
    UnusedBits = 0;
}
}   // namespace ns_Scaleform_GFx_Stream_CloseTag

// @f4 0x1422fa150  Scaleform/gfx/GFx_Stream.cpp:738
namespace ns_Scaleform_GFx_Stream_GetLog {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_Stream_GetLog();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_Stream_GetLog()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_Stream_GetLog

// @f4 0x1422fa160  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_char {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_char();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_char()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_char

// @f4 0x1422fa170  Scaleform/gfx/GFx_Stream.cpp:539
namespace ns_Scaleform_GFx_Stream_GetTagEndPosition {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Stream
{
public:
    uint8_t unknown000[0x40];
    int TagStack[2];
    uint32_t TagStackEntryCount;
};

}
}

int Scaleform_GFx_Stream_GetTagEndPosition(Scaleform::GFx::Stream* const object)
{
    uint32_t index = object->TagStackEntryCount - 1;
    if (index < 2)
        return object->TagStack[index];
    return 0;
}
}   // namespace ns_Scaleform_GFx_Stream_GetTagEndPosition

// @f4 0x1422fa190  Scaleform/gfx/GFx_Stream.cpp:317
namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_StringReader_InitString {
struct Stream {
    uint8_t unk00[0x29];
    uint8_t flag;
    uint8_t unk2a[0x22];
    uint32_t readPos;
    uint32_t endPos;
    uint8_t unk54[0x0c];
    uint8_t* buffer;
};

struct StringReader {
    uint8_t unk00[0x08];
    Stream* pStream;
    void InitString(uint8_t* output, uint64_t count);
};

void Scaleform_GFx_Stream_PopulateBuffer(void* stream, int amount);

void StringReader::InitString(uint8_t* pbuffer, uint64_t size)
{
    for (uint64_t i = 0; i < size; ++i)
    {
        Stream* stream = pStream;
        uint32_t endPos = stream->endPos;
        stream->flag = 0;
        int available = (int)(endPos - stream->readPos);
        if (available < 1)
            Scaleform_GFx_Stream_PopulateBuffer(stream, 1);
        uint8_t value = stream->buffer[stream->readPos++];
        pbuffer[i] = value;
    }
}
}   // namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_StringReader_InitString

// @f4 0x1422fa220  Scaleform/gfx/GFx_Stream.cpp:66
namespace ns_Scaleform_GFx_Stream_Initialize {
// src: PC_PDB_2019 0x1422fa220 (Scaleform/GFx/GFx_Stream.cpp)
// Stream::Initialize: attaches the stream to a file, a log and a parse control and resets the read state.

namespace Scaleform {

class RefCountVImpl;

// RefCountVImpl::AddRef / Release (PC_PDB_2019 names; not bound in the shared map, so called by address).
void Scaleform_RefCountImpl_AddRef(RefCountVImpl* object);
void Scaleform_RefCountImpl_Release(RefCountVImpl* object);

// src: Scaleform SDK (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }

    int RefCount;  // 08
};

// src: Scaleform SDK (Ptr<C>, assignment from a raw pointer)
template <class C>
class Ptr
{
public:
    void operator=(C* pobj)
    {
        if (pobj)
            pobj->AddRef();
        if (pObject)
            pObject->Release();
        pObject = pobj;
    }

    C* pObject;
};

// src: Scaleform SDK (File, the virtual functions used here)
class File : public RefCountVImpl
{
public:
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
};

class Log : public RefCountVImpl
{
};

class MemoryHeap;

// src: Scaleform SDK (String)
class String
{
public:
    void operator=(const char* pstr);
    void Clear();

    void* pData;  // 00
};

// src: Scaleform SDK (StringDH: a String with its own heap)
class StringDH : public String
{
public:
    void operator=(const char* pstr) { String::operator=(pstr); }

    MemoryHeap* pHeap;  // 08
};

namespace GFx {

// src: Scaleform SDK (GFx::State)
class State : public RefCountVImpl
{
public:
    int SType;  // 10
};

// src: PC_PDB_2019 (Scaleform::GFx::ParseControl, the field used here)
class ParseControl : public State
{
public:
    unsigned GetParseFlags() const { return ParseFlags; }

    unsigned ParseFlags;  // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::Stream, the fields used here)
class Stream
{
public:
    void Initialize(File* pinput, Log* plog, ParseControl* pparseControl);

    void* pLogBase;                 // 00 (LogBase<Stream>)
    Log* pLog;                      // 08
    ParseControl* pParseControl;    // 10
    unsigned ParseFlags;            // 18
    Ptr<File> pInput;               // 20
    unsigned char CurrentByte;      // 28
    unsigned char UnusedBits;       // 29
    StringDH FileName;              // 30
    int TagStack[2];                // 40
    unsigned TagStackEntryCount;    // 48
    unsigned Pos;                   // 4c
    unsigned DataSize;              // 50
    unsigned FilePos;               // 54
    bool ResyncFile;                // 58
};

// src: PC_PDB_2019 0x1422fa220
void Stream::Initialize(File* pinput, Log* plog, ParseControl* pparseControl)
{
    pInput = pinput;
    pLog = plog;
    pParseControl = pparseControl;
    ParseFlags = pparseControl ? pparseControl->GetParseFlags() : 0;
    CurrentByte = 0;
    UnusedBits = 0;

    if (pinput)
        FileName = pinput->GetFilePath();
    else
        FileName.Clear();

    TagStackEntryCount = 0;
    TagStack[0] = 0;
    TagStack[1] = 0;
    Pos = 0;
    DataSize = 0;
    ResyncFile = false;
    FilePos = pinput ? pinput->Tell() : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Stream_Initialize

// @f4 0x1422fa2f0  Scaleform/gfx/GFx_Log.h:183
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogBase_Scaleform_GFx_Stream_IsVerboseActionErrors()
{
    return true;
}

// @f4 0x1422fa300  Scaleform/gfx/GFx_Stream.cpp:740
namespace ns_Scaleform_GFx_Stream_IsVerboseParse {
// src: PC_PDB_2019 0x1422fa300

namespace Scaleform
{

class Log;

namespace GFx
{

class ParseControl;

class Stream
{
public:
    bool IsVerboseParse() const;

private:
    void *unk00;                   // 0x00
    Scaleform::Log *pLog;          // 0x08
    ParseControl *pParseControl;   // 0x10
    unsigned int ParseFlags;       // 0x18
};

bool Stream::IsVerboseParse() const
{
    return (ParseFlags & 1) != 0;
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Stream_IsVerboseParse

// @f4 0x1422fa310  Scaleform/gfx/GFx_Stream.cpp:746
namespace ns_Scaleform_GFx_Stream_IsVerboseParseAction {
// src: PC_PDB_2019 0x1422fa310

namespace Scaleform
{
    namespace GFx
    {
        // The SWF tag stream; only the verbose-parse bit of its parse flags is read here.
        class Stream
        {
        public:
            bool IsVerboseParseAction() const;

        private:
            uint8_t m_reserved[0x18];
            unsigned int ParseFlags;
        };

        // src: PC_PDB_2019 0x1422fa310
        bool Stream::IsVerboseParseAction() const
        {
            return ((ParseFlags >> 1) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Stream_IsVerboseParseAction

// @f4 0x1422fa320  Scaleform/gfx/GFx_Stream.cpp:744
namespace ns_Scaleform_GFx_Stream_IsVerboseParseMorphShape {
namespace Scaleform
{
class Log;

namespace GFx
{
class ParseControl;

// Base class that routes parse messages to the log; only its size matters here.
template <class T>
class LogBase
{
public:
    virtual ~LogBase();

protected:
    virtual bool IsVerboseActionErrors() const;
};

class Stream : public LogBase<Stream>
{
public:
    bool IsVerboseParseShape() const;

    Scaleform::Log* pLog;          // 0x08
    ParseControl* pParseControl;   // 0x10
    unsigned int ParseFlags;       // 0x18
};
}
}

// src: PC_PDB_2019 0x1422fa320
bool Scaleform::GFx::Stream::IsVerboseParseShape() const
{
    return (ParseFlags >> 5) & 1;
}
}   // namespace ns_Scaleform_GFx_Stream_IsVerboseParseMorphShape

// @f4 0x1422fa330  Scaleform/gfx/GFx_Stream.cpp:742
namespace ns_Scaleform_GFx_Stream_IsVerboseParseShape {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    // src: PC_PDB_2019 0x1422fa330
    bool IsVerboseParseShape() const;

private:
    void* unk00;             // 0  LogBase<Stream> stand-in
    void* pLog;              // 8
    void* pParseControl;     // 16
    unsigned int ParseFlags; // 24
};

// src: PC_PDB_2019 0x1422fa330
bool Stream::IsVerboseParseShape() const
{
    return (ParseFlags >> 4) & 1u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Stream_IsVerboseParseShape

// @f4 0x1422fa340  Scaleform/gfx/GFx_Stream.cpp:473
namespace ns_Scaleform_GFx_Stream_OpenTag_TagInfo {
extern const char str_Tag_type_d_Tag_length_d_offset_d[];
namespace Scaleform {
namespace GFx {

typedef int TagType;

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    void LogParse(const char* pfmt, ...) const;
};


class Stream : public LogBase<Stream> {
private:
    bool PopulateBuffer(int necessarySize);
public:
    TagType OpenTag(TagInfo* pTagInfo);

    __forceinline unsigned int ReadU16()
    {
        if ((int)(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        unsigned short val = pBuffer[Pos + 1];
        val = (unsigned short)(val << 8);
        val |= pBuffer[Pos];
        Pos += 2;
        return val;
    }

    __forceinline unsigned int ReadU32Raw()
    {
        if ((int)(DataSize - Pos) < 4) {
            PopulateBuffer(4);
        }
        unsigned int result = pBuffer[Pos + 3];
        result = (result << 8) | pBuffer[Pos + 2];
        result = (result << 8) | pBuffer[Pos + 1];
        result = (result << 8) | pBuffer[Pos];
        Pos += 4;
        return result;
    }

    __forceinline int Tell() const { return FilePos - DataSize + Pos; }

    void* pLog;
    void* pParseControl;
    unsigned int ParseFlags;
    unsigned int pad1;
    void* pInput;
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    unsigned char pad2[6];
    char FileName[16];
    int TagStack[2];
    unsigned int TagStackEntryCount;
    unsigned int Pos;
    unsigned int DataSize;
    unsigned int FilePos;
    bool ResyncFile;
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 0x1422fa340
TagType Stream::OpenTag(TagInfo* pTagInfo)
{
    UnusedBits = 0;
    int tagOffset = Tell();
    int header = ReadU16();
    TagType tagType = header >> 6;
    int tagLength = header & 0x3f;
    if (tagLength == 0x3f) {
        UnusedBits = 0;
        tagLength = ReadU32Raw();
    }
    pTagInfo->TagOffset = tagOffset;
    pTagInfo->TagType = tagType;
    pTagInfo->TagLength = tagLength;
    pTagInfo->TagDataOffset = Tell();
    if (ParseFlags & 1) {
        LogParse(str_Tag_type_d_Tag_length_d_offset_d, tagType, tagLength, tagOffset);
    }
    TagStack[TagStackEntryCount++] = Tell() + tagLength;
    return tagType;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Stream_OpenTag_TagInfo

// @f4 0x1422fa480  Scaleform/gfx/GFx_Stream.cpp:506
namespace ns_Scaleform_GFx_Stream_OpenTag {
namespace Scaleform {
namespace GFx {

template<class T>
class LogBase {
public:
    void LogParse(const char* pfmt, ...) const throw();
};

extern const char str_Tag_type_d_Tag_length_d[];

class Stream : public LogBase<Stream> {
    bool PopulateBuffer(int size) throw();
public:
    char pad00[0x18];
    unsigned char LogFlags;           // +0x18
    char pad19[0x10];
    unsigned char UnusedBits;         // +0x29
    char pad2a[0x16];
    int TagStack[2];                  // +0x40
    unsigned int TagStackEntryCount;  // +0x48
    unsigned int Pos;                 // +0x4c
    unsigned int DataSize;            // +0x50
    unsigned int FilePos;             // +0x54
    char pad58[0x08];
    unsigned char* pBuffer;           // +0x60

    __forceinline unsigned short ReadU16() {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        unsigned short val = static_cast<unsigned short>(pBuffer[Pos + 1]);
        val = static_cast<unsigned short>((val << 8) | pBuffer[Pos]);
        Pos += 2;
        return val;
    }

    __forceinline unsigned int ReadU32() {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 4) {
            PopulateBuffer(4);
        }
        unsigned int val = pBuffer[Pos + 3];
        val = (val << 8) | pBuffer[Pos + 2];
        val = (val << 8) | pBuffer[Pos + 1];
        val = (val << 8) | pBuffer[Pos];
        Pos += 4;
        return val;
    }

    int OpenTag();
};

int Stream::OpenTag() {
    int tagHeader = ReadU16();
    int tagType = tagHeader >> 6;
    int tagLength = tagHeader & 0x3F;
    if (tagLength == 0x3F) {
        tagLength = static_cast<int>(ReadU32());
    }

    if (LogFlags & 1) {
        LogParse(str_Tag_type_d_Tag_length_d, tagType, tagLength);
    }

    int endPos = static_cast<int>(FilePos - DataSize + Pos) + tagLength;
    TagStack[TagStackEntryCount] = endPos;
    ++TagStackEntryCount;
    return tagType;
}

}
}
}   // namespace ns_Scaleform_GFx_Stream_OpenTag

// @f4 0x1422fa580  Scaleform/gfx/GFx_Stream.cpp:267
void Scaleform_GFx_Stream_PopulateBuffer(void*, int);

void Scaleform_GFx_Stream_PopulateBuffer1(void* apArg1)
{
    Scaleform_GFx_Stream_PopulateBuffer(apArg1, 1);
}

// @f4 0x1422fa6c0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_char {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422fa6c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<char, AllocatorGH<char, 2>, ArrayDefaultPolicy>::PushBack(char const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_char

// @f4 0x1422fa730  Scaleform/gfx/GFx_Stream.cpp:580
namespace ns_Scaleform_GFx_Stream_ReadCxformRgb {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        class Cxform
        {
        public:
            enum { R, G, B, A };

            void Scaleform_Render_Cxform_Normalize();

            float M[2][4];
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadCxformRgb(Render::Cxform* pcxform);
            void ReadCxformRgba(Render::Cxform* pcxform);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF CXFORM record (no alpha): optional 8.8 multiply terms and optional add terms, then normalizes the add row.
// src: PC_PDB_2019 0x1422fa730
void Scaleform::GFx::Stream::ReadCxformRgb(Render::Cxform* pcxform)
{
    Align();
    int hasAdd = ReadUInt1();
    int hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);
    if (hasMult)
    {
        pcxform->M[0][Render::Cxform::R] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::G] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::B] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::A] = 1.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd)
    {
        pcxform->M[1][Render::Cxform::R] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::G] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::B] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::A] = 1.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[1][i] = 0.0f;
    }
    pcxform->Scaleform_Render_Cxform_Normalize();
}
}   // namespace ns_Scaleform_GFx_Stream_ReadCxformRgb

// @f4 0x1422fa8e0  Scaleform/gfx/GFx_Stream.cpp:994
namespace ns_Scaleform_GFx_StreamContext_ReadCxformRgb {
namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
};

void Scaleform_Render_Cxform_Normalize(Cxform* cxform);

}

namespace GFx {

struct StreamContext
{
    const unsigned char* pData;
    unsigned __int64 DataSize;
    unsigned __int64 CurByteIndex;
    unsigned CurBitIndex;

    unsigned ReadUInt(unsigned bitcount);

    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    int ReadSInt(unsigned bitcount)
    {
        int value = static_cast<int>(ReadUInt(bitcount));
        if (value & (1 << (bitcount - 1)))
            value |= -1 << bitcount;
        return value;
    }

    bool ReadUInt1()
    {
        unsigned value = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
        ++CurBitIndex;
        if (CurBitIndex >= 8)
        {
            CurBitIndex = 0;
            ++CurByteIndex;
        }
        return value != 0;
    }

    void ReadCxformRgb(Render::Cxform* pcxform);
};

// src: PC_PDB_2019 0x1422fa8e0
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Stream.cpp, StreamContext::ReadCxformRgb
void StreamContext::ReadCxformRgb(Render::Cxform* pcxform)
{
    Align();
    unsigned hasAdd = ReadUInt1();
    unsigned hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);

    if (hasMult)
    {
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = 1.0f;
    }
    else
    {
        for (unsigned i = 0; i < 4; ++i)
            pcxform->M[0][i] = 1.0f;
    }

    if (hasAdd)
    {
        pcxform->M[1][0] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][1] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][2] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][3] = 1.0f;
    }
    else
    {
        for (unsigned i = 0; i < 4; ++i)
            pcxform->M[1][i] = 0.0f;
    }

    Render::Scaleform_Render_Cxform_Normalize(pcxform);
}

}
}
}   // namespace ns_Scaleform_GFx_StreamContext_ReadCxformRgb

// @f4 0x1422faaa0  Scaleform/gfx/GFx_Stream.cpp:614
namespace ns_Scaleform_GFx_Stream_ReadCxformRgba {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        class Cxform
        {
        public:
            enum { R, G, B, A };

            void Scaleform_Render_Cxform_Normalize();

            float M[2][4];
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadCxformRgb(Render::Cxform* pcxform);
            void ReadCxformRgba(Render::Cxform* pcxform);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF CXFORMWITHALPHA record: optional 8.8 multiply terms and optional add terms, then normalizes the add row.
// src: PC_PDB_2019 0x1422faaa0
void Scaleform::GFx::Stream::ReadCxformRgba(Render::Cxform* pcxform)
{
    Align();
    int hasAdd = ReadUInt1();
    int hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);
    if (hasMult)
    {
        pcxform->M[0][Render::Cxform::R] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::G] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::B] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::A] = float(ReadSInt(nbits)) / 256.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd)
    {
        pcxform->M[1][Render::Cxform::R] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::G] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::B] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::A] = float(ReadSInt(nbits));
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[1][i] = 0.0f;
    }
    pcxform->Scaleform_Render_Cxform_Normalize();
}
}   // namespace ns_Scaleform_GFx_Stream_ReadCxformRgba

// @f4 0x1422fac90  Scaleform/gfx/GFx_Stream.cpp:1028
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_StreamContext_ReadCxformRgba {
// src: PC_PDB_2019 0x1422fac90
// Scaleform::GFx::StreamContext::ReadCxformRgba
// Reads a bit-packed color transform (RGBA) from the context and normalizes it.

#define SF_INLINE __forceinline

extern "C" void Scaleform_Render_Cxform_Normalize(void* pcxform);   // Scaleform::Render::Cxform::Normalize

namespace Scaleform {

namespace Render {

class Cxform
{
public:
    float M[2][4];   // [multiply, add][RGBA]
};

} // namespace Render

namespace GFx {

typedef unsigned char      UByte;
typedef unsigned long long UPInt;
typedef unsigned           UInt32;
typedef int                SInt32;

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    unsigned    ReadUInt(unsigned bitcount);
    int         ReadSInt(unsigned bitcount);
    bool        ReadUInt1();
    void        Align();
    void        ReadCxformRgba(Render::Cxform* pcxform);
};

SF_INLINE void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

SF_INLINE bool StreamContext::ReadUInt1()
{
    unsigned v = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
    ++CurBitIndex;
    if (CurBitIndex >= 8)
    {
        CurBitIndex = 0;
        ++CurByteIndex;
    }
    return v != 0;
}

SF_INLINE int StreamContext::ReadSInt(unsigned bitcount)
{
    SInt32 value = (SInt32) ReadUInt(bitcount);

    if (value & (1 << (bitcount - 1)))
    {
        value |= -1 << bitcount;
    }

    return value;
}

void StreamContext::ReadCxformRgba(Render::Cxform* pcxform)
{
    Align();

    unsigned hasAdd = ReadUInt1();
    unsigned hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);

    if (hasMult)
    {
        // The divisor value must be 256,
        // since multiply factor 1.0 has value 0x100, not 0xFF
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = ReadSInt(nbits) / 256.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++) { pcxform->M[0][i] = 1.0f; }
    }
    if (hasAdd)
    {
        pcxform->M[1][0] = (float) ReadSInt(nbits);
        pcxform->M[1][1] = (float) ReadSInt(nbits);
        pcxform->M[1][2] = (float) ReadSInt(nbits);
        pcxform->M[1][3] = (float) ReadSInt(nbits);
    }
    else
    {
        for (int i = 0; i < 4; i++) { pcxform->M[1][i] = 0.0f; }
    }
    Scaleform_Render_Cxform_Normalize(pcxform);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_StreamContext_ReadCxformRgba
#pragma pop_macro("SF_INLINE")

// @f4 0x1422fae90  Scaleform/gfx/GFx_Stream.cpp:717
namespace ns_Scaleform_GFx_Stream_ReadDouble {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UInt64;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            double ReadDouble();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 64-bit double at the byte-aligned position.
// src: PC_PDB_2019 0x1422fae90
double Scaleform::GFx::Stream::ReadDouble()
{
    UnusedBits = 0;
    EnsureBufferSize(8);
    union
    {
        UInt64 I;
        double D;
    } u;
    u.I = UInt64(pBuffer[Pos++]);
    u.I |= UInt64(pBuffer[Pos++]) << 8;
    u.I |= UInt64(pBuffer[Pos++]) << 16;
    u.I |= UInt64(pBuffer[Pos++]) << 24;
    u.I |= UInt64(pBuffer[Pos++]) << 32;
    u.I |= UInt64(pBuffer[Pos++]) << 40;
    u.I |= UInt64(pBuffer[Pos++]) << 48;
    u.I |= UInt64(pBuffer[Pos++]) << 56;
    return u.D;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadDouble

// @f4 0x1422faf60  Scaleform/gfx/GFx_Stream.cpp:552
namespace ns_Scaleform_GFx_Stream_ReadMatrix {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadMatrix(Render::Matrix2x4<float>* pm);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// 1.0f / 65536.0f (16.16 fixed point)
extern const float real_37800000;

// Reads a SWF MATRIX record: optional 16.16 scale, optional 16.16 rotate/skew, then the translation in twips.
// src: PC_PDB_2019 0x1422faf60
void Scaleform::GFx::Stream::ReadMatrix(Render::Matrix2x4<float>* pm)
{
    Align();
    pm->SetIdentity();

    int hasScale = ReadUInt1();
    const float fixedToFloat = real_37800000;
    if (hasScale)
    {
        unsigned scaleNbits = ReadUInt(5);
        pm->Sx() = float(ReadSInt(scaleNbits)) * fixedToFloat;
        pm->Sy() = float(ReadSInt(scaleNbits)) * fixedToFloat;
    }

    int hasRotate = ReadUInt1();
    if (hasRotate)
    {
        unsigned rotateNbits = ReadUInt(5);
        pm->Shy() = float(ReadSInt(rotateNbits)) * fixedToFloat;
        pm->Shx() = float(ReadSInt(rotateNbits)) * fixedToFloat;
    }

    int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->Tx() = float(ReadSInt(translateNbits));
        pm->Ty() = float(ReadSInt(translateNbits));
    }
}
}   // namespace ns_Scaleform_GFx_Stream_ReadMatrix

// @f4 0x1422fb110  Scaleform/gfx/GFx_Stream.cpp:966
namespace ns_Scaleform_GFx_StreamContext_ReadMatrix {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Stream.cpp, StreamContext::ReadMatrix
// src: PC_PDB_2019 0x1422fb110

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

template<class T> class Matrix2x4 {
public:
    T M[2][4];

    T& Sx()  { return M[0][0]; }
    T& Shx() { return M[0][1]; }
    T& Tx()  { return M[0][3]; }
    T& Shy() { return M[1][0]; }
    T& Sy()  { return M[1][1]; }
    T& Ty()  { return M[1][3]; }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

struct StreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    unsigned     CurBitIndex;

    unsigned ReadUInt(unsigned bitcount);
    int      ReadSInt(unsigned bitcount);
    bool     ReadUInt1();
    void     ReadMatrix(Render::Matrix2F* pm);
    void     Align();
};

inline void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

inline int StreamContext::ReadSInt(unsigned bitcount)
{
    int value = (int)ReadUInt(bitcount);

    if (value & (1 << (bitcount - 1)))
    {
        value |= -1 << bitcount;
    }

    return value;
}

inline bool StreamContext::ReadUInt1()
{
    unsigned v = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
    ++CurBitIndex;
    if (CurBitIndex >= 8)
    {
        CurBitIndex = 0;
        ++CurByteIndex;
    }
    return v != 0;
}

void StreamContext::ReadMatrix(Render::Matrix2F* pm)
{
    Align();
    pm->SetIdentity();

    int hasScale = ReadUInt1();
    if (hasScale)
    {
        unsigned ScaleNbits = ReadUInt(5);
        pm->Sx() = ReadSInt(ScaleNbits) / 65536.0f;
        pm->Sy() = ReadSInt(ScaleNbits) / 65536.0f;
    }
    int hasRotate = ReadUInt1();
    if (hasRotate)
    {
        unsigned rotateNbits = ReadUInt(5);
        pm->Shy() = ReadSInt(rotateNbits) / 65536.0f;
        pm->Shx() = ReadSInt(rotateNbits) / 65536.0f;
    }

    int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->Tx() = (float)ReadSInt(translateNbits);
        pm->Ty() = (float)ReadSInt(translateNbits);
    }
}

}}
}   // namespace ns_Scaleform_GFx_StreamContext_ReadMatrix

// @f4 0x1422fb350  Scaleform/gfx/GFx_Stream.cpp:650
namespace ns_Scaleform_GFx_Stream_ReadRect {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF RECT record: a 5-bit field width, then xmin, xmax, ymin and ymax as signed fields of that width.
// src: PC_PDB_2019 0x1422fb350
void Scaleform::GFx::Stream::ReadRect(Render::Rect<float>* pr)
{
    Align();
    unsigned nbits = ReadUInt(5);
    pr->x1 = float(ReadSInt(nbits));
    pr->x2 = float(ReadSInt(nbits));
    pr->y1 = float(ReadSInt(nbits));
    pr->y2 = float(ReadSInt(nbits));
}
}   // namespace ns_Scaleform_GFx_Stream_ReadRect

// @f4 0x1422fb440  Scaleform/gfx/GFx_Stream.cpp:669
extern void Scaleform_GFx_Stream_PopulateBuffer(uint64_t, uint64_t);

void Scaleform_GFx_Stream_ReadRgb(int64_t self,uint8_t *pc)
{
  uint8_t value1;

  *(uint8_t *)(self + 0x29) = 0;
  if (*(int *)(self + 0x50) - *(int *)(self + 0x4c) < 1) {
    Scaleform_GFx_Stream_PopulateBuffer((uint64_t)(self), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(self + 0x4c) + *(int64_t *)(self + 0x60));
  *(uint32_t *)(self + 0x4c) = *(uint32_t *)(self + 0x4c) + 1;
  pc[2] = value1;
  *(uint8_t *)(self + 0x29) = 0;
  if (*(int *)(self + 0x50) - *(int *)(self + 0x4c) < 1) {
    Scaleform_GFx_Stream_PopulateBuffer((uint64_t)(self), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(self + 0x4c) + *(int64_t *)(self + 0x60));
  *(uint32_t *)(self + 0x4c) = *(uint32_t *)(self + 0x4c) + 1;
  pc[1] = value1;
  *(uint8_t *)(self + 0x29) = 0;
  if (*(int *)(self + 0x50) - *(int *)(self + 0x4c) < 1) {
    Scaleform_GFx_Stream_PopulateBuffer((uint64_t)(self), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(self + 0x4c) + *(int64_t *)(self + 0x60));
  *(uint32_t *)(self + 0x4c) = *(uint32_t *)(self + 0x4c) + 1;
  *pc = value1;
  pc[3] = 0xff;
  return;
}

// @f4 0x1422fb4f0  Scaleform/gfx/GFx_Stream.cpp:678
extern void Scaleform_GFx_Stream_PopulateBuffer(uint64_t, uint64_t);
extern void Scaleform_GFx_Stream_ReadRgb(void);

void Scaleform_GFx_Stream_ReadRgba(int64_t self,int64_t pc)
{
  uint8_t value1;

  Scaleform_GFx_Stream_ReadRgb();
  *(uint8_t *)(self + 0x29) = 0;
  if (*(int *)(self + 0x50) - *(int *)(self + 0x4c) < 1) {
    Scaleform_GFx_Stream_PopulateBuffer((uint64_t)(self), (uint64_t)(1));
  }
  value1 = *(uint8_t *)((uint64_t)*(uint32_t *)(self + 0x4c) + *(int64_t *)(self + 0x60));
  *(uint32_t *)(self + 0x4c) = *(uint32_t *)(self + 0x4c) + 1;
  *(uint8_t *)(pc + 3) = value1;
  return;
}

// @f4 0x1422fb540  Scaleform/gfx/GFx_Stream.h:325
namespace ns_Scaleform_GFx_Stream_ReadS32 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            long ReadS32();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian signed 32-bit value at the byte-aligned position.
// src: PC_PDB_2019 0x1422fb540
long Scaleform::GFx::Stream::ReadS32()
{
    UnusedBits = 0;
    EnsureBufferSize(4);
    UInt32 val = UInt32(pBuffer[Pos]) | (UInt32(pBuffer[Pos + 1]) << 8) | (UInt32(pBuffer[Pos + 2]) << 16) | (UInt32(pBuffer[Pos + 3]) << 24);
    Pos += 4;
    return long(val);
}
}   // namespace ns_Scaleform_GFx_Stream_ReadS32

// @f4 0x1422fb5b0  Scaleform/gfx/GFx_Stream.cpp:175
uint32_t Scaleform_GFx_Stream_ReadUInt();

uint32_t Scaleform_GFx_Stream_ReadSInt(uint32_t unused, uint32_t bit)
{
    uint32_t mask = Scaleform_GFx_Stream_ReadUInt();
    uint8_t index = (uint8_t)(bit - 1);
    if (mask & (1u << index))
        mask |= 0xFFFFFFFFu << bit;
    return mask;
}

// @f4 0x1422fb5e0  Scaleform/gfx/gfx_streamcontext.h:235
uint32_t Scaleform_GFx_StreamContext_ReadUInt();

uint32_t Scaleform_GFx_StreamContext_ReadSInt(uint32_t unused, uint32_t bit)
{
    uint32_t mask = Scaleform_GFx_StreamContext_ReadUInt();
    uint8_t index = (uint8_t)(bit - 1);
    if (mask & (1u << index))
        mask |= 0xFFFFFFFFu << bit;
    return mask;
}

// @f4 0x1422fb900  Scaleform/gfx/GFx_Stream.cpp:364
namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_MemoryHeap {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            char* ReadStringWithLength(MemoryHeap* pheap);

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a string preceded by its one-byte length into a new zero-terminated buffer from the given heap.
// src: PC_PDB_2019 0x1422fb900
char* Scaleform::GFx::Stream::ReadStringWithLength(MemoryHeap* pheap)
{
    int len = ReadU8();
    if (len <= 0)
        return 0;

    char* buffer = static_cast<char*>(pheap->Alloc(len + 1));
    int i;
    for (i = 0; i < len; i++)
        buffer[i] = ReadU8();
    buffer[i] = 0;
    return buffer;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_MemoryHeap

// @f4 0x1422fb9f0  Scaleform/gfx/GFx_Stream.cpp:308
namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_String {
extern void* Scaleform_GFx_Stream_ReadStringWithLength_StringReader_vftable;

namespace Scaleform
{
class String
{
public:
    struct InitStruct
    {
        void* vftable;
    };

    void Clear();
    void AssignString(const InitStruct& src, uint64_t size);

    uint64_t HeapTypeBits;
};

namespace GFx
{
class Stream
{
public:
    bool ReadStringWithLength(String* pstr);

private:
    bool PopulateBuffer(int size);

    inline uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer(1);
        }
        return pBuffer[Pos++];
    }

    inline void Align()
    {
        UnusedBits = 0;
    }

    uint64_t unk00[5];
    uint8_t CurrentByte;
    uint8_t UnusedBits;
    uint8_t unk2a[0x22];
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t FilePos;
    bool ResyncFile;
    uint8_t* pBuffer;
};

struct StreamStringReader : String::InitStruct
{
    Stream* pStream;

    StreamStringReader(Stream* s)
    {
        vftable = &Scaleform_GFx_Stream_ReadStringWithLength_StringReader_vftable;
        pStream = s;
    }
};

// src: PC_PDB_2019 0x1422fb9f0
bool Stream::ReadStringWithLength(String* pstr)
{
    int len = ReadU8();
    if (len <= 0)
    {
        pstr->Clear();
        return false;
    }
    StreamStringReader sreader(this);
    pstr->AssignString(sreader, len);
    return true;
}
}
}
}   // namespace ns_Scaleform_GFx_Stream_ReadStringWithLength_String

// @f4 0x1422fba80  Scaleform/gfx/GFx_Stream.cpp:382
namespace ns_Scaleform_GFx_Stream_ReadToBuffer {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class Stream;
}
}
namespace Scaleform {
namespace GFx {
class Stream {
public:
    int ReadToBuffer(unsigned char * pdestBuf, unsigned int sz);
};
}
}

uint8_t * memmove_2(uint8_t *, uint8_t *, uint64_t);

// src: PC_PDB_2019 0x1422fba80
int Scaleform::GFx::Stream::ReadToBuffer(unsigned char * pdestBuf, unsigned int sz)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint32_t v2;
    int v3;
    uint32_t v4;

    v4 = 0;
    if (*(int *)(self + 0x50) == 0) {
        v2 = (uint32_t)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x20)))(*(int64_t **)(self + 0x20)));
        self[0x58] = (uint8_t)0x0;
        *(uint32_t *)(self + 0x54) = v2;
    }
    v1 = *(uint32_t *)(self + 0x4c);
    if (v1 < *(uint32_t *)(self + 0x50)) {
        v4 = *(uint32_t *)(self + 0x50) - v1;
        if (sz < v4) {
            v4 = sz;
        }
        memmove_2(pdestBuf,(uint8_t *)((uint64_t)v1 + *(int64_t *)(self + 0x60)),(uint64_t)v4);
        *(uint32_t *)(self + 0x4c) = *(int *)(self + 0x4c) + v4;
        sz = sz - v4;
        pdestBuf = pdestBuf + v4;
    }
    if (*(uint32_t *)(self + 0x4c) >= *(uint32_t *)(self + 0x50)) {
        *(uint64_t *)(self + 0x4c) = 0;
    }
    if (sz != 0) {
        v3 = (int)((**(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x50)) (*(int64_t **)(self + 0x20),pdestBuf,sz));
        *(int *)(self + 0x54) = *(int *)(self + 0x54) + v3;
        v4 = v4 + v3;
        if (v3 < (int)sz) {
            memset(pdestBuf + v3,0,sz - v3);
        }
    }
    return v4;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadToBuffer

// @f4 0x1422fbb50  Scaleform/gfx/GFx_Stream.cpp:149
namespace ns_Scaleform_GFx_Stream_ReadUInt1 {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    unsigned ReadUInt1();

private:
    bool PopulateBuffer(int size);

    void Align() { UnusedBits = 0; }

    uint8_t ReadU8() {
        Align();
        if ((int)DataSize - (int)Pos < 1) {
            PopulateBuffer(1);
        }
        return pBuffer[Pos++];
    }

    uint8_t pad00[0x28];
    uint8_t CurrentByte;
    uint8_t UnusedBits;
    uint8_t pad2a[0x22];
    unsigned Pos;
    unsigned DataSize;
    uint8_t pad54[0xc];
    uint8_t* pBuffer;
};

// src: PC_PDB_2019 0x1422fbb50
unsigned Stream::ReadUInt1() {
    unsigned value;
    if (UnusedBits == 0) {
        CurrentByte = ReadU8();
        UnusedBits = 7;
        value = CurrentByte >> 7;
        CurrentByte &= 0x7f;
    } else {
        UnusedBits--;
        value = CurrentByte >> UnusedBits;
        CurrentByte &= (1 << UnusedBits) - 1;
    }
    return value;
}

}
}
}   // namespace ns_Scaleform_GFx_Stream_ReadUInt1

// @f4 0x1422fbc20  Scaleform/gfx/GFx_Stream.cpp:103
namespace ns_Scaleform_GFx_Stream_ReadUInt {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned ReadUInt(unsigned bitcount);

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads an unsigned value of the given number of bits, most significant bit first.
// src: PC_PDB_2019 0x1422fbc20
unsigned Scaleform::GFx::Stream::ReadUInt(unsigned bitcount)
{
    unsigned value = 0;
    int bitsNeeded = bitcount;
    while (bitsNeeded > 0)
    {
        if (UnusedBits)
        {
            if (bitsNeeded >= UnusedBits)
            {
                value |= (CurrentByte << (bitsNeeded - UnusedBits));
                bitsNeeded -= UnusedBits;
                UnusedBits = 0;
            }
            else
            {
                int remaining = int(UnusedBits - bitsNeeded);
                value |= CurrentByte >> remaining;
                CurrentByte &= ((1 << remaining) - 1);
                UnusedBits = UByte(remaining);
                bitsNeeded = 0;
            }
        }
        else
        {
            CurrentByte = ReadU8();
            UnusedBits = 8;
        }
    }
    return value;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadUInt

// @f4 0x1422fbd00  Scaleform/gfx/GFx_Stream.cpp:850
namespace ns_Scaleform_GFx_StreamContext_ReadUInt {
// src: PC_PDB_2019 0x1422fbd00

namespace Scaleform {
namespace GFx {

struct StreamContext
{
    const unsigned char* pData;
    unsigned __int64     DataSize;
    unsigned __int64     CurByteIndex;
    unsigned int         CurBitIndex;
    unsigned int ReadUInt(unsigned int bitcount);
};

} // namespace GFx
} // namespace Scaleform

extern const unsigned char bytesInBits[];

unsigned int Scaleform::GFx::StreamContext::ReadUInt(unsigned int bitcount)
{
    unsigned v;
    unsigned mask = ((1 << (8 - CurBitIndex)) - 1);
    unsigned rshift;
    unsigned lastBitIndex = CurBitIndex + bitcount;
    switch (bytesInBits[bitcount])
    {
    case 0: return 0;
    case 1: // 1 octet 1..8 bits
        if (lastBitIndex <= 8) // whole value fits in 1 bytes
        {
            v = pData[CurByteIndex] & mask;
            rshift = (8 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 2 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 8) |
                 unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        break;
    case 2: // 2 octets 9..16 bits
        if (lastBitIndex <= 16) // whole value fits in 2 bytes
        {
            v = ((unsigned(pData[CurByteIndex]) & mask) << 8) | unsigned(pData[CurByteIndex + 1]);
            ++CurByteIndex;
            rshift = (16 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 3 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        break;
    case 3: // 3 octets 17..24 bits
        if (lastBitIndex <= 24) // whole value fits in 3 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 16) |
                (unsigned(pData[CurByteIndex + 1]) << 8) |
                 unsigned(pData[CurByteIndex + 2]);
            CurByteIndex += 2;
            rshift = (24 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            // and init rshift accordingly
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        break;
    case 4: // 4 octets 25..32 bits
        if (lastBitIndex <= 32) // whole value fits in 4 bytes
        {
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 3;
            rshift = (32 - lastBitIndex);
        }
        else
        {
            // assemble a preliminary value using 4 bytes
            v = (unsigned(pData[CurByteIndex] & mask) << 24) |
                (unsigned(pData[CurByteIndex + 1]) << 16) |
                (unsigned(pData[CurByteIndex + 2]) << 8) |
                 unsigned(pData[CurByteIndex + 3]);
            CurByteIndex += 4;

            // need to read 5th byte and take "extraBits" bits from it
            unsigned extraBits = (lastBitIndex - 32);
            v <<= extraBits;
            v |= unsigned(pData[CurByteIndex]) >> (8 - extraBits);

            // value is already shifted correctly.
            // just modify CurBitIndex and return
            CurBitIndex = extraBits;
            return v;
        }
        break;
    default: v = 0; rshift = 0; // only up to 32-bits values supported
    }
    if (rshift)
    {
        v >>= rshift;
        CurBitIndex = 8 - rshift;
    }
    else
    {
        ++CurByteIndex;
        CurBitIndex = 0;
    }
    return v;
}
}   // namespace ns_Scaleform_GFx_StreamContext_ReadUInt

// @f4 0x1422fbf10  Scaleform/gfx/GFx_Stream.cpp:699
namespace ns_Scaleform_GFx_Stream_ReadVS32 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            long ReadVS32();

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a variable-length signed value: 7 bits per byte, low bits first, sign-extended from bit 6 of the last byte.
// src: PC_PDB_2019 0x1422fbf10
long Scaleform::GFx::Stream::ReadVS32()
{
    UInt32 result = 0;
    unsigned shift = 0;
    UByte b;
    do
    {
        b = ReadU8();
        result |= UInt32(b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && (b & 0x80));
    if (b & 0x40)
        return long(result) - (1L << shift);
    return long(result);
}
}   // namespace ns_Scaleform_GFx_Stream_ReadVS32

// @f4 0x1422fbfa0  Scaleform/gfx/GFx_Stream.cpp:685
namespace ns_Scaleform_GFx_Stream_ReadVU32 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            unsigned long ReadVU32();

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a variable-length unsigned value: 7 bits per byte, low bits first, while the top bit is set.
// src: PC_PDB_2019 0x1422fbfa0
unsigned long Scaleform::GFx::Stream::ReadVU32()
{
    UInt32 result = 0;
    unsigned shift = 0;
    UByte b;
    do
    {
        b = ReadU8();
        result |= UInt32(b & 0x7F) << shift;
        shift += 7;
    } while (shift < 32 && (b & 0x80));
    return result;
}
}   // namespace ns_Scaleform_GFx_Stream_ReadVU32

// @f4 0x1422fc020  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_char {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422fc020
template <>
void ArrayDataBase<char, AllocatorGH<char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (char*)Allocator::Realloc(Data, sizeof(char) * newCapacity);
        } else {
            Data = (char*)Allocator::Alloc(pheapAddr, sizeof(char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_char

// @f4 0x1422fc0c0  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_char(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_char(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_char(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1422fc120  Scaleform/gfx/GFx_Stream.cpp:426
namespace ns_Scaleform_GFx_Stream_SetPosition {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Stream
{
public:
    void SetPosition(int position);

    uint8_t unknown000[0x20];
    class File* source;
    uint8_t LTell[1];
    uint8_t flag029;
    uint8_t unknown02a[0x22];
    uint32_t field04c;
    uint32_t field050;
    uint32_t field054;
    uint8_t flag058;
};

class File
{
public:
    virtual uint32_t unknown000();
    virtual uint32_t GetFilePath();
    virtual uint32_t IsValid();
    virtual uint32_t IsWritable();
    virtual uint32_t Tell();
    virtual uint32_t LTell();
    virtual uint32_t GetLength();
    virtual uint32_t LGetLength();
    virtual uint32_t GetErrorCode();
    virtual uint32_t Write();
    virtual uint32_t Read();
    virtual uint32_t SkipBytes();
    virtual uint32_t BytesAvailable();
    virtual uint32_t Flush();
    virtual int32_t Seek(uint32_t position, uint8_t mode);
};

void Stream::SetPosition(int pos)
{
    flag029 = 0;
    uint32_t available = field054 - field050;
    if (pos < (int32_t)available || pos >= (int32_t)field054)
    {
        if (flag058 == 0 && field04c + available == (uint32_t)pos)
            return;
        int32_t result = source->Seek(pos, 0);
        if (result >= 0)
        {
            flag058 = 0;
            field054 = pos;
            field04c = 0;
            field050 = 0;
        }
        return;
    }
    field04c = field050 - field054 + pos;
}
}   // namespace ns_Scaleform_GFx_Stream_SetPosition

// @f4 0x1422fc1a0  Scaleform/gfx/GFx_Stream.cpp:91
namespace ns_Scaleform_GFx_Stream_ShutDown {
struct Stream;

struct Stream
{
    uint8_t pad0[0x8];
    void* pLog; // +0x8
    void* pParseControl; // +0x10
    uint8_t pad18[0x8];
    void* pInput; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    int ShutDown();
};

void Scaleform_RefCountImpl_Release(void*);
void Scaleform_String_Clear(void*);

int Stream::ShutDown()
{
    Scaleform_String_Clear(&m30);
    if (pInput != 0)
    {
        Scaleform_RefCountImpl_Release(pInput);
    }
    pInput = 0;
    pLog = 0;
    pParseControl = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_Stream_ShutDown

// @f4 0x1422fc1e0  Scaleform/gfx/GFx_Stream.cpp:274
namespace ns_Scaleform_GFx_Stream_SyncFileStream {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class File
{
public:
    virtual void unknown000();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual void Read();
    virtual void SkipBytes();
    virtual void BytesAvailable();
    virtual void Flush();
    virtual int Seek(uint32_t position, uint32_t flag);
};

struct Stream
{
    uint8_t unknown000[0x20];
    File* unknown020;
    uint8_t LTell[0x24];
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
    void SyncFileStream();
};

void Stream::SyncFileStream()
{
    File* file = unknown020;
    int result = file->Seek(unknown054 - unknown050 + unknown04c, 0);
    if (result != -1)
    {
        unknown04c = 0;
        unknown050 = 0;
        unknown054 = result;
    }
}
}   // namespace ns_Scaleform_GFx_Stream_SyncFileStream
