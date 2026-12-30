#include "f4_common.h"
#include <new>

extern "C" void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void* Alloc(size_t size, size_t align, void* pinfo) = 0;
};

class String
{
public:
    void* pData;
    String();
    void AppendString(const char* putf8str, __int64 utf8StrSz = -1);
    String& operator+=(const char* putf8str) { AppendString(putf8str); return *this; }
};

template <class T>
class Array
{
public:
    T* Data;
    size_t Size;
    size_t Policy;
};

class Formatter
{
public:
    virtual ~Formatter() {}
};

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        char* pStr;
        size_t Size;

        Sink(char* p, size_t sz) : Type(2), pStr(p), Size(sz) {}
    };

    struct MemoryPool
    {
        MemoryHeap* pHeap;
        uint8_t Buffer[0x200];
        uint8_t* pCur;
        size_t Avail;

        void* Alloc(size_t size, size_t align)
        {
            if (Avail >= size)
            {
                void* p = pCur;
                pCur = reinterpret_cast<uint8_t*>(
                    ((reinterpret_cast<uintptr_t>(pCur) + size - 1) & ~(align - 1)) + align);
                size_t used = static_cast<size_t>(pCur - Buffer);
                Avail = (used < sizeof(Buffer)) ? (sizeof(Buffer) - used) : 0;
                return p;
            }
            if (pHeap)
                return pHeap->Alloc(size, align, 0);
            return reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Alloc(size, align, 0);
        }
    };

    uint8_t pad08[1];
    uint8_t DataInd;
    uint8_t pad0A[0x1D6];
    MemoryPool Pool;
    uint8_t pad3F8[0x8];

    MsgFormat(const Sink& s);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);
    void FinishFormatD();

    template <typename T>
    void FormatD1(const T& v);

    template <typename T1>
    void FormatD(const T1& v1)
    {
        FormatD1(v1);
        FinishFormatD();
    }

    template <typename T1, typename T2>
    void FormatD(const T1& v1, const T2& v2)
    {
        FormatD1(v1);
        FormatD1(v2);
        FinishFormatD();
    }
};

class LongFormatter : public Formatter
{
public:
    uint8_t pad08[0x58];
    LongFormatter(MsgFormat& f, int v);
};

template <typename T>
struct FmtData
{
    static Formatter* MakeFormatter(MsgFormat& f, const T& v)
    {
        void* p = f.Pool.Alloc(sizeof(LongFormatter), 8);
        return p ? new (p) LongFormatter(f, v) : 0;
    }
};

template <typename T>
void MsgFormat::FormatD1(const T& v)
{
    while (NextFormatter())
        Bind(FmtData<T>::MakeFormatter(*this, v), true);
    ++DataInd;
}

template <typename T1>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1);
}

template <typename T1, typename T2>
void Format(const MsgFormat::Sink& s, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat f(s);
    f.Parse(fmt);
    f.FormatD(v1, v2);
}

namespace GFx
{
struct GlyphRange
{
    uint16_t start;
    uint16_t end;
};

// src: PC_PDB_2019 0x1423092c0
String BuildStringFromRanges(const Array<GlyphRange>& ranges)
{
    String ret;
    uint16_t start = 0;
    int count = 0;
    bool first = true;
    size_t i = 0;
    char buff[512];

    for (; i < ranges.Size; ++i)
    {
        if (i == 0)
        {
            start = ranges.Data[0].start;
            first = false;
        }
        else
        {
            if (ranges.Data[i].start > ranges.Data[i - 1].end + 1)
            {
                if (start == ranges.Data[i - 1].end)
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}", start);
                else
                    Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[i - 1].end);

                if (count != 0)
                    ret += ", ";
                ret += buff;

                if (++count > 4)
                {
                    first = true;
                    break;
                }

                start = ranges.Data[i].start;
                first = false;
            }
        }
    }

    if (!first)
    {
        Format(MsgFormat::Sink(buff, 512), "0x{0:x}-0x{1:x}", start, ranges.Data[ranges.Size - 1].end);
        if (count != 0)
            ret.AppendString(", ");
        ret.AppendString(buff);
    }

    if (i < ranges.Size)
        ret.AppendString(" (truncated)");

    return ret;
}
} // namespace GFx
} // namespace Scaleform
