// Functions of shared/tesforms/world/BGSLightingTemplate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/IFormFactory.h"
#include "shared/NiColor.h"
#include "types/BGSGodRays.h"

// @f4 0x140378bb0  shared/tesforms/world/BGSLightingTemplate.cpp:27
namespace ns_BGSLightingTemplate_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void INTERIOR_DATA_ctor(void* self);
extern "C" void BGSDirectionalAmbientLightingColors_ctor(void* self);
extern "C" void* BGSLightingTemplate_vftable;

struct BGSLightingTemplate {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x95];
    uint64_t pGodRays;
    uint8_t unk_b8[0x8];
};

extern "C" BGSLightingTemplate* BGSLightingTemplate_ctor(BGSLightingTemplate* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSLightingTemplate_vftable;
    INTERIOR_DATA_ctor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BGSDirectionalAmbientLightingColors_ctor(reinterpret_cast<uint8_t*>(self) + 0xB8);
    self->cFormType = 0x70;
    self->pGodRays = 0;
    return self;
}
}   // namespace ns_BGSLightingTemplate_ctor

// @f4 0x140378c20  shared/tesforms/world/BGSLightingTemplate.cpp:41
void BGSLightingTemplate_InitializeData(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0xb0) = 0;
}

// @f4 0x140378c40  shared/tesforms/world/BGSLightingTemplate.cpp:124
namespace ns_BGSLightingTemplate_GetDataAmbient {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[32];
    int Data_iAmbient;
    int GetDataAmbient();
};

// Reads the value through argument 1.
int BGSLightingTemplate::GetDataAmbient() { return Data_iAmbient; }
}   // namespace ns_BGSLightingTemplate_GetDataAmbient

// @f4 0x140378c50  shared/tesforms/world/BGSLightingTemplate.cpp:133
namespace ns_BGSLightingTemplate_GetDataAmbientColor {
extern float real_3b808081;

struct BGSLightingTemplate
{
    char pad00[0x20];
    uint32_t Data_iAmbient;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataAmbientColor(BGSLightingTemplate* source, NiColor& acolColor)
{
    uint32_t color = source->Data_iAmbient;
    float scale = real_3b808081;
    uint16_t word = (uint16_t)color;
    acolColor.r = (float)(uint8_t)color * scale;
    acolColor.g = (float)(uint8_t)(word >> 8) * scale;
    acolColor.b = (float)(uint8_t)(color >> 16) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataAmbientColor

// @f4 0x140378cb0  shared/tesforms/world/BGSLightingTemplate.cpp:143
namespace ns_BGSLightingTemplate_SetDataAmbient {
// Stand-in for the owner class until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[32];
    int Data_iAmbient;
    void SetDataAmbient(unsigned int value);
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate::SetDataAmbient(unsigned int aiVal) { Data_iAmbient = aiVal; }
}   // namespace ns_BGSLightingTemplate_SetDataAmbient

// @f4 0x140378cc0  shared/tesforms/world/BGSLightingTemplate.cpp:152
namespace ns_BGSLightingTemplate_GetDataDirectional {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[36];
    int Data_iDirectional;
    int GetDataDirectional();
};

// Reads the value through argument 1.
int BGSLightingTemplate::GetDataDirectional() { return Data_iDirectional; }
}   // namespace ns_BGSLightingTemplate_GetDataDirectional

// @f4 0x140378cd0  shared/tesforms/world/BGSLightingTemplate.cpp:161
namespace ns_BGSLightingTemplate_GetDataDirectionalColor {
extern float real_3b808081;

struct BGSLightingTemplate
{
    char pad00[0x24];
    uint32_t Data_iDirectional;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataDirectionalColor(BGSLightingTemplate* source, NiColor& acolColor)
{
    uint32_t color = source->Data_iDirectional;
    float scale = real_3b808081;
    uint16_t low = (uint16_t)color;
    uint8_t g = (uint8_t)(low >> 8);
    uint8_t b = (uint8_t)(color >> 16);
    acolColor.r = (float)(uint8_t)color * scale;
    acolColor.g = (float)g * scale;
    acolColor.b = (float)b * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalColor

// @f4 0x140378d30  shared/tesforms/world/BGSLightingTemplate.cpp:171
namespace ns_BGSLightingTemplate_SetDataDirectional {
// Stand-in for the owner class until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[36];
    int Data_iDirectional;
    void SetDataDirectional(unsigned int value);
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate::SetDataDirectional(unsigned int aiVal) { Data_iDirectional = aiVal; }
}   // namespace ns_BGSLightingTemplate_SetDataDirectional

// @f4 0x140378d40  shared/tesforms/world/BGSLightingTemplate.cpp:179
namespace ns_BGSLightingTemplate_GetDataDirectionalXY {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[52];
    int Data_iDirectionalXY;
    int GetDataDirectionalXY();
};

// Reads the value through argument 1.
int BGSLightingTemplate::GetDataDirectionalXY() { return Data_iDirectionalXY; }
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalXY

// @f4 0x140378d50  shared/tesforms/world/BGSLightingTemplate.cpp:186
// Reasoned: an angle in degrees, clamped to 360.
struct BGSLightingTemplate_SetDataDirectionalXY_Object
{
    void BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees);

    uint8_t  unk00[0x34];
    uint32_t angle; // 0x34
};

void BGSLightingTemplate_SetDataDirectionalXY_Object::BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}

// @f4 0x140378d70  shared/tesforms/world/BGSLightingTemplate.cpp:194
uint32_t BGSLightingTemplate_GetDataDirectionalZ(const unsigned char* object)
{
    return *reinterpret_cast<const uint32_t*>(object + 0x38);
}

// @f4 0x140378d80  shared/tesforms/world/BGSLightingTemplate.cpp:201
namespace ns_BGSLightingTemplate_SetDataDirectionalZ {
// Reasoned: an angle in degrees, clamped to 360.
struct BGSLightingTemplate
{
    void BGSLightingTemplate_SetDataDirectionalZ(uint32_t degrees);

