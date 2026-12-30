#include "f4_common.h"

namespace Scaleform {

class RefCountNTSImplCore {
public:
    virtual ~RefCountNTSImplCore();
    int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore {
};

template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {
};

template <class Derived, int StatType>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType> {
};

template <class T, int Stat>
class ArrayUnsafeLH_POD {
public:
    T* Data;
    size_t Size;
};

template <class T, int Stat>
class ArrayUnsafePOD {
public:
    T* Data;
    size_t Size;
    size_t SizeAllocated;
};

namespace Render {

template <class T>
class RectData {
public:
    T x1, y1, x2, y2;

    RectData() {}
    RectData(T x1_, T y1_, T x2_, T y2_) : x1(x1_), y1(y1_), x2(x2_), y2(y2_) {}
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() {}
    Rect(T x1_, T y1_, T x2_, T y2_) : RectData<T>(x1_, y1_, x2_, y2_) {}

    const Rect<T>& operator=(const Rect<T>& r)
    {
        SetRect(r);
        return *this;
    }

    void SetRect(const Rect<T>& r)
    {
        SetRect(r.x1, r.y1, r.x2, r.y2);
    }

    void SetRect(T x1_, T y1_, T x2_, T y2_)
    {
        this->x1 = x1_;
        this->y1 = y1_;
        this->x2 = x2_;
        this->y2 = y2_;
    }
};

} // namespace Render

namespace GFx {

template <class T>
class PathDataDecoder {
public:
    const T& Data;
};

template <class T>
class GlyphPathIterator {
public:
    const T& Data;
    unsigned Pos;
    short Bounds[4];
    short Ax, Ay, Cx, Cy;
    unsigned NumEdges, EdgeIdx;
    int State;

    GlyphPathIterator(const T& data) : Data(data) {}
    void ReadBounds(unsigned pos);
};

template <class T>
class CompactedFont : public RefCountBaseNTS<CompactedFont<T>, 261> {
public:
    const PathDataDecoder<T> Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;
    ArrayUnsafePOD<char, 2> Name;
    unsigned int Flags;
    unsigned int NominalSize;
    float Ascent;
    float Descent;
    float Leading;

    Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;
};

inline uint32_t Step(const uint8_t* data, uint32_t pos)
{
    return data[pos];
}

inline uint16_t ReadUInt16(const uint8_t* data, uint32_t pos)
{
    return static_cast<uint16_t>(Step(data, pos) | (Step(data, pos + 1) << 8));
}

inline uint32_t ReadUInt32(const uint8_t* data, uint32_t pos)
{
    return static_cast<uint32_t>(Step(data, pos) | ((Step(data, pos + 1) | ((Step(data, pos + 2) | (Step(data, pos + 3) << 8)) << 8)) << 8));
}

typedef ArrayUnsafeLH_POD<unsigned char, 261> FontBytes;

// src: PC_PDB_2019 0x14230aad0
template <>
Render::Rect<float>& CompactedFont<FontBytes>::GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const
{
    const FontBytes& bytes = Decoder.Data;
    const unsigned char* data = bytes.Data;
    const unsigned int record = GlyphInfoTablePos + glyphIndex * 8;
    const unsigned int p = record + 4;
    GlyphPathIterator<FontBytes> it(bytes);
    const unsigned int pos = ReadUInt32(data, p);
    it.ReadBounds(pos);

    short left, top, right, bottom;
    if (it.Bounds[0] >= it.Bounds[2] || it.Bounds[1] >= it.Bounds[3]) {
        bottom = 0;
        top = 0;
        left = 0;
        right = static_cast<short>(ReadUInt16(data, record + 2));
    } else {
        left = it.Bounds[0];
        top = it.Bounds[1];
        right = it.Bounds[2];
        bottom = it.Bounds[3];
    }

    *prect = Render::Rect<float>(float(left), float(top), float(right), float(bottom));
    return *prect;
}

} // namespace GFx
} // namespace Scaleform
