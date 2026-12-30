// Functions of Scaleform/gfx/GFx_ASUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421aed80  Scaleform/gfx/GFx_ASUtils.cpp:749
namespace ns_Scaleform_GFx_NumberUtil_StringToInt {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASUtils.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on readDigit (GFx/GFx_ASUtils.cpp:953).
// Note: String::DataDesc / HeapType unions are from the library's Kernel/SF_String.h; Scaleform_Memory_pGlobalHeap = global heap pointer, GFxNaN_Bytes = GFxNaN_Bytes.
// src: PC_PDB_2019 0x1421aed80
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform {
class Memory
{
public:
    static void         __stdcall Free(void *p)                    { return ns_Scaleform_GFx_NumberUtil_StringToInt::Scaleform_Memory_pGlobalHeap->Free(p); }
};
}
namespace Scaleform {
namespace UTF8Util
{
    SPInt    __stdcall GetByteIndex(SPInt index, const char* putf8str, SPInt length = -1);
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free(this);
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }
    UPInt       GetLength() const;
    UInt32      GetCharAt(UPInt index) const;
};
}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
extern const Scaleform::UByte GFxNaN_Bytes[8];   // GFxNaN_Bytes, GFx_ASUtils.cpp
namespace Scaleform { namespace GFx {
namespace ASUtils {
inline bool IsWhiteSpace(UInt32 c)
{
    return (c == ' ' ||  c == '\n' || c == '\r' || c =='\t' || c == '\f' || c == '\v' ||
        (c >= 0x2000 && c <=0x200b) || c == 0x2028 || c == 0x2029 || c == 0x205f || c == 0x3000 );
}
inline UInt32 SkipWhiteSpace(const String& str)
{
    UInt32 start = 0;
    UInt32 len = (UInt32)str.GetLength();
    while (start < len)
    {
        UInt32 c = str.GetCharAt(start);
        if (IsWhiteSpace(c))
            ++start;
        else
            break;
    }
    return start;
}
}
namespace NumberUtil {
inline GFx::Double __cdecl NaN()               { Double v; memcpy(&v, ns_Scaleform_GFx_NumberUtil_StringToInt::GFxNaN_Bytes              , sizeof(v)); return v; }
__forceinline  SInt32 readDigit (char c)
{
    if (c >= '0' && c <= '9')
        return (c - '0');
    else if (c >= 'a' && c <= 'z')
        return (c - 'a' + 10);
    else if (c >= 'A' && c <= 'Z')
        return (c - 'A' + 10);
    else
        return -1;
}
GFx::Double __stdcall StringToInt( const char* str, unsigned long strLen, SInt32 radix, UInt32 *endIndex )
{
    SInt32      sign = 1;
    UInt32      &offset = *endIndex;
    offset = 0;
    bool stripPrefix = true;
    if (radix == 0)
    {
        radix = 10;
    }
    else if ((radix < 2) || (radix > 36))
    {
        return NaN();
    }
    else if (radix != 16)
    {
        stripPrefix = false;
    }
    offset = (UInt32)UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(str), str, strLen);
    if(offset == strLen)
        return 0;
    if (str[offset] == '-')
    {
        sign = -1;
        ++offset;
    }
    else if (str[offset] == '+')
        ++offset;
    if (stripPrefix && (strLen - offset > 1))
    {
        if (str[offset] == '0' && (str[offset+1] == 'x' ||  str[offset+1] == 'X'))
        {
            radix = 16;
            offset+=2;
            if (strLen == offset)
                return NaN();
        }
    }
    UInt32 start = offset;
    Double n = 0;
    SInt32 digit = 0;
    while (offset < strLen)
    {
        digit = readDigit(str[offset]);
        if (digit >= radix || digit < 0)
            break;
        n = n * radix + digit;
        ++offset;
    }
    if (offset == start)
        return NaN();
    if (n >= 0x20000000000000LL &&
        (radix == 2 || radix == 8 || radix == 16 ))
    {
        SInt32 p2 = 1;
        switch (radix)
        {
        case 8:
            p2 = 3;
            break;
        case 16:
            p2 = 4;
            break;
        }
        while(start < strLen && str[start] =='0')
            ++start;
        n = 0;
        UInt32 index;
        for (index = 0; start < strLen && index*p2 <= 52; index++)
        {
            digit = readDigit(str[start++]);
            if (digit >= radix || digit < 0)
            {
                digit = 0;
                break;
            }
            n = n * radix + digit;
        }
        if (index*p2 > 52)
        {
            bool round = false;
            bool b53 = 0;
            bool b54 = 0;
            UInt32 shift = 0;
            switch(radix)
            {
            case 16:
                b53 = digit & 0x1;
                if (start < strLen)
                    digit = readDigit(str[start]);
                else
                    digit = -1;
                if (digit != -1 && digit < radix)
                {
                    shift += p2;
                    b54 = (digit & 0x8) != 0;
                    round = (digit & 0x3) != 0;
                }
                else
                {
                    round = b53 != 0;
                }
                break;
            case 8:
                if (start < strLen)
                    digit = readDigit(str[start]);
                else
                    digit = -1;
                if (digit == -1 || digit >= radix)
                    digit = 0;
                shift += p2;
                b53 = (digit & 0x2) != 0;
                b54 = (digit & 0x1) != 0;
                break;
            case 2:
                b53 = (digit & 0x1) != 0;
                if (start < strLen)
                    digit = readDigit(str[start]);
                else
                    digit = -1;
                if (digit == -1 || digit >= radix)
                    digit = 0;
                shift += p2;
                b54 = (digit & 0x1) != 0;
                break;
            }
            while(++start < strLen)
            {
                digit = readDigit(str[start]);
                if (digit == -1 || digit >= radix) {
                    break;
                }
                round |= (digit != 0);
                shift += p2;
            }
            round = b54 && (b53 || round);
            n += (round ? 1.0 : 0.0);
            n *= (1 << shift);
        }
    }
    return n * sign;
}
}
}}
}   // namespace ns_Scaleform_GFx_NumberUtil_StringToInt