    uint8_t  unk00[0x38];
    uint32_t Data_iDirectionalZ; // 0x38
};

void BGSLightingTemplate::BGSLightingTemplate_SetDataDirectionalZ(uint32_t aiVal)
{
    Data_iDirectionalZ = aiVal > 360 ? 360 : aiVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataDirectionalZ

// @f4 0x140378da0  shared/tesforms/world/BGSLightingTemplate.cpp:208
// Stand-in for the object this getter reads.
struct RatioOwnerA0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

float BGSLightingTemplate_GetDataDirectionalFade(RatioOwnerA0* owner)
{
    return owner->ratio;
}

// @f4 0x140378db0  shared/tesforms/world/BGSLightingTemplate.cpp:215
namespace ns_BGSLightingTemplate_SetDataDirectionalFade {
// Stand-in for the object this setter writes.
struct BGSLightingTemplate
{
    uint64_t unk00; // 00
    uint64_t SourceFiles; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float Data_iDirectionalZ;    // 38
    float Data_fDirectionalFade;    // 3C
    void SetDataDirectionalFade(float ratio);
};

void BGSLightingTemplate::SetDataDirectionalFade(float afVal)
{
    Data_fDirectionalFade = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataDirectionalFade

// @f4 0x140378dc0  shared/tesforms/world/BGSLightingTemplate.cpp:224
namespace ns_BGSLightingTemplate_GetDataFogNear {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[40];
    int Data_iFogColorNear;
    int GetDataFogNear();
};

// Reads the value through argument 1.
int BGSLightingTemplate::GetDataFogNear() { return Data_iFogColorNear; }
}   // namespace ns_BGSLightingTemplate_GetDataFogNear

// @f4 0x140378dd0  shared/tesforms/world/BGSLightingTemplate.cpp:228
namespace ns_BGSLightingTemplate_GetDataFogFar {
// Stand-in for the pointed-to type until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[104];
    int Data_iFogColorFar;
    int GetDataFogFar();
};

// Reads the value through argument 1.
int BGSLightingTemplate::GetDataFogFar() { return Data_iFogColorFar; }
}   // namespace ns_BGSLightingTemplate_GetDataFogFar

// @f4 0x140378de0  shared/tesforms/world/BGSLightingTemplate.cpp:232
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned char pad80;
    unsigned char pad81;
    unsigned char pad82;
    unsigned char pad83;
    unsigned int unk84;
};

unsigned int BGSLightingTemplate_GetDataFogHighNear(C* self)
{
    return self->unk84;
}

// @f4 0x140378df0  shared/tesforms/world/BGSLightingTemplate.cpp:236
namespace ns_BGSLightingTemplate_GetDataFogHighFar {
struct BGSLightingTemplate {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    unsigned int Data_iFogColorHighFar;
    unsigned int GetDataFogHighFar();
};

unsigned int BGSLightingTemplate::GetDataFogHighFar()
{
    return Data_iFogColorHighFar;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHighFar

// @f4 0x140378e00  shared/tesforms/world/BGSLightingTemplate.cpp:245
namespace ns_BGSLightingTemplate_GetDataFogColorNear {
extern const float real_3b808081;


// src: PDB 1.10.155 (BGSLightingTemplate::Data) - packed RGB fog color at +0x28
struct BGSLightingTemplate
{
    char pad[0x28];
    unsigned int iFogColorNear;
    void GetDataFogColorNear(NiColor* acolColor);
};

// src: PDB 1.10.155 BGSLightingTemplate::GetDataFogColorNear
void BGSLightingTemplate::GetDataFogColorNear(NiColor* acolColor)
{
    unsigned int iFogColorNear = this->iFogColorNear;
    float scale = real_3b808081;
    acolColor->r = (float)(unsigned char)(iFogColorNear) * scale;
    acolColor->g = (float)(unsigned char)((unsigned short)iFogColorNear >> 8) * scale;
    acolColor->b = (float)(unsigned char)(iFogColorNear >> 16) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorNear

// @f4 0x140378e60  shared/tesforms/world/BGSLightingTemplate.cpp:264
namespace ns_BGSLightingTemplate_GetDataFogColorFar {
// Reciprocal of 255, used to normalise 8-bit colour channels.
extern float real_3b808081;

// An object holding a packed 24-bit colour at offset 0x68.
struct BGSLightingTemplate {
    char reserved[0x68];
    uint32_t Data_iFogColorFar;
    void GetDataFogColorFar(float* out) const;
};

// Expands the three packed colour channels into normalised floating-point
// components, writing the result to out.
void BGSLightingTemplate::GetDataFogColorFar(float* acolColor) const
{
    uint32_t packed = Data_iFogColorFar;
    float scale = real_3b808081;

    uint8_t red = uint8_t(packed);
    uint8_t green = uint8_t(uint16_t(packed) >> 8);
    uint8_t blue = uint8_t(packed >> 16);

    acolColor[0] = float(int(red)) * scale;
    acolColor[1] = float(int(green)) * scale;
    acolColor[2] = float(int(blue)) * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorFar

// @f4 0x140378ec0  shared/tesforms/world/BGSLightingTemplate.cpp:283
namespace ns_BGSLightingTemplate_GetDataFogColorHighNear {
extern float real_3b808081;

struct BGSLightingTemplate
{
    char pad00[0x84];
    uint32_t Data_iFogColorHighNear;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataFogColorHighNear(BGSLightingTemplate* source, NiColor& acolColor)
{
    uint32_t color = source->Data_iFogColorHighNear;
    float scale = real_3b808081;
    int r = (uint8_t)color;
    int g = (uint8_t)((uint16_t)color >> 8);
    int b = (uint8_t)(color >> 16);
    acolColor.r = (float)r * scale;
    acolColor.g = (float)g * scale;
    acolColor.b = (float)b * scale;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogColorHighNear

// @f4 0x140378f20  shared/tesforms/world/BGSLightingTemplate.cpp:302
void BGSLightingTemplate_GetDataFogColorHighFar(const void* self, float* out) {
    const uint32_t packed = static_cast<const uint32_t*>(self)[34];
    const float scale = 1.0f / 255.0f;

    out[0] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed))) * scale;
    out[1] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(static_cast<uint16_t>(packed) >> 8))) * scale;
    out[2] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed >> 16))) * scale;
}

// @f4 0x140378f80  shared/tesforms/world/BGSLightingTemplate.cpp:255
// Stand-in for the owner class until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[40];
    int Data_iFogColorNear;
    void SetDataFogNear(unsigned int value);
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate::SetDataFogNear(unsigned int value) { Data_iFogColorNear = value; }

// @f4 0x140378f90  shared/tesforms/world/BGSLightingTemplate.cpp:274
namespace ns_BGSLightingTemplate_SetDataFogFar {
// Stand-in for the owner class until include/ defines it.
struct BGSLightingTemplate {
    uint8_t unknown0[104];
    int Data_iFogColorFar;
    void SetDataFogFar(unsigned int value);
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate::SetDataFogFar(unsigned int aiVal) { Data_iFogColorFar = aiVal; }
}   // namespace ns_BGSLightingTemplate_SetDataFogFar

// @f4 0x140378fa0  shared/tesforms/world/BGSLightingTemplate.cpp:293
namespace ns_BGSLightingTemplate_SetDataFogHighNear {
struct BGSLightingTemplate {
    char m_pad[0x84];
    int Data_iFogColorHighNear;
    void SetDataFogHighNear(unsigned int v);
};

void BGSLightingTemplate::SetDataFogHighNear(unsigned int aiVal) { Data_iFogColorHighNear = aiVal; }
}   // namespace ns_BGSLightingTemplate_SetDataFogHighNear

// @f4 0x140378fb0  shared/tesforms/world/BGSLightingTemplate.cpp:312
namespace ns_BGSLightingTemplate_SetDataFogHighFar {
struct BGSLightingTemplate {
    char m_pad[0x88];
    int Data_iFogColorHighFar;
    void SetDataFogHighFar(unsigned int v);
};

void BGSLightingTemplate::SetDataFogHighFar(unsigned int aiVal) { Data_iFogColorHighFar = aiVal; }
}   // namespace ns_BGSLightingTemplate_SetDataFogHighFar

// @f4 0x140378fc0  shared/tesforms/world/BGSLightingTemplate.cpp:317
float BGSLightingTemplate_GetDataFogNearColorScale(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const float *>(bytes + 0x90);
}

// @f4 0x140378fd0  shared/tesforms/world/BGSLightingTemplate.cpp:321
float BGSLightingTemplate_GetDataFogFarColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x94);
}

// @f4 0x140378fe0  shared/tesforms/world/BGSLightingTemplate.cpp:325
float BGSLightingTemplate_GetDataFogHighNearColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x98);
}

// @f4 0x140378ff0  shared/tesforms/world/BGSLightingTemplate.cpp:329
float BGSLightingTemplate_GetDataFogHighFarColorScale(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}

// @f4 0x140379000  shared/tesforms/world/BGSLightingTemplate.cpp:333
void BGSLightingTemplate_SetDataFogNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x90) = value;
}

