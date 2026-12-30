// Functions of Scaleform/render/Render_Gradients in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include "shared/Matrix3x4.h"

// @f4 0x142366790  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Render_Gradients {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Render_Gradients(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Render_Gradients(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_ctor_Render_Gradients

// @f4 0x142366830  Scaleform/render/Render_Gradients.cpp:39
namespace ns_Scaleform_Render_GradientData_ctor {
extern "C" char Scaleform_RefCountImplCore_vftable;
extern "C" char Scaleform_Render_GradientData_vftable;

namespace Scaleform {
namespace Render {

struct GradientRecord;

enum GradientType {
    GRADIENT_Linear,
    GRADIENT_Radial
};

struct RefCountImplCore {
    void* volatile vtable;
    unsigned int refCount;
};

class GradientData : public RefCountImplCore {
public:
    GradientData(GradientType type, unsigned short recordCount, bool linearRgb);
    bool SetRecordCount(unsigned short recordCount, bool);

    bool LinearRGB;
    unsigned char Type;
    unsigned short RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    const GradientData* pMorphTo;
};

// src: PC_PDB_2019 0x142366830
GradientData::GradientData(GradientType type, unsigned short recordCount, bool linearRgb)
{
    this->vtable = &Scaleform_RefCountImplCore_vftable;
    this->vtable = &Scaleform_Render_GradientData_vftable;
    this->Type = static_cast<unsigned char>(type);
    this->RecordCount = 0;
    this->pRecords = nullptr;
    this->FocalRatio = 0.0f;
    this->pMorphTo = nullptr;
    this->refCount = 1;
    this->LinearRGB = linearRgb;
    this->SetRecordCount(recordCount, false);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientData_ctor

// @f4 0x142366960  Scaleform/render/Render_Gradients.cpp:264
namespace ns_Scaleform_Render_GradientRamp_ctor {
namespace Scaleform {
namespace Render {

union Color {
  unsigned Raw;
  struct {
    unsigned char Blue, Green, Red, Alpha;
  } Channels;
};

class GradientRecord {
public:
  unsigned char Ratio;
  Color ColorV;
};

class GradientRamp {
  unsigned char Ramp[1024];

public:
  GradientRamp(const GradientRecord *records, unsigned recordCount,
               float gamma);
};

struct RampColor {
  unsigned char red, green, blue, alpha;
};

struct LinearColor {
  unsigned short red, green, blue, alpha;

  static inline unsigned short linear(unsigned char channel, float gamma) {
    return (unsigned short)floorf(powf(channel / 255.0f, gamma) * 65535.0f +
                                  0.5f);
  }
  inline void set(const Color &color, float gamma) {
    unsigned short a = color.Channels.Alpha;
    red = linear(color.Channels.Red, gamma);
    green = linear(color.Channels.Green, gamma);
    blue = linear(color.Channels.Blue, gamma);
    alpha = (a << 8) | a;
  }
  static __forceinline int interpolate(unsigned short low, unsigned short high,
                                       int step, unsigned range,
                                       bool eightBit) {
    const int divisor = int(eightBit ? (range << 8) | range : range);
    return low + (high - low) * step / divisor;
  }
  static inline unsigned char encode(unsigned short channel,
                                     float inverseGamma) {
    return (unsigned char)floorf(
        powf(channel / 65535.0f, inverseGamma) * 255.0f + 0.5f);
  }
};

// src: PC_PDB_2019 0x142366960
GradientRamp::GradientRamp(const GradientRecord *records, unsigned recordCount,
                           float gamma) {
  GradientRecord fakeColor;
  if (!recordCount || !records) {
    fakeColor.Ratio = 0;
    fakeColor.ColorV.Raw = 0xff000000;
    recordCount = 1;
    records = &fakeColor;
  }
  RampColor c;
  c.red = records->ColorV.Channels.Red;
  c.green = records->ColorV.Channels.Green;
  c.blue = records->ColorV.Channels.Blue;
  c.alpha = records->ColorV.Channels.Alpha;
  if (recordCount > 1) {
    float inverseGamma = 1.0f / gamma;
    unsigned start = records->Ratio;
    unsigned end = 0;
    {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
      for (unsigned n = start; n; --n)
        *dst++ = c;
    }
    for (unsigned record = 1; record < recordCount; ++record) {
      const GradientRecord &from = records[record - 1];
      const GradientRecord &to = records[record];
      end = to.Ratio;
      if (end < start)
        end = start;
      LinearColor c1, c2;
      c1.set(from.ColorV, gamma);
      c2.set(to.ColorV, gamma);
      unsigned span = end - start;
      if (gamma == 1.0f) {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::interpolate(
              c1.red, c2.red, int(start - firstPixel + 1), span, true);
          c.green = LinearColor::interpolate(
              c1.green, c2.green, int(start - firstPixel + 1), span, true);
          c.blue = LinearColor::interpolate(
              c1.blue, c2.blue, int(start - firstPixel + 1), span, true);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      } else {
        for (unsigned firstPixel = start; start < end; ++start) {
          c.red = LinearColor::encode(
              LinearColor::interpolate(
                  c1.red, c2.red, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.green = LinearColor::encode(
              LinearColor::interpolate(
                  c1.green, c2.green, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.blue = LinearColor::encode(
              LinearColor::interpolate(
                  c1.blue, c2.blue, int(start - firstPixel + 1), span, false),
              inverseGamma);
          c.alpha = LinearColor::interpolate(
              c1.alpha, c2.alpha, int(start - firstPixel + 1), span, true);
          *reinterpret_cast<RampColor *>(&Ramp[start * 4]) = c;
        }
      }
      c.red = c2.red >> 8;
      c.green = c2.green >> 8;
      c.blue = c2.blue >> 8;
      c.alpha = c2.alpha >> 8;
    }
    if (end < 256) {
      RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[end * 4]);
      for (; end < 256; ++end)
        *dst++ = c;
    }
  } else {
    RampColor *dst = reinterpret_cast<RampColor *>(&Ramp[0]);
    for (unsigned n = 256; n; --n)
      *dst++ = c;
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientRamp_ctor

// @f4 0x142366f80  Scaleform/render/Render_Gradients.cpp:46
namespace ns_Scaleform_Render_GradientData_dtor {
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char Scaleform_Render_GradientData_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_GradientData_dtor(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_GradientData_vftable);
    if (!(value61 == 0)) {
        const uint64_t value281 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value281);
        reinterpret_cast<MemoryHeap*>(value281)->Invoke(value61);
    }
    return Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_GradientData_dtor

// @f4 0x142366fc0  Scaleform/render/Render_Gradients.cpp:430
namespace ns_Scaleform_Render_GradientImage_dtor {
struct GradientImage;

struct GradientImage
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 pManager;
	unsigned __int64 pData;
};

extern char Scaleform_Render_GradientImage_vftable[];
void Scaleform_Render_PrimitiveFillManager_removeGradient(unsigned __int64, GradientImage*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_Image_dtor(GradientImage*);

void Scaleform_Render_GradientImage_dtor(GradientImage* apThis)
{
	apThis->p0 = Scaleform_Render_GradientImage_vftable;
	unsigned __int64 u282 = apThis->pManager;
	if (u282)
	{
	Scaleform_Render_PrimitiveFillManager_removeGradient(u282, apThis);
	}
	unsigned __int64 u302 = apThis->pData;
	if (u302)
	{
	Scaleform_RefCountImpl_Release(u302);
	}
	Scaleform_Render_Image_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_GradientImage_dtor

// @f4 0x142367030  Scaleform/render/Render_Gradients.cpp:112
struct FilterStage
{
    uint8_t operation;
    uint32_t operand;

    bool Equals(const FilterStage& other) const
    {
        return operation == other.operation && operand == other.operand;
    }
};

struct FilterDescription
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t filterType;
    uint8_t mode;
    uint8_t quality;
    uint16_t stageCount;
    const FilterStage* stages;
    float strength;
};

bool Scaleform_Render_GradientData_operator_eq(const FilterDescription* filter, const FilterDescription* other)
{
    const uint16_t count = filter->stageCount;
    if (count != other->stageCount || filter->quality != other->quality ||
        filter->strength != other->strength || filter->mode != other->mode)
    {
        return false;
    }

    for (uint32_t index = 0; index < count; ++index)
    {
        if (!filter->stages[index].Equals(other->stages[index]))
        {
            return false;
        }
    }
    return true;
}

// @f4 0x1423670b0  Scaleform/render/Render_Gradients.h:51
namespace ns_Scaleform_Render_GradientRecord_operator_eq {
struct Object
{
    uint8_t unknown000;
    uint8_t unknown001[0x3];
    uint32_t unknown004;
};

bool Scaleform_Render_GradientRecord_operator_eq(const Object* first, const Object* other)
{
    if (first->unknown000 == other->unknown000 && first->unknown004 == other->unknown004)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_GradientRecord_operator_eq

// @f4 0x1423670d0  Scaleform/render/Render_Gradients.h:55
struct ActionKey {
    bool operator==(const ActionKey& other) const { return type == other.type && id == other.id; }
    bool operator!=(const ActionKey& other) const;

    uint8_t type;
    uint32_t id;
};

bool ActionKey::operator!=(const ActionKey& other) const {
    return !(*this == other);
}

// @f4 0x1423670f0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GradientData {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GradientData(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GradientData

// @f4 0x142367130
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_257 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_257(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_257

// @f4 0x142367170
namespace ns_Scaleform_Render_GradientData_scalar_deleting_dtor {
struct GradientData;
struct MemoryHeap;

struct GradientData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_GradientData_vftable[];
void Scaleform_RefCountImplCore_dtor(GradientData*);

GradientData* Scaleform_Render_GradientData_scalar_deleting_dtor(GradientData* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = Scaleform_Render_GradientData_vftable;
    if (value != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_GradientData_scalar_deleting_dtor

// @f4 0x1423671d0
namespace ns_Scaleform_Render_GradientImage_scalar_deleting_dtor {
struct GradientImage;
class MemoryHeap;

struct GradientImage
{
	char* p0;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(GradientImage*);
};

extern char Scaleform_Render_GradientImage_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_PrimitiveFillManager_removeGradient(unsigned __int64, GradientImage*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_Image_dtor(GradientImage*);

GradientImage* Scaleform_Render_GradientImage_scalar_deleting_dtor(GradientImage* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_GradientImage_vftable;
	unsigned __int64 u282 = apThis->u28;
	if (u282)
	{
	Scaleform_Render_PrimitiveFillManager_removeGradient(u282, apThis);
	}
	unsigned __int64 u302 = apThis->u30;
	if (u302)
	{
	Scaleform_RefCountImpl_Release(u302);
	}
	Scaleform_Render_Image_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_GradientImage_scalar_deleting_dtor

// @f4 0x142367250  Scaleform/render/Render_Gradients.cpp:140
namespace ns_Scaleform_Render_GradientData_CalcImageSize {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp, GradientData::CalcImageSize
// src: PC_PDB_2019 0x142367250

extern "C" float sqrtf(float);
extern "C" double fabs(double);
extern "C" int abs(int);
extern const unsigned Scaleform_Render_GradientData_ImageSizeTable[18];

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned short UInt16;

class Color
{
public:
    union {
        struct { UByte Blue, Green, Red, Alpha; };
        unsigned Raw;
    };
    UByte GetRed() const { return Red; }
    UByte GetGreen() const { return Green; }
    UByte GetBlue() const { return Blue; }
    UByte GetAlpha() const { return Alpha; }
};

class GradientRecord
{
public:
    UByte Ratio;
    Color ColorV;
};

enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};

class GradientData
{
    enum { DefaultImageSize = 64 };
public:
    UInt16 GetRecordCount() const { return RecordCount; }
    unsigned CalcImageSize() const;
private:
    char          pad[16];
    bool          LinearRGB;
    UByte         Type;
    UInt16        RecordCount;
    GradientRecord* pRecords;
    float         FocalRatio;
    const GradientData* pMorphTo;
    static unsigned const ImageSizeTable_unused[1];
};

unsigned GradientData::CalcImageSize() const
{
    unsigned i;
    float maxSlope = 0;
    for (i = 1; i < GetRecordCount(); ++i)
    {
        float slope;
        const GradientRecord& g1 = pRecords[i - 1];
        const GradientRecord& g2 = pRecords[i];
        float dx = (float)g2.Ratio - (float)g1.Ratio;
        if (dx > 0)
        {
            slope = abs((int)g1.ColorV.GetRed()   - (int)g2.ColorV.GetRed())   / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetGreen() - (int)g2.ColorV.GetGreen()) / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetBlue()  - (int)g2.ColorV.GetBlue())  / dx;
            if (slope > maxSlope) maxSlope = slope;
            slope = abs((int)g1.ColorV.GetAlpha() - (int)g2.ColorV.GetAlpha()) / dx;
            if (slope > maxSlope) maxSlope = slope;
        }
    }

    if (maxSlope == 0)
        return DefaultImageSize;

    if (LinearRGB)
        maxSlope *= 1.5f;

    if (Type == GradientFocalPoint)
    {
        float r = (float)fabs(FocalRatio);
        if (r > 0.5f)
            maxSlope /= 1.01f - r;
    }

    if (maxSlope < 0)
        maxSlope = 0;

    maxSlope = sqrtf((maxSlope + 0.18f) * 5);
    unsigned idx = (unsigned)maxSlope;

    if (idx >= sizeof(Scaleform_Render_GradientData_ImageSizeTable) / sizeof(unsigned))
        idx  = sizeof(Scaleform_Render_GradientData_ImageSizeTable) / sizeof(unsigned) - 1;

    return Scaleform_Render_GradientData_ImageSizeTable[idx];
}

}}
}   // namespace ns_Scaleform_Render_GradientData_CalcImageSize

// @f4 0x142367740  Scaleform/render/Render_Gradients.cpp:393
namespace ns_Scaleform_Render_FocalRadialGradient_Calculate {
// src: PC_PDB_2019 0x142367740
namespace Scaleform
{
namespace Render
{

struct FocalRadialGradient
{
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    float Calculate(float x, float y) const;
};

float FocalRadialGradient::Calculate(float x, float y) const
{
    float dx = x - FocusX;
    float dy = y - FocusY;
    float cross = FocusY * dx - FocusX * dy;
    float disc = Radius2 * (dx * dx + dy * dy) - cross * cross;
    return Multiplier * (sqrtf(fabs(disc)) + (FocusY * dy + FocusX * dx));
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_FocalRadialGradient_Calculate

// @f4 0x142367cf0  Scaleform/render/Render_Gradients.h:191
void* Scaleform_Render_GradientImage_GetAsImage(void* value)
{
    return value;
}

// @f4 0x142367d00  Scaleform/render/Render_Gradients.h:89
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float Scaleform_Render_GradientData_GetFocalRatio(Obj* self) { return self->m_value; }

// @f4 0x142367d10  Scaleform/render/Render_Gradients.h:160
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_GradientImage_GetFormat()
{
    return 0x1;
}

// @f4 0x142367d20  Scaleform/render/Render_Gradients.h:94
namespace ns_Scaleform_Render_GradientData_GetGradientType {
struct GradientData {
    void* f00;
    void* f08;
    unsigned char f10;
    unsigned char value11;
    unsigned char GetGradientType();
};

unsigned char GradientData::GetGradientType() {
    return value11;
}
}   // namespace ns_Scaleform_Render_GradientData_GetGradientType

// @f4 0x142367d30  Scaleform/render/Render_Gradients.cpp:94
namespace ns_Scaleform_Render_GradientData_GetHashValue {
// src: Scaleform GFx 4.3.28, Render/Render_Gradients.cpp, GradientData::GetHashValue
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern "C" void* memcpy(void* dst, const void* src, UPInt n);

struct ColorStub
{
    UInt32 Raw;
};

class GradientRecord
{
public:
    UByte Ratio;
    ColorStub ColorV;

    unsigned GetHashValue() const
    {
        return Ratio ^ (ColorV.Raw ^ (ColorV.Raw >> 16));
    }
};

enum GradientTypeStub { GradientLinearStub };

class RefCountBaseStub
{
public:
    virtual ~RefCountBaseStub();
    int RefCount;
};

class GradientData : public RefCountBaseStub
{
public:
    UByte Pad0[1];
    UByte Type;
    UInt16 RecordCount;
    GradientRecord* pRecords;
    float FocalRatio;
    bool LinearRGB;
    const GradientData* pMorphTo;

    UPInt GetHashValue(float morphRatio) const;
};

UPInt GradientData::GetHashValue(float morphRatio) const
{
    unsigned i;
    UPInt hashCode = Type;
    for (i = 0; i < RecordCount; i++)
    {
        hashCode ^= pRecords[i].GetHashValue();
    }
    if (pMorphTo)
    {
        UInt32 t;
        memcpy(&t, &morphRatio, 4);
        hashCode ^= (t & 0xFFFF) ^ (t >> 16);
    }
    return hashCode;
}
} // Scaleform
}   // namespace ns_Scaleform_Render_GradientData_GetHashValue

// @f4 0x142367d90  Scaleform/render/Render_Gradients.h:46
// A key of a byte and a 32-bit value.
struct ByteAndValueKey
{
	unsigned char m_byte;   // 00
	unsigned int m_value;   // 04

	unsigned int Scaleform_Render_GradientRecord_GetHashValue() const;
};

// Hash of the key: the value folded with its high half and the byte.
unsigned int ByteAndValueKey::Scaleform_Render_GradientRecord_GetHashValue() const
{
	return (m_value >> 16) ^ m_byte ^ m_value;
}

// @f4 0x142367da0  Scaleform/render/Render_Gradients.h:159
// Returns the fixed value 0x3; what the value means is not known yet.
int Scaleform_Render_GradientImage_GetImageType()
{
    return 0x3;
}

// @f4 0x142367db0  Scaleform/render/Render_Gradients.h:163
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_GradientImage_GetMipmapCount()
{
    return 0x1;
}

// @f4 0x142367dc0  Scaleform/render/Render_Gradients.cpp:209
void* Scaleform_Render_GradientRamp_GetRampBytes(void* value)
{
    return value;
}

// @f4 0x142367dd0  Scaleform/render/Render_Gradients.h:86
namespace ns_Scaleform_Render_GradientData_GetRecords {
struct GradientData {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
    void* GetRecords();
};

void* GradientData::GetRecords() {
    return value18;
}
}   // namespace ns_Scaleform_Render_GradientData_GetRecords

// @f4 0x142367de0  Scaleform/render/Render_Gradients.h:161
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword38To0And3CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[14];
    dest[1] = src[15];
    return dest;
}

// @f4 0x142367df0  Scaleform/render/Render_Gradients.cpp:538
namespace ns_Scaleform_Render_GradientImage_GetTexture {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720).
// src: PC_PDB_2019 0x142367df0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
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
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
    inline operator T* () const        { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
    TextureManager* pManager;
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    TextureManager* GetTextureManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
    void    initTexture_NoAddRef(Texture* ptexture);
};
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
class PrimitiveFillManager;
class GradientImage : public Image
{
public:
    virtual Texture*        GetTexture(TextureManager* pmanager);
private:
    PrimitiveFillManager*   pManager;
    Ptr<GradientData>       pData;
    ImageSize               Size;
};
}}
namespace Scaleform { namespace Render {
Texture* GradientImage::GetTexture(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetTextureManager() == pmanager)
    {
        return pTexture;
    }
    if (!pmanager)
        return 0;
    pTexture = 0;
    Texture* ptexture =
        pmanager->CreateTexture(GetFormat(),
                                1,
                                Size,
                                ImageUse_Wrap,
                                this);
    initTexture_NoAddRef(ptexture);
    return ptexture;
}
}}
}   // namespace ns_Scaleform_Render_GradientImage_GetTexture

// @f4 0x142367eb0  Scaleform/render/Render_Gradients.h:162
// Returns zero.
int Scaleform_Render_GradientImage_GetUse() { return 0; }

// @f4 0x142367ec0  Scaleform/render/Render_Gradients.cpp:365
namespace ns_Scaleform_Render_FocalRadialGradient_Init {
namespace Scaleform {
namespace Render {

class FocalRadialGradient {
public:
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;

    void Init(float r, float fx, float fy);
};

// src: PC_PDB_2019 0x142367ec0
void FocalRadialGradient::Init(float r, float fx, float fy) {
    Radius = r;
    FocusX = fx;
    FocusY = fy;
    Radius2 = r * r;

    float d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    if (d == 0.0f) {
        if (FocusX != 0.0f) {
            if (FocusX < 0.0f) {
                FocusX += 1.0f;
            } else {
                FocusX -= 1.0f;
            }
        }
        if (FocusY != 0.0f) {
            if (FocusY < 0.0f) {
                FocusY += 1.0f;
            } else {
                FocusY -= 1.0f;
            }
        }
        d = Radius2 - (FocusX * FocusX + FocusY * FocusY);
    }
    Multiplier = Radius / d;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_FocalRadialGradient_Init

// @f4 0x142367f90  Scaleform/render/Render_Gradients.h:41
namespace ns_Scaleform_Render_GradientRecord_LerpTo {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;

namespace Alg {
template <class T>
inline T Lerp(T a, T b, T f) { return (b - a) * f + a; }
}  // namespace Alg

namespace Render {

class Color {
public:
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}

    static Color Blend(Color c1, Color c2, float f);

    UInt32 Raw;
};

class GradientRecord {
public:
    GradientRecord() {}
    GradientRecord(UByte ratio, Color c) : Ratio(ratio), ColorV(c) {}

    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const;

    UByte Ratio;
    Color ColorV;
};

// src: PC_PDB_2019 0x142367f90
GradientRecord GradientRecord::LerpTo(const GradientRecord& r2, float ratio) const {
    return GradientRecord((UByte)Alg::Lerp<float>(Ratio, r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientRecord_LerpTo

// @f4 0x142368000  Scaleform/render/Render_Gradients.cpp:562
namespace ns_Scaleform_Render_LineToMatrix2D {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1.0f;
        this->M[0][1] = 0.0f;
        this->M[0][2] = 0.0f;
        this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f;
        this->M[1][1] = 1.0f;
        this->M[1][2] = 0.0f;
        this->M[1][3] = 0.0f;
    }

    Matrix2x4<T>& SetParlToParl(const T* src, const T* dst);
};

// src: PC_PDB_2019 0x142368000
Matrix2x4<float> LineToMatrix2D(float x1, float y1, float x2, float y2) {
    Matrix2x4<float> m;
    float dx = (x2 - x1) * 0.5f;
    float dy = (y2 - y1) * 0.5f;
    float parl[6];
    parl[0] = x1 - dy;
    parl[1] = y1 + dx;
    parl[2] = x1 + dy;
    parl[3] = y1 - dx;
    parl[4] = x2 + dy;
    parl[5] = y2 - dx;
    float dst[6] = { 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f };
    m.SetParlToParl(parl, dst);
    return m;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_LineToMatrix2D

// @f4 0x1423680f0  Scaleform/render/Render_Gradients.cpp:576
namespace ns_Scaleform_Render_ParlToMatrix2D {
struct Localm38;
struct Object;

struct Localm38
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

void Scaleform_Render_Matrix2x4_float_SetParlToParl(float, void*, void*);

Object* Scaleform_Render_ParlToMatrix2D(Object* apThis, float x1, float y1, float x2, float y2, float x3, float y3)
{
	Localm38 kLocalm38;
	kLocalm38.f18 = x1;
	kLocalm38.f24 = y2;
	apThis->u0 = 0x3f800000;
	apThis->u8 = 0;
	apThis->u10 = 0;
	kLocalm38.f2c = y3;
	kLocalm38.f1c = y1;
	kLocalm38.f20 = x2;
	apThis->u14 = 0x3f800000;
	apThis->u1c = 0;
	kLocalm38.u0 = 0;
	kLocalm38.f28 = x3;
	kLocalm38.u8 = 0x3f800000;
	kLocalm38.u10 = 0x3f800000;
	kLocalm38.u14 = 0x3f800000;
	Scaleform_Render_Matrix2x4_float_SetParlToParl(y3, &kLocalm38.f18, &kLocalm38);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ParlToMatrix2D

// @f4 0x142368190  Scaleform/render/Render_Gradients.cpp:80
namespace ns_Scaleform_Render_GradientData_SetLerp {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142368190

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline T       Lerp(T a, T b, T f)
    { return (b - a) * f + a; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
     static Color __stdcall Blend    (Color c1, Color c2, float factor);
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class GradientRecord
{
public:
    GradientRecord(UByte r, Color c) : Ratio(r), ColorV(c) {}
    UByte   Ratio;
    Color   ColorV;
    GradientRecord LerpTo(const GradientRecord& r2, float ratio) const
    {
        return GradientRecord((UByte)Alg::Lerp((float)Ratio, (float)r2.Ratio, ratio), Color::Blend(ColorV, r2.ColorV, ratio));
    }
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    bool            SetRecordCount(UInt16 count, bool tmpHeap=false);
    UInt16          GetRecordCount() const      { return RecordCount; }
    float           GetFocalRatio() const       { return FocalRatio; }
    GradientType    GetGradientType() const     { return (GradientType)Type; }
    void            SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio);
    const GradientRecord& At(unsigned index) const
    {
        return pRecords[index];
    }
private:
    bool                LinearRGB;
    UByte               Type;
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
};
}}
namespace Scaleform { namespace Render {
void GradientData::SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio)
{
    Type = (UByte)data1->GetGradientType();
    SetRecordCount(data1->GetRecordCount(), true);
    for(UInt16 i = 0; i < RecordCount; ++i)
        pRecords[i] = data1->At(i).LerpTo(data2->At(i), morphRatio);
    FocalRatio = Alg::Lerp(data1->GetFocalRatio(), data2->GetFocalRatio(), morphRatio);
}
}}
}   // namespace ns_Scaleform_Render_GradientData_SetLerp

// @f4 0x142368290  Scaleform/render/Render_Matrix2x4.h:1129
uint64_t Scaleform_Render_Matrix2x4_float_SetParlToParl(float, uint64_t, uint64_t);

uint64_t Scaleform_Render_Matrix2x4_float_SetParlToRect(uint64_t self, uint64_t parl, float x1, float y1, float x2, float y2)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
        float value4;
        float value5;
        float value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = x1;
    localState1.value3 = x2;
    localState1.value5 = x2;
    localState1.value6 = y2;
    localState1.value2 = y1;
    localState1.value4 = y1;
    const uint64_t callResult1 = Scaleform_Render_Matrix2x4_float_SetParlToParl(y2, parl, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x1423682d0  Scaleform/render/Render_Gradients.cpp:53
namespace ns_Scaleform_Render_GradientData_SetRecordCount {
class MemoryHeap
{
public:
    virtual void V00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void V09();
    virtual void* Alloc(unsigned __int64 size, const int* pAlignment);
    virtual void Realloc();
    virtual void Free(void* p);
    virtual void V13();
    virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
template <class T, int StatType>
class RefCountBase
{
public:
    virtual ~RefCountBase();

    volatile int RefCount;
    int pad0C;
};

namespace Render
{

struct GradientRecord
{
    uint8_t Byte0;
    uint8_t pad1[3];
    uint32_t Dword4;
};

class GradientData : public RefCountBase<GradientData, 257>
{
public:
    bool LinearRGB;               // 10
    uint8_t Type;                 // 11
    uint16_t RecordCount;         // 12
    uint32_t pad14;               // 14
    GradientRecord* pRecords;     // 18
    float FocalRatio;             // 20
    uint32_t pad24;               // 24
    const GradientData* pMorphTo; // 28

    bool SetRecordCount(unsigned short count, bool tmpHeap);
};

// src: PC_PDB_2019 0x1423682d0
bool GradientData::SetRecordCount(unsigned short count, bool tmpHeap)
{
    if (count == RecordCount)
        return true;

    GradientRecord* pNewRecords;
    if (tmpHeap)
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->Alloc((unsigned __int64)count << 3, 0);
    }
    else
    {
        pNewRecords = (GradientRecord*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, (unsigned __int64)count << 3, 0);
    }

    if (!pNewRecords)
        return false;

    if (pRecords)
    {
        unsigned short oldCount = RecordCount;
        unsigned short copyCount = (count < oldCount) ? count : oldCount;
        unsigned int copyCount32 = copyCount;
        if (copyCount32)
        {
            GradientRecord* pDst = pNewRecords;
            __int64 negBase = -(__int64)pNewRecords;
            unsigned __int64 n = copyCount32;
            do
            {
                GradientRecord* pSrc = (GradientRecord*)((__int64)pRecords + (__int64)pDst + negBase);
                pDst->Byte0 = pSrc->Byte0;
                pDst->Dword4 = pSrc->Dword4;
                ++pDst;
            }
            while (--n);
        }

        Scaleform_Memory_pGlobalHeap->Free(pRecords);
    }

    pRecords = pNewRecords;
    RecordCount = count;
    return true;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_GradientData_SetRecordCount

// @f4 0x1423683d0  Scaleform/render/Render_Gradients.cpp:221
extern "C" float powf_2(float base, float exponent);
extern "C" float floorf_2(float value);

static inline int64_t convertChannel(uint8_t value, float gamma)
{
    float normalized = (float)value / 255.0f;
    float corrected = powf_2(normalized, gamma) * 65535.0f + 0.5f;
    return (int64_t)floorf_2(corrected);
}

uint16_t* Scaleform_Render_GradientRamp_applyGammaDir_Color(uint16_t* dst, const uint8_t* src, float gamma)
{
    uint8_t first = src[2];
    uint16_t alpha = src[3];
    dst[0] = (uint16_t)convertChannel(first, gamma);
    dst[1] = (uint16_t)convertChannel(src[1], gamma);
    dst[2] = (uint16_t)convertChannel(src[0], gamma);
    dst[3] = (alpha << 8) | alpha;
    return dst;
}

// @f4 0x1423684d0  Scaleform/render/Render_Gradients.cpp:230
// The input scale.  src: reasoned name
extern "C" float real_437f0000;

// The output scale.  src: reasoned name
extern "C" float real_477fff00;

// The rounding offset.  src: reasoned name
extern "C" float real_3f000000;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long Scaleform_Render_GradientRamp_applyGammaDir_uchar(unsigned char a1, float gamma)
{
    float v = (float)a1 / real_437f0000;
    float p = powf(v, gamma);
    return (long long)floorf(p * real_477fff00 + real_3f000000);
}

// @f4 0x142368510  Scaleform/render/Render_Gradients.cpp:235
// The input scale.  src: reasoned name
extern "C" float real_437f0000;

// The output scale.  src: reasoned name
extern "C" float real_477fff00;

// The rounding offset.  src: reasoned name
extern "C" float real_3f000000;

// Raises the base to the exponent.  src: CRT
extern "C" float powf(float aBase, float aExponent);

// Rounds down.  src: CRT
extern "C" float floorf(float aValue);

// Scales the byte through the power curve.
// src: reasoned name
long long Scaleform_Render_GradientRamp_applyGammaInv(unsigned short a1, float gamma)
{
    float v = (float)a1 / real_477fff00;
    float p = powf(v, gamma);
    return (long long)floorf(p * real_437f0000 + real_3f000000);
}

// @f4 0x142368550  Scaleform/render/Render_Gradients.cpp:250
void Scaleform_Render_GradientRamp_blendColors(char *c,uint16_t *c1,uint16_t *c2,int ratio,uint32_t maxRatio)

{

  maxRatio = maxRatio | maxRatio << 8;

  *c = (char)((int)(((uint32_t)*c2 - (uint32_t)*c1) * ratio) / (int)maxRatio) +

             (char)*c1;

  c[1] = (char)((int)(((uint32_t)c2[1] - (uint32_t)c1[1]) * ratio) / (int)maxRatio) +

               (char)c1[1];

  c[2] = (char)((int)(((uint32_t)c2[2] - (uint32_t)c1[2]) * ratio) / (int)maxRatio) +

               (char)c1[2];

  c[3] = (char)((int)(((uint32_t)c2[3] - (uint32_t)c1[3]) * ratio) / (int)maxRatio) +

               (char)c1[3];

  return;

}

// @f4 0x142b317c0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
