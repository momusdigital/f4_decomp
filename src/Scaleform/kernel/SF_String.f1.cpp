// Functions of Scaleform/kernel/SF_String in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142123f80  Scaleform/kernel/SF_String.cpp:249
namespace ns_Scaleform_String_AppendChar {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, String::AppendChar
// src: PC_PDB_2019 0x142123f80

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(UPInt size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
    virtual void  Slot13() {}
    virtual void  Slot14() {}
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_UTF8Util_EncodeChar(char* pbuff, __int64* pindex, unsigned ch);

namespace Scaleform {


class StringDH;

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];

        enum { Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1) };
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    inline HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    inline void SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }


    DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt copySize1,
                             const char* pdata2, UPInt copySize2);
    MemoryHeap* GetHeap() const;
    void AppendChar(unsigned long ch);
};

extern String::DataDesc Scaleform_String_NullData;

inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
{
    String::DataDesc* pdesc;
    if (size == 0)
    {
        pdesc = &Scaleform_String_NullData;
        pdesc->AddRef();
        return pdesc;
    }
    pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
    pdesc->Data[size] = 0;
    pdesc->RefCount = 1;
    pdesc->Size = size | lengthIsSize;
    return pdesc;
}

inline String::DataDesc* String::AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                                         const char* pdata1, UPInt copySize1,
                                         const char* pdata2, UPInt copySize2)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata1, copySize1);
    memcpy(pdesc->Data + copySize1, pdata2, copySize2);
    return pdesc;
}

inline MemoryHeap* String::GetHeap() const
{
    MemoryHeap* pheap = 0;
    switch (GetHeapType())
    {
    case HT_Global:
        pheap = Scaleform_Memory_pGlobalHeap;
        break;
    case HT_Local:
        pheap = Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = *(MemoryHeap* const*)((const char*)this + 8);
        break;
    default:;
    }
    return pheap;
}

void String::AppendChar(unsigned long ch)
{
    DataDesc* pdata = GetData();
    UPInt     size = pdata->GetSize();
    char      buff[8];
    SPInt     encodeSize = 0;

    Scaleform_UTF8Util_EncodeChar(buff, &encodeSize, ch);

    SetData(AllocDataCopy2(GetHeap(), size + (UPInt)encodeSize, 0,
                           pdata->Data, size, buff, (UPInt)encodeSize));
    pdata->Release();
}

}
}   // namespace ns_Scaleform_String_AppendChar

// @f4 0x1421240c0  Scaleform/kernel/SF_String.cpp:940
extern uint64_t security_cookie;
extern void Scaleform_UTF8Util_EncodeChar(uint64_t, uint64_t, uint64_t);
extern void Scaleform_StringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_StringBuffer_AppendChar(int64_t *self,uint32_t ch)
{
  int64_t value1;
  uint8_t buffer48 [32];
  int64_t frame28;
  uint8_t buffer20 [8];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value1 = self[1];
  frame28 = 0;
  Scaleform_UTF8Util_EncodeChar((uint64_t)(buffer20), (uint64_t)(&frame28), (uint64_t)(ch));
  Scaleform_StringBuffer_Resize((uint64_t)(self), (uint64_t)(frame28 + value1));
  memcpy((void *)(*self + value1), (const void *)(buffer20), (size_t)(frame28));
  return;
}

// @f4 0x1421253e0  Scaleform/kernel/SF_String.cpp:520
namespace ns_Scaleform_String_InsertCharAt {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class String
    {
    public:
        struct DataDesc;

        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        String& Insert(const char* substr, UPInt posAt, SPInt len);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x1421253e0
Scaleform::UPInt Scaleform::String::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt index = 0;
    UTF8Util::EncodeChar(buf, &index, c);
    buf[(UPInt)index] = 0;
    Insert(buf, posAt, index);
    return (UPInt)index;
}
}   // namespace ns_Scaleform_String_InsertCharAt

// @f4 0x142125460  Scaleform/kernel/SF_String.cpp:1036
namespace ns_Scaleform_StringBuffer_InsertCharAt {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    class MemoryHeap;

    namespace UTF8Util
    {
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucs_character);
    }

    class StringBuffer
    {
    public:
        UPInt InsertCharAt(UInt32 c, UPInt posAt);
        void Insert(const char* substr, UPInt posAt, SPInt len);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Encodes the character as UTF-8 and inserts it at the given character position; returns its byte length.
// src: PC_PDB_2019 0x142125460
Scaleform::UPInt Scaleform::StringBuffer::InsertCharAt(UInt32 c, UPInt posAt)
{
    char buf[8];
    SPInt len = 0;
    UTF8Util::EncodeChar(buf, &len, c);
    buf[(UPInt)len] = 0;
    Insert(buf, posAt, len);
    return (UPInt)len;
}
}   // namespace ns_Scaleform_StringBuffer_InsertCharAt

// @f4 0x142125920  Scaleform/kernel/SF_String.cpp:463
namespace ns_Scaleform_String_ToLower {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

int SFtowlower(wchar_t charCode);

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, SPInt* pindex, uint32_t ucsCharacter);
}

class String {
public:
    struct DataDesc {
        UPInt Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        UPInt GetSize() const { return Size & 0x7fffffffffffffffull; }
    };

    String();
    String ToLower() const;
    void AppendString(const char* putf8str, SPInt utf8StrSz);

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~(UPInt)3); }

    DataDesc* pData;
};

}

extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform {

inline String::String() {
    pData = &Scaleform_String_NullData;
    Scaleform_String_NullData.AddRef();
}

// src: PC_PDB_2019 0x142125920
String String::ToLower() const {
    DataDesc* data = GetData();
    const char* psource = data->Data;
    const char* pend = psource + data->GetSize();
    String str;
    char buffer[512];
    SPInt bufferOffset = 0;
    while (psource < pend) {
        do {
            unsigned long c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, SFtowlower(static_cast<wchar_t>(c)));
        } while (psource < pend && bufferOffset < SPInt(sizeof(buffer) - 8));
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

}
}   // namespace ns_Scaleform_String_ToLower

// @f4 0x142125a10  Scaleform/kernel/SF_String.cpp:439
namespace ns_Scaleform_String_ToUpper {
namespace Scaleform {

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

} // namespace Scaleform

extern Scaleform::StringDataDesc Scaleform_String_NullData;

namespace Scaleform {

namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, int64_t* pindex, uint32_t ucsCharacter);
} // namespace UTF8Util

int32_t SFtowupper(wchar_t charCode);

class String {
public:
    typedef StringDataDesc DataDesc;

    union {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    String() {
        pData = &Scaleform_String_NullData;
        _InterlockedExchangeAdd(&Scaleform_String_NullData.RefCount, 1);
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uint64_t>(3));
    }

    void AppendString(const char* putf8str, int64_t sz);
    String ToUpper() const;
};

// src: PC_PDB_2019 0x142125a10
String String::ToUpper() const {
    DataDesc* pdata = GetData();
    const char* psource = pdata->Data;
    const char* pend = psource + (pdata->Size & 0x7fffffffffffffffULL);
    String str;
    int64_t bufferOffset = 0;
    char buffer[512];

    while (psource < pend) {
        do {
            uint32_t c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, static_cast<uint32_t>(SFtowupper(static_cast<wchar_t>(c))));
        } while (psource < pend && bufferOffset < 512 - 8);
        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_String_ToUpper