// @f4 0x140379010  shared/tesforms/world/BGSLightingTemplate.cpp:337
void BGSLightingTemplate_SetDataFogFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x94) = value;
}

// @f4 0x140379020  shared/tesforms/world/BGSLightingTemplate.cpp:341
void BGSLightingTemplate_SetDataFogHighNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x98) = value;
}

// @f4 0x140379030  shared/tesforms/world/BGSLightingTemplate.cpp:345
void BGSLightingTemplate_SetDataFogHighFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}

// @f4 0x140379040  shared/tesforms/world/BGSLightingTemplate.cpp:354
namespace ns_BGSLightingTemplate_GetDataFogNearPlane {
// Owner of a float at 0x2c; the class is not identified yet.
class TESFileArray;
class BGSLightingTemplate {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    int Data_iFogColorNear;
    float Data_fFogNear;

    float BGSLightingTemplate_GetDataFogNearPlane() const;
};

// Returns the float stored at 0x2c.
float BGSLightingTemplate::BGSLightingTemplate_GetDataFogNearPlane() const
{
    return Data_fFogNear;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogNearPlane

// @f4 0x140379050  shared/tesforms/world/BGSLightingTemplate.cpp:361
namespace ns_BGSLightingTemplate_SetDataFogNearPlane {
// Stand-in for the object whose length field this setter writes.
struct BGSLightingTemplate
{
    uint64_t unk00; // 00
    uint64_t SourceFiles; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t Data_iFogColorNear; // 28
    float Data_fFogNear;   // 2C
    void SetDataFogNearPlane(float length);
};

void BGSLightingTemplate::SetDataFogNearPlane(float afVal)
{
    Data_fFogNear = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogNearPlane

// @f4 0x140379060  shared/tesforms/world/BGSLightingTemplate.cpp:370
namespace ns_BGSLightingTemplate_GetDataFogFarPlane {
// Owner of a float at 0x30; the class is not identified yet.
class TESFileArray;
class BGSLightingTemplate {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float Data_fFogFar;

    float BGSLightingTemplate_GetDataFogFarPlane() const;
};

// Returns the float stored at 0x30.
float BGSLightingTemplate::BGSLightingTemplate_GetDataFogFarPlane() const
{
    return Data_fFogFar;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogFarPlane

// @f4 0x140379070  shared/tesforms/world/BGSLightingTemplate.cpp:377
namespace ns_BGSLightingTemplate_SetDataFogFarPlane {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float Data_fFogFar;
    void SetDataFogFarPlane(float value);
};

// src: reasoned - field accessor at offset 0x30
void BGSLightingTemplate::SetDataFogFarPlane(float afVal)
{
    Data_fFogFar = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogFarPlane

// @f4 0x140379080  shared/tesforms/world/BGSLightingTemplate.cpp:384
namespace ns_BGSLightingTemplate_GetDataFogHeightMid {
// Owner of a float at 0x7c; the class is not identified yet.
class TESFileArray;
class BGSLightingTemplate {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int Data_uiLightingTemplateInheritanceFlags;
    float Data_fFogHeightMid;

    float BGSLightingTemplate_GetDataFogHeightMid() const;
};

// Returns the float stored at 0x7c.
float BGSLightingTemplate::BGSLightingTemplate_GetDataFogHeightMid() const
{
    return Data_fFogHeightMid;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogHeightMid

// @f4 0x140379090  shared/tesforms/world/BGSLightingTemplate.cpp:391
namespace ns_BGSLightingTemplate_SetDataFogHeightMid {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float Data_fFogHeightMid;
    void SetDataFogHeightMid(float value);
};

// src: reasoned - field accessor at offset 0x7c
void BGSLightingTemplate::SetDataFogHeightMid(float afVal)
{
    Data_fFogHeightMid = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogHeightMid

// @f4 0x1403790a0  shared/tesforms/world/BGSLightingTemplate.cpp:398
float BGSLightingTemplate_GetDataFogHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x80);
}

// @f4 0x1403790b0  shared/tesforms/world/BGSLightingTemplate.cpp:405
void BGSLightingTemplate_SetDataFogHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x80) = value;
}

// @f4 0x1403790c0  shared/tesforms/world/BGSLightingTemplate.cpp:412
float BGSLightingTemplate_GetDataFogFarHeightMid(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}

// @f4 0x1403790d0  shared/tesforms/world/BGSLightingTemplate.cpp:419
void BGSLightingTemplate_SetDataFogFarHeightMid(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa0) = value;
}

// @f4 0x1403790e0  shared/tesforms/world/BGSLightingTemplate.cpp:426
float BGSLightingTemplate_GetDataFogFarHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}

// @f4 0x1403790f0  shared/tesforms/world/BGSLightingTemplate.cpp:433
void BGSLightingTemplate_SetDataFogFarHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa4) = value;
}

// @f4 0x140379100  shared/tesforms/world/BGSLightingTemplate.cpp:440
namespace ns_BGSLightingTemplate_GetDataFogPower {
// Owner of a float at 0x44; the class is not identified yet.
class TESFileArray;
class BGSLightingTemplate {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int Data_fClipDist;
    float Data_fFogPower;

    float BGSLightingTemplate_GetDataFogPower() const;
};

// Returns the float stored at 0x44.
float BGSLightingTemplate::BGSLightingTemplate_GetDataFogPower() const
{
    return Data_fFogPower;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogPower

// @f4 0x140379110  shared/tesforms/world/BGSLightingTemplate.cpp:447
namespace ns_BGSLightingTemplate_SetDataFogPower {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float Data_fFogPower;
    void SetDataFogPower(float value);
};

// src: reasoned - field accessor at offset 0x44
void BGSLightingTemplate::SetDataFogPower(float afVal)
{
    Data_fFogPower = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogPower

// @f4 0x140379120  shared/tesforms/world/BGSLightingTemplate.cpp:454
namespace ns_BGSLightingTemplate_GetDataFogClamp {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float Data_fFogClamp;
    float GetDataFogClamp();
};

// src: reasoned - field accessor at offset 0x6c
float BGSLightingTemplate::GetDataFogClamp()
{
    return Data_fFogClamp;
}
}   // namespace ns_BGSLightingTemplate_GetDataFogClamp

// @f4 0x140379130  shared/tesforms/world/BGSLightingTemplate.cpp:461
namespace ns_BGSLightingTemplate_SetDataFogClamp {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float Data_fFogClamp;
    void SetDataFogClamp(float value);
};

// src: reasoned - field accessor at offset 0x6c
void BGSLightingTemplate::SetDataFogClamp(float afVal)
{
    Data_fFogClamp = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataFogClamp

// @f4 0x140379140  shared/tesforms/world/BGSLightingTemplate.cpp:468
float BGSLightingTemplate_GetDataFogHighDensityScale(const void* lightingTemplate)
{
    const char* data = static_cast<const char*>(lightingTemplate);
    const float* fogHighDensityScale = reinterpret_cast<const float*>(data + 0x8C);
    return *fogHighDensityScale;
}

// @f4 0x140379150  shared/tesforms/world/BGSLightingTemplate.cpp:475
void BGSLightingTemplate_SetDataFogHighDensityScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x8c) = value;
}

// @f4 0x140379160  shared/tesforms/world/BGSLightingTemplate.cpp:484
namespace ns_BGSLightingTemplate_GetDataClipDist {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float Data_fClipDist;
    float GetDataClipDist();
};

// src: reasoned - field accessor at offset 0x40
float BGSLightingTemplate::GetDataClipDist()
{
    return Data_fClipDist;
}
}   // namespace ns_BGSLightingTemplate_GetDataClipDist

// @f4 0x140379170  shared/tesforms/world/BGSLightingTemplate.cpp:491
namespace ns_BGSLightingTemplate_SetDataClipDist {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float Data_fClipDist;
    void SetDataClipDist(float value);
};

// src: reasoned - field accessor at offset 0x40
void BGSLightingTemplate::SetDataClipDist(float afVal)
{
    Data_fClipDist = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataClipDist

// @f4 0x140379180  shared/tesforms/world/BGSLightingTemplate.cpp:511
namespace ns_BGSLightingTemplate_GetDataLightFadeStart {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float Data_fLightFadeStart;
    float GetDataLightFadeStart();
};

// src: reasoned - field accessor at offset 0x70
float BGSLightingTemplate::GetDataLightFadeStart()
{
    return Data_fLightFadeStart;
}
}   // namespace ns_BGSLightingTemplate_GetDataLightFadeStart

// @f4 0x140379190  shared/tesforms/world/BGSLightingTemplate.cpp:518
namespace ns_BGSLightingTemplate_SetDataLightFadeStart {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float Data_fLightFadeStart;
    void SetDataLightFadeStart(float value);
};

// src: reasoned - field accessor at offset 0x70
void BGSLightingTemplate::SetDataLightFadeStart(float afVal)
{
    Data_fLightFadeStart = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataLightFadeStart

// @f4 0x1403791a0  shared/tesforms/world/BGSLightingTemplate.cpp:525
namespace ns_BGSLightingTemplate_GetDataLightFadeEnd {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float Data_fLightFadeEnd;
    float GetDataLightFadeEnd();
};

// src: reasoned - field accessor at offset 0x74
float BGSLightingTemplate::GetDataLightFadeEnd()
{
    return Data_fLightFadeEnd;
}
}   // namespace ns_BGSLightingTemplate_GetDataLightFadeEnd

// @f4 0x1403791b0  shared/tesforms/world/BGSLightingTemplate.cpp:532
namespace ns_BGSLightingTemplate_SetDataLightFadeEnd {
struct BGSLightingTemplate {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float Data_fLightFadeEnd;
    void SetDataLightFadeEnd(float value);
};

// src: reasoned - field accessor at offset 0x74
void BGSLightingTemplate::SetDataLightFadeEnd(float afVal)
{
    Data_fLightFadeEnd = afVal;
}
}   // namespace ns_BGSLightingTemplate_SetDataLightFadeEnd

// @f4 0x1403791c0  shared/tesforms/world/BGSLightingTemplate.cpp:497
namespace ns_BGSLightingTemplate_GetDataDirectionalAmbientColor {
struct BGSLightingTemplate
{
    uint32_t BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t index) const;

    uint8_t unk00[0xB8];
    uint32_t values[1]; // 0xB8
};

// Returns the value at the index.
uint32_t BGSLightingTemplate::BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t aeAxis) const
{
    return values[aeAxis];
}
}   // namespace ns_BGSLightingTemplate_GetDataDirectionalAmbientColor

