// Functions of gamebryo/corelibs/nianimation/NiColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "shared/NiAnimationKey.h"

// @f4 0x141c2d7e0  gamebryo/corelibs/nianimation/NiColorKey.cpp:128

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    bool operator==(const NiColorA& q) const
    {
        return r == q.r &&
               g == q.g &&
               b == q.b &&
               a == q.a;
    }
};

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_color;

protected:
    // src: PC_PDB_2019 0x141c2d7e0
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiColorKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiColorKey& colKey0 = (const NiColorKey&)key0;
    const NiColorKey& colKey1 = (const NiColorKey&)key1;

    return colKey0.m_color == colKey1.m_color;
}

// @f4 0x141c2d860  gamebryo/corelibs/nianimation/NiColorKey.cpp:42
struct KeyColor {
  float r, g, b, a;
  KeyColor() : r(0), g(0), b(0), a(0) {}
  KeyColor &operator=(const KeyColor &color) {
    r = color.r;
    g = color.g;
    b = color.b;
    a = color.a;
    return *this;
  }
};
struct ColorKey {
  float time;
  KeyColor value;
  const ColorKey *at(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const ColorKey *>(
        reinterpret_cast<const unsigned char *>(this) + index * stride);
  }
};
typedef void (*ColorInterpolation)(float, const ColorKey *, const ColorKey *,
                                   KeyColor &);
extern ColorInterpolation NiAnimationKey_ms_interps_18[];

KeyColor NiColorKey_GenInterp(float time, const ColorKey *keys, int type,
                       unsigned count, unsigned &lastIndex,
                       unsigned char stride) {
  if (count == 1 || time == -FLT_MAX)
    return keys->value;
  unsigned first = lastIndex;
  float firstTime = keys->at(first, stride)->time;
  if (time < firstTime) {
    first = 0;
    firstTime = keys->time;
  }
  float nextTime = 0.0f;
  unsigned next = first + 1;
  for (; next < count; ++next) {
    nextTime = keys->at(next, stride)->time;
    if (time <= nextTime)
      break;
    firstTime = nextTime;
    ++first;
  }
  if (next >= count)
    next = count - 1;
  ColorInterpolation interpolate = NiAnimationKey_ms_interps_18[type];
  float fraction = 1.0f;
  if (nextTime != firstTime)
    fraction = (time - firstTime) / (nextTime - firstTime);

  KeyColor result;
  interpolate(fraction, keys->at(first, stride), keys->at(next, stride),
              result);
  lastIndex = first;
  return result;
}

// @f4 0x141c2da80  gamebryo/corelibs/nianimation/NiColorKey.cpp:106
namespace ns_NiColorKey_GenInterpDefault {
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float m_fTime;
};

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA NiColorKey_ms_kDefault;

class NiColorKey : public NiAnimationKey
{
public:
    NiColorA m_Color;

    NiColorKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiColorKey*)((uint8_t*)this + uiIndex * ucKeySize);
    }

    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

protected:
    static NiColorA GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
};

// src: PC_PDB_2019 0x141c2da80
NiColorA NiColorKey::GenInterpDefault(float fTime, NiColorKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(0, ucSize)->m_Color;

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_Color;

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return NiColorKey_ms_kDefault;
}
}   // namespace ns_NiColorKey_GenInterpDefault
