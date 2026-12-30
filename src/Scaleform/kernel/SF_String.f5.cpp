// Functions of Scaleform/kernel/SF_String in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1421252f0  Scaleform/kernel/SF_String.cpp:1018
namespace ns_Scaleform_StringBuffer_Insert {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;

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
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    namespace UTF8Util
    {
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }

    class StringBuffer
    {
    public:
        void Reserve(UPInt _size)
        {
            if (_size >= BufferSize)
            {
                BufferSize = (_size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = static_cast<char*>(pHeap->Alloc(BufferSize));
                else
                    pData = static_cast<char*>(Scaleform_Memory_pGlobalHeap->Realloc(pData, BufferSize));
            }
        }

        void Insert(const char* substr, UPInt posAt, SPInt len);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Inserts len bytes (all of a zero-terminated string when negative) at the given character position.
// src: PC_PDB_2019 0x1421252f0
void Scaleform::StringBuffer::Insert(const char* substr, UPInt posAt, SPInt len)
{
    UPInt oldSize = Size;
    UPInt insertSize = (len < 0) ? strlen(substr) : (UPInt)len;
    UPInt byteIndex = LengthIsSize ? posAt : (UPInt)UTF8Util::GetByteIndex(posAt, pData, (SPInt)Size);

    Reserve(oldSize + insertSize);

    memmove(pData + byteIndex + insertSize, pData + byteIndex, oldSize - byteIndex + 1);
    memcpy(pData + byteIndex, substr, insertSize);
    LengthIsSize = false;
    Size = oldSize + insertSize;
    pData[Size] = 0;
}
}   // namespace ns_Scaleform_StringBuffer_Insert

// @f4 0x142125b00  Scaleform/kernel/SF_String.cpp:633
namespace ns_Scaleform_String_UnescapeSpecialHTML {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned int UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace Memory
    {
        inline MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    }

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
        void EncodeChar(char* pbuffer, SPInt* pindex, UInt32 ucsCharacter);
    }

    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap())
            : pData(0), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap)
        {
        }
        ~StringBuffer()
        {
            if (pData)
                Scaleform_Memory_pGlobalHeap->Free(pData);
        }

        UPInt GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void Reserve(UPInt size)
        {
            if (size >= BufferSize)
            {
                BufferSize = (size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = (char*)pHeap->Alloc(BufferSize);
                else
                    pData = (char*)Scaleform_Memory_pGlobalHeap->Realloc(pData, BufferSize);
            }
        }
        void Resize(UPInt size)
        {
            Reserve(size);
            LengthIsSize = false;
            Size = size;
            if (pData)
                pData[Size] = 0;
        }
        __forceinline void AppendChar(UInt32 ch)
        {
            char buff[8];
            UPInt origSize = GetSize();
            SPInt srcSize = 0;
            UTF8Util::EncodeChar(buff, &srcSize, ch);
            UPInt newSize = origSize + srcSize;
            Resize(newSize);
            memcpy(pData + origSize, buff, srcSize);
        }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1)
        {
            if (!putf8str || !utf8StrSz)
                return;
            if (utf8StrSz == -1)
                utf8StrSz = (SPInt)strlen(putf8str);
            UPInt origSize = GetSize();
            UPInt newSize = origSize + utf8StrSz;
            Resize(newSize);
            memcpy(pData + origSize, putf8str, utf8StrSz);
        }

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = Scaleform_Memory_pGlobalHeap;
                break;
            case HT_Local:
                heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        void operator=(const StringBuffer& src);
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

        static void UnescapeSpecialHTML(const char* psrc, UPInt length, String* punescapedStr);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc Scaleform_String_NullData;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            Scaleform_String_NullData.AddRef();
            return &Scaleform_String_NullData;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    inline String::DataDesc* String::AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize)
    {
        DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
        memcpy(pdesc->Data, pdata, copySize);
        return pdesc;
    }

    // same-unit sibling (SF_String.cpp), out of line at 0x142123870
    inline void String::operator=(const StringBuffer& src)
    {
        DataDesc* polddata = GetData();
        SetData(AllocDataCopy1(GetHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize()));
        polddata->Release();
    }

    // src: PC_PDB_2019 0x142125b00
    void String::UnescapeSpecialHTML(const char* psrc, UPInt length, String* punescapedStr)
    {
        const char* pend = psrc + length;
        StringBuffer buf;
        UInt32 ch;
        for (ch = UTF8Util::DecodeNextChar_Advance0(&psrc); psrc < pend; ch = UTF8Util::DecodeNextChar_Advance0(&psrc))
        {
            if (ch == '&')
            {
                if (strncmp(psrc, "quot;", 5) == 0)
                {
                    buf.AppendChar('\"');
                    psrc += 5;
                    break;
                }
                else if (strncmp(psrc, "apos;", 5) == 0)
                {
                    buf.AppendChar('\'');
                    psrc += 5;
                    break;
                }
                else if (strncmp(psrc, "amp;", 4) == 0)
                {
                    buf.AppendChar('&');
                    psrc += 4;
                    break;
                }
                else if (strncmp(psrc, "lt;", 3) == 0)
                {
                    buf.AppendChar('<');
                    psrc += 3;
                    break;
                }
                else if (strncmp(psrc, "gt;", 3) == 0)
                {
                    buf.AppendChar('>');
                    psrc += 3;
                    break;
                }
                else
                    buf.AppendChar(ch);
            }
            else
                buf.AppendChar(ch);
        }
        *punescapedStr = buf;
    }
}
}   // namespace ns_Scaleform_String_UnescapeSpecialHTML