// @f4 0x1403791e0  shared/tesforms/world/BGSLightingTemplate.cpp:503
float BGSLightingTemplate_GetDataAmbientFresnel(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xd4);
}

// @f4 0x1403794c0  shared/tesforms/world/BGSLightingTemplate.cpp:108
namespace ns_BGSLightingTemplate_InitItemImpl {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    char pad14[0xB0 - 0x14];
    union
    {
        uint32_t godRaysId;     // 0xB0
        BGSGodRays* godRays;
    };
    bool IsDeleted() const { return (flags >> 3) & 1; }
};


TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void TESForm_SetInitialized(void* self, bool flag);

class BGSLightingTemplate : public TESForm
{
public:
    void InitItemImpl();

};

void BGSLightingTemplate::InitItemImpl()
{
    if (!IsDeleted())
    {
        uint32_t tempint = godRaysId;
        if (tempint)
        {
            AddCompileIndex(tempint, GetFile(-1));
            godRays = dynamic_cast<BGSGodRays*>(TESForm_GetFormByNumericID(tempint));
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_BGSLightingTemplate_InitItemImpl

// @f4 0x1403795a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_ctor {
class BGSLightingTemplate;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(112, this);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_ctor

// @f4 0x140379610  shared/tesforms/world/TESObjectCELL.h:288
namespace ns_INTERIOR_DATA_ctor {
struct BGSDirectionalAmbientLightingColors
{
	char data[0x20];
};

#pragma pack(push, 1)
struct INTERIOR_DATA
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int iDirectionalZ;
	unsigned __int64 u1c;
	unsigned int fFogPower;
	BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;
	unsigned int iFogColorFar;
	unsigned __int64 u4c;
	unsigned int fLightFadeEnd;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned int iFogColorHighFar;
	unsigned int fFogHighDensityScale;
	unsigned int fFogNearColorScale;
	unsigned int fFogFarColorScale;
	unsigned int fFogHighNearColorScale;
	unsigned __int64 u7c;
	unsigned __int64 u84;
};
#pragma pack(pop)
void BGSDirectionalAmbientLightingColors_ctor(void* apThis);

INTERIOR_DATA* INTERIOR_DATA_ctor(INTERIOR_DATA* apThis)
{
	BGSDirectionalAmbientLightingColors_ctor(&apThis->DirectionalAmbientLightingColors);
	apThis->u1c = 0x3f800000;
	apThis->iDirectionalZ = 0;
	apThis->iFogColorFar = 0;
	apThis->fLightFadeEnd = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u84 = 0;
	apThis->iFogColorHighFar = 0;
	apThis->fFogPower = 0x3f800000;
	apThis->u4c = 0x3f800000;
	apThis->u58 = 0x79f;
	apThis->u60 = 0x461c4000;
	apThis->u7c = 0x3f800000;
	apThis->fFogHighDensityScale = 0x3f800000;
	apThis->fFogNearColorScale = 0x3f800000;
	apThis->fFogFarColorScale = 0x3f800000;
	apThis->fFogHighNearColorScale = 0x3f800000;
	return apThis;
}
}   // namespace ns_INTERIOR_DATA_ctor

// @f4 0x1403796a0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_dtor {
class BGSLightingTemplate;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(112);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_dtor

// @f4 0x140379700
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140379770
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSLightingTemplate
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403797e0
namespace ns_BGSLightingTemplate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSLightingTemplate, vtable slot 0 is its scalar deleting destructor)
class BGSLightingTemplate
{
public:
	virtual ~BGSLightingTemplate() { TESForm_dtor(this); }

	void* BGSLightingTemplate_scalar_deleting_dtor(unsigned int flags);
};

void* BGSLightingTemplate::BGSLightingTemplate_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSLightingTemplate::~BGSLightingTemplate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSLightingTemplate_scalar_deleting_dtor

// @f4 0x140379840  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_Create {
struct Result1;

struct Member20_Result1
{
	char data[0x90];
};

struct Memberb8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 ub0;
	Memberb8_Result1 kb8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSLightingTemplate_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void INTERIOR_DATA_ctor(void*);
void BGSDirectionalAmbientLightingColors_ctor(void*);

Result1* ConcreteFormFactory_BGSLightingTemplate_112_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0xd8, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = BGSLightingTemplate_vftable;
	INTERIOR_DATA_ctor(&r1->k20);
	BGSDirectionalAmbientLightingColors_ctor(&r1->kb8);
	r1->u1a = 0x70;
	r1->ub0 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_Create

// @f4 0x1403798d0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLightingTemplateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x70);
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormID

// @f4 0x1403798e0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSLightingTemplate_112_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSLightingTemplate_112_GetFormName

// @f4 0x1403798f0  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLightingTemplateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}

// @f4 0x140379900  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectName

// @f4 0x140379910  shared/formcomponents/TESForm.h:234
class LightingTemplateFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType() const;
};

