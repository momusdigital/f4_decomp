// Functions of gamebryo/corelibs/nicollision/NiSegment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "shared/Point3.h"
#include "NiPoint3.h"

// @f4 0x141c07660  gamebryo/corelibs/nicollision/NiSegment.cpp:22
struct Segment { Point3 origin,direction; Point3 NiSegment_GetPoint(float distance); };
// Evaluates origin plus a scaled direction.
Point3 Segment::NiSegment_GetPoint(float distance) {
 Point3 scaled,point;
 scaled.x=distance*direction.x; scaled.y=distance*direction.y; scaled.z=distance*direction.z;
 point.x=origin.x+scaled.x; point.y=origin.y+scaled.y; point.z=origin.z+scaled.z;
 return point;
}

// @f4 0x141c07750  gamebryo/corelibs/nicollision/NiSegment.cpp:38
namespace ns_NiSegment_LoadBinary {
struct Arg;


// An object with a member at +0xc.  src: reasoned name
struct NiSegment {
    char unknown000[0xc];
    NiPoint3 m_kDirection;

    void NiSegment_LoadBinary(Arg* arg);
};

void NiPoint3_LoadBinary(NiSegment* owner, Arg* arg);
void NiPoint3_LoadBinary(NiPoint3* member, Arg* arg);

// Lets the object and then its member handle the argument.
void NiSegment::NiSegment_LoadBinary(Arg* kStream)
{
    NiPoint3_LoadBinary(this, kStream);
    NiPoint3_LoadBinary(&m_kDirection, kStream);
}
}   // namespace ns_NiSegment_LoadBinary

// @f4 0x141c07790  gamebryo/corelibs/nicollision/NiSegment.cpp:44
namespace ns_NiSegment_SaveBinary {
struct Arg;


// An object with a member at +0xc.  src: reasoned name
struct NiSegment {
    char unknown000[0xc];
    NiPoint3 m_kDirection;

    void NiSegment_SaveBinary(Arg* arg);
};

void NiPoint3_SaveBinary(NiSegment* owner, Arg* arg);
void NiPoint3_SaveBinary(NiPoint3* member, Arg* arg);

// Lets the object and then its member handle the argument.
void NiSegment::NiSegment_SaveBinary(Arg* kStream)
{
    NiPoint3_SaveBinary(this, kStream);
    NiPoint3_SaveBinary(&m_kDirection, kStream);
}
}   // namespace ns_NiSegment_SaveBinary
