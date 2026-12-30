// Functions of gamebryo/corelibs/nicollision/NiBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfb430  gamebryo/corelibs/nicollision/NiBox.cpp:23
namespace ns_NiBox_GetPoint {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt) { return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z); }

    float x;
    float y;
    float z;
};

class NiBox
{
public:
    void GetPoint(NiPoint3& result, float fP0, float fP1, float fP2) const;

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// The point at box coordinates (fP0, fP1, fP2) along the box axes from its center.
// src: PC_PDB_2019 0x141bfb430
void NiBox::GetPoint(NiPoint3& result, float fP0, float fP1, float fP2) const
{
    result = m_kCenter;
    result += fP0 * m_akAxis[0];
    result += fP1 * m_akAxis[1];
    result += fP2 * m_akAxis[2];
}
}   // namespace ns_NiBox_GetPoint

// @f4 0x141bfb570  gamebryo/corelibs/nicollision/NiBox.cpp:53
unsigned char NiBox_operator_eq();

bool NiBox_operator_ne()
{
    unsigned char result = NiBox_operator_eq();
    return result == 0;
}

// @f4 0x141bfbb10  gamebryo/corelibs/nicollision/NiBox.cpp:193
extern "C" void NiPoint3_LoadBinary(void* self, void* src);

struct Target {
    uint8_t unk00[0x30];
    uint64_t unk30;
};

struct Sub {
    void** vtable;
    uint64_t unk08;
};

extern "C" void NiBox_LoadBinary(Target* self, void* src)
{
    NiPoint3_LoadBinary(self, src);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xc;
    for (int i = 0; i < 3; ++i) {
        NiPoint3_LoadBinary(p, src);
        p += 0xc;
    }
    Sub* sub = *reinterpret_cast<Sub**>(reinterpret_cast<uint8_t*>(src) + 0x398);
    uint64_t result = reinterpret_cast<uint64_t (*)(Sub*, void*, uint32_t)>(sub->vtable[5])(sub, reinterpret_cast<uint8_t*>(self) + 0x30, 0xc);
    sub->unk08 += result;
}

// @f4 0x141bfbb90  gamebryo/corelibs/nicollision/NiBox.cpp:202
// src: FNV NiBox vector stream traversal; target write direction and underlying stream offset0x3a0.
struct Stream;struct Point{float x,y,z;void NiPoint3_SaveBinary(Stream*);};
struct BinaryStream{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* data,unsigned __int64 count){position+=Write(data,count);}};
struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;void* field398;BinaryStream* input;};
struct Box{Point first;Point axes[3];Point extra;void NiBox_SaveBinary(Stream*);};
void Box::NiBox_SaveBinary(Stream* stream){first.NiPoint3_SaveBinary(stream);Point* point=axes;unsigned __int64 remaining=3;do{point->NiPoint3_SaveBinary(stream);++point;--remaining;}while(remaining);stream->input->BinaryWrite(&extra,12);}