// The factory's registered object type for BGSLightingTemplate.
unsigned int LightingTemplateFormFactory::ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_GetObjectType() const
{
    return 87;
}

// @f4 0x140379920  shared/misc/BGSDirectionalAmbientLightingColors.h:53
// Indexed read of a 32-bit element from a contiguous array; the index is signed.
int BGSDirectionalAmbientLightingColors_QColor(const int* elements, int index)
{
    return elements[index];
}

// @f4 0x140379930  shared/misc/BGSDirectionalAmbientLightingColors.h:56
namespace ns_BGSDirectionalAmbientLightingColors_QFresnel {
struct BGSDirectionalAmbientLightingColors {
    void* f000; void* f008; void* f010; int f018;
    float fFresnelPower;
    float QFresnel();
};

// src: reasoned - field accessor at offset 0x1c
float BGSDirectionalAmbientLightingColors::QFresnel()
{
    return fFresnelPower;
}
}   // namespace ns_BGSDirectionalAmbientLightingColors_QFresnel

// @f4 0x1429caca0  shared/tesforms/world/BGSLightingTemplate.cpp:20
extern void* sLightingTemplateFactory;
extern void* ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLightingTemplateFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLightingTemplateFactory()
{
	IFormFactory_RegisterFormFactory(0x70, &sLightingTemplateFactory);
	sLightingTemplateFactory = ConcreteObjectFormFactory_BGSLightingTemplate_112_87_7_vftable;
	atexit_atonexit(atexit_sLightingTemplateFactory);
}
