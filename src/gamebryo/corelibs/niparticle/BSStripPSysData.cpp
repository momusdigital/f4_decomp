// Functions of gamebryo/corelibs/niparticle/BSStripPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>
#include "shared/NiColorA.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "fields/BSStripPSysData.h"

// @f4 0x141c7d160  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:152
namespace ns_BSStripPSysData_CopyMembers {
void* NiMalloc(size_t uiSize);

class NiCloningProcess;


class NiAdditionalGeometryData;



class NiGeometryData : public NiObject
{
public:
    // Layout not in the pdb (8 bytes).
    template <class T> class TPtrAllocation
    {
    public:
        unsigned long long uiUnknown00;   // meaning unknown
    };

    unsigned short m_usVertices;
    unsigned short m_usID;
    unsigned short m_usDirtyFlags;
    unsigned short m_usDataFlags;
    unsigned long long uiUnknown18;   // no field here in the pdb
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    TPtrAllocation<NiPoint3> NormalA;
    TPtrAllocation<NiColorA> ColorA;
    TPtrAllocation<NiPoint2> TextureA;
    BSReadWriteLock VBLock;
    unsigned int m_uiMaterialCRC;
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData;
    unsigned char m_ucKeepFlags;
    unsigned char m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;
};

// The pdb size of NiPSysData (176) needs 16-byte alignment.
class __declspec(align(16)) NiParticlesData : public NiGeometryData
{
public:
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
};

struct NiParticleInfo;

class NiPSysData : public NiParticlesData
{
public:
    void CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning);

    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class BSStripPSysData : public NiPSysData
{
public:
    // One point of a strip (184 bytes, see UpdatePoints); type and field names are guesses.
    struct StripPoint
    {
        NiPoint3 kPosition;
        NiPoint3 kUnknown0C;   // meaning unknown
        NiPoint3 kUnknown18;   // meaning unknown
        NiPoint3 kUnknown24;   // meaning unknown
        NiPoint3 kUnknown30;   // meaning unknown
        NiPoint3 kUnknown3C;   // meaning unknown
        NiPoint3 kUnknown48;   // meaning unknown
        NiPoint3 kUnknown54;   // meaning unknown
        NiPoint3 kUnknown60;   // meaning unknown
        NiPoint3 kUnknown6C;   // meaning unknown
        NiPoint3 kUnknown78;   // meaning unknown
        NiPoint3 kUnknown84;   // meaning unknown
        NiPoint3 kUnknown90;   // meaning unknown
        NiColorA kColor;
        float fUnknownAC;      // meaning unknown
        float fUnknownB0;      // meaning unknown
        float fTime;
    };

    // Field names are guesses (from CreatePointData, GetPointCount and UpdatePoints).
    struct StripData
    {
        StripPoint* pPoints;
        int iPointCount;
        int iUnknown0C;        // meaning unknown
        int iMaxPointCount;
        int iUnknown14;        // meaning unknown
        int iUnknown18;        // meaning unknown
        float fLastUpdateTime;
        float fUnknown20;      // meaning unknown
    };

    void CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning);

    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
};

// src: PC_PDB_2019 0x141c7d160
void BSStripPSysData::CopyMembers(BSStripPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiPSysData::CopyMembers(pkDest, kCloning);

    pkDest->usMaxPointCount = usMaxPointCount;
    pkDest->fStartCapSize = fStartCapSize;
    pkDest->fEndCapSize = fEndCapSize;
    pkDest->bDoZPrePass = bDoZPrePass;
    pkDest->fPointAge = fPointAge;

    unsigned short usStripCount = m_usID;
    StripData* pNewList = (StripData*)NiMalloc(usStripCount * sizeof(StripData));
    for (unsigned int i = 0; i < usStripCount; i++)
    {
        pNewList[i].fLastUpdateTime = pStripList[i].fLastUpdateTime;
        pNewList[i].iPointCount = pStripList[i].iPointCount;
        pNewList[i].iUnknown0C = pStripList[i].iUnknown0C;
        pNewList[i].iMaxPointCount = pStripList[i].iMaxPointCount;
        pNewList[i].iUnknown14 = pStripList[i].iUnknown14;
        pNewList[i].iUnknown18 = pStripList[i].iUnknown18;
        pNewList[i].pPoints = (StripPoint*)NiMalloc(pNewList[i].iMaxPointCount * sizeof(StripPoint));
        memcpy(pNewList[i].pPoints, pStripList[i].pPoints, pStripList[i].iPointCount * sizeof(StripPoint));
    }
    pkDest->pStripList = pNewList;
}
}   // namespace ns_BSStripPSysData_CopyMembers

// @f4 0x141c7d2c0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:206
namespace ns_BSStripPSysData_LoadBinary {
// src: PC_PDB_2019 0x141c7d2c0
// BSStripPSysData::LoadBinary(NiStream&)

class NiStream;

class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* pvBuffer, size_t uiSize);
    size_t m_uiBytesRead;
};

class NiStream
{
public:
    void Read(void* pvBuffer, size_t uiSize)
    {
        NiBinaryStream* pkReader = m_pkReader;
        pkReader->m_uiBytesRead += pkReader->Read(pvBuffer, uiSize);
    }
private:
    uint8_t m_pad[0x398];
    NiBinaryStream* m_pkReader;
};

class NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    uint8_t m_pad0[0xA];
    uint16_t m_usNumVertices;
    uint32_t m_uiPadding;
};

struct StripData
{
    float m_fValue[10];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual void LoadBinary(NiStream& kStream);
protected:
    void CreatePointData(uint16_t usCount);
    uint8_t m_pad18[0xB0 - 0x18];
    StripData* m_pkPointData;
    uint32_t m_uiDataFlags;
    uint32_t m_uiDataCount;
    float m_fPointSpacing;
    uint16_t m_usPointCount;
    uint8_t m_ucStripFlags;
};

extern void* NiMalloc(size_t uiSize);

void BSStripPSysData::LoadBinary(NiStream& kStream)
{
    NiPSysData::LoadBinary(kStream);

    kStream.Read(&m_usPointCount, 2);
    kStream.Read(&m_uiDataFlags, 4);
    kStream.Read(&m_uiDataCount, 4);
    kStream.Read(&m_ucStripFlags, 1);

    uint16_t usNumVertices = m_usNumVertices;

    m_fPointSpacing = (float)m_usPointCount * (1.0f / 60.0f);
    m_usPointCount += 3;

    m_pkPointData = (StripData*)NiMalloc(sizeof(StripData) * usNumVertices);
    CreatePointData(usNumVertices);
}
}   // namespace ns_BSStripPSysData_LoadBinary

// @f4 0x141c7d3d0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:228
void NiPSysData_LinkObject();

void BSStripPSysData_LinkObject(void)
{
    NiPSysData_LinkObject();
    return;
}

// @f4 0x141c7d3e0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:233
void NiPSysData_RegisterStreamables();

void BSStripPSysData_RegisterStreamables(void)
{
    NiPSysData_RegisterStreamables();
    return;
}

// @f4 0x141c7d3f0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:238
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSStripPSysData@@); the fields this function streams
struct BSStripPSysDataStreamView {
    void* vtable;
    void* unk08;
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
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    uint32_t valueB8;  // B8
    uint32_t valueBC;  // BC
    uint32_t unkC0;
    uint16_t valueC4;  // C4
    uint8_t valueC6;  // C6
};

void NiPSysData_SaveBinary(BSStripPSysDataStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSStripPSysData) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSStripPSysDataStreamView* object, PairStream& stream)
{
    NiPSysData_SaveBinary(object, stream);
    PairSaveBinary(stream, object->valueC4);
    PairSaveBinary(stream, object->valueB8);
    PairSaveBinary(stream, object->valueBC);
    PairSaveBinary(stream, object->valueC6);
}

// @f4 0x141c7d750  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:103
namespace ns_BSStripPSysData_dtor {
void NiFree(void* memory) throw();

class NiPSysData
{
public:
    virtual ~NiPSysData() throw();

    char pad08[0xa];
    uint16_t activeCount;               // 0x12
    char pad14[0xb0 - 0x14];
};

struct StripData
{
    void* pPointList;                       // 0x00
    char pad08[0x20];
};

class BSStripPSysData : public NiPSysData
{
public:
    virtual ~BSStripPSysData() throw();

    StripData* strips;            // 0xb0
};

BSStripPSysData::~BSStripPSysData() throw()
{
    uint32_t count = activeCount;
    for (uint32_t i = 0; i < count; ++i)
        NiFree(strips[i].pPointList);
    NiFree(strips);
}
}   // namespace ns_BSStripPSysData_dtor

// @f4 0x141c7d7d0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:125
namespace ns_BSStripPSysData_RemoveParticle {
// One entry of the strip particle array.
struct StripData {
    uint64_t pPointList;
    int32_t usPointCount;
    uint32_t usHighestPointCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: RTTI (BSStripPSysData), virtual function slot 42.
class BSStripPSysData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t m_usVertices;
    uint16_t particleCount;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_pkRotations;
    uint64_t pPositions;
    uint64_t pColors;
    uint64_t m_pfRadii;
    uint64_t m_pfSizes;
    uint64_t m_pfRotationAngles;
    uint64_t m_pkRotationAxes;
    uint64_t m_pkSubTextureOffsets;
    uint64_t m_pucTextureIndices;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_pkParticleInfo;
    uint64_t m_pfRotationSpeeds;
    uint64_t unkA0;
    uint64_t unkA8;
    StripData* particles;
};

void NiPSysData_RemoveParticle(BSStripPSysData* self, uint16_t index);

// Removes the strip particle at index, reusing the last slot.
void BSStripPSysData_RemoveParticle(BSStripPSysData* self, uint16_t ausParticle) {
    if (self->particles[ausParticle].usPointCount > 1)
        return;
    uint16_t last = self->particleCount - 1;
    NiPSysData_RemoveParticle(self, ausParticle);
    if (ausParticle == last)
        return;
    StripData tmp = self->particles[ausParticle];
    self->particles[ausParticle] = self->particles[last];
    self->particles[last] = tmp;
}
}   // namespace ns_BSStripPSysData_RemoveParticle

// @f4 0x141c7d8b0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:517
struct Cls {
    uint8_t unk00[0xb0];
    uint8_t* unk_b0;
    uint8_t unk_b8[0xc];
    uint16_t unk_c4;
};

extern "C" void BSStripPSysData_InitializePoint(Cls* self, uint16_t index)
{
    uint32_t r9d = 0;
    uint64_t r8 = static_cast<uint64_t>(index) * 5;
    uint8_t* rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 8) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0xc) = r9d;
    rax = self->unk_b0;
    uint16_t edx = self->unk_c4;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x10) = edx;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x1c) = 0xff7fffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x14) = 0xffffffff;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x18) = r9d;
    rax = self->unk_b0;
    *reinterpret_cast<uint32_t*>(rax + r8 * 8 + 0x20) = r9d;
}

// @f4 0x141c7dee0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:539
namespace ns_BSStripPSysData_GetPointCount {
struct StripData {
    void* pPointList;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float fLastTime;          // 1c
    char unk20[8];
};

struct BSStripPSysData {
    char unk00[0xb0];
    StripData* pStripList;  // b0
    unsigned short GetPointCount(unsigned short i) const;
};

// src: reasoned; the 16-bit count of entry i. Name unknown.
unsigned short BSStripPSysData::GetPointCount(unsigned short ausParticle) const
{
    return pStripList[ausParticle].count;
}
}   // namespace ns_BSStripPSysData_GetPointCount

// @f4 0x141c7df00  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:703
// One record in the bound list; the float source is the dword at +0x0c.
// src: reasoned name
struct SubBound {
    uint8_t pad00[0x0c];
    int32_t value;     // +0x0c
    uint8_t pad10[0x18];
};

// An owner holding the record array at +0xb0.  src: reasoned name
struct BoundOwner {
    uint8_t pad00[0xb0];
    SubBound* bounds;  // +0xb0
};

// Maps a record's integer value to a 0..1 ratio.  src: reasoned name
float BSStripPSysData_GetTexCoordDelta(BoundOwner* self, uint16_t index)
{
    float scale = 1.0f;
    return scale / ((float)self->bounds[index].value - scale);
}

// @f4 0x141c7df30  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:553
namespace ns_BSStripPSysData_GetMaxPointCount {
// BSStripPSysData_GetMaxPointCount: returns the 16-bit value at +0xC4.
// src: reasoned (name unknown)
struct BSStripPSysData {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t m_pkRotations;  // 30
    uint64_t pPositions;  // 38
    uint64_t pColors;  // 40
    uint64_t m_pfRadii;  // 48
    uint64_t m_pfSizes;  // 50
    uint64_t m_pfRotationAngles;  // 58
    uint64_t m_pkRotationAxes;  // 60
    uint64_t m_pkSubTextureOffsets;  // 68
    uint64_t m_pucTextureIndices;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t m_pkParticleInfo;  // 90
    uint64_t m_pfRotationSpeeds;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t pStripList;  // B0
    uint64_t unkB8;  // B8
    uint32_t fPointAge;  // C0
    uint16_t usMaxPointCount;  // C4

    uint16_t BSStripPSysData_GetMaxPointCount();
};

uint16_t BSStripPSysData::BSStripPSysData_GetMaxPointCount()
{
    return usMaxPointCount;
}
}   // namespace ns_BSStripPSysData_GetMaxPointCount

// @f4 0x141c7df40  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:568
namespace ns_BSStripPSysData_GetPointLastUpdateTime {
struct StripData {
    void* pPointList;           // 00
    unsigned short count;  // 08
    char unk0a[0x12];
    float fLastTime;          // 1c
    char unk20[8];
};

struct BSStripPSysData {
    char unk00[0xb0];
    StripData* pStripList;  // b0
    float GetPointLastUpdateTime(unsigned short i) const;
};

// src: reasoned; the +0x1c float of entry i. Name unknown.
float BSStripPSysData::GetPointLastUpdateTime(unsigned short ausParticle) const
{
    return pStripList[ausParticle].fLastTime;
}
}   // namespace ns_BSStripPSysData_GetPointLastUpdateTime

// @f4 0x141c7df60  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:617
namespace ns_BSStripPSysData_GetPointPoint {
struct NiPoint3 {
    char data[0xb8];
};

struct StripData {
    NiPoint3* pPointList;  // 00
    char unk08[0x20];
};

struct BSStripPSysData {
    char unk00[0xb0];
    StripData* pStripList;  // b0
    NiPoint3* GetPointPoint(unsigned short i, unsigned short j) const;
};

// src: reasoned; address of item j of entry i. Name unknown.
NiPoint3* BSStripPSysData::GetPointPoint(unsigned short ausParticle, unsigned short ausPoint) const
{
    return &pStripList[ausParticle].pPointList[ausPoint];
}
}   // namespace ns_BSStripPSysData_GetPointPoint

// @f4 0x141c7df90  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:633
namespace ns_BSStripPSysData_GetPointVelocity {
struct BSStripPSysData;
struct StripData;

struct BSStripPSysData
{
	char pad00[0xb0];
	StripData* pStripList;
    unsigned __int64 GetPointVelocity(unsigned short auiArg1, unsigned short auiArg2);
};

struct StripData
{
	unsigned __int64 a0[1];
};

unsigned __int64 BSStripPSysData::GetPointVelocity(unsigned short ausParticle, unsigned short ausPoint)
{

	return pStripList->a0[(unsigned __int64)((unsigned short)ausParticle) * 5] + (((unsigned __int64)((unsigned short)ausPoint) * 0xb8) + 0x90);
}
}   // namespace ns_BSStripPSysData_GetPointVelocity

// @f4 0x141c7dfc0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:649
extern "C" void* NiColorA_WHITE;

extern "C" void* BSStripPSysData_GetPointColor(void* self, uint16_t a, uint16_t b)
{
    if (*(void* *)&((fields::BSStripPSysData *)self)->pColors != nullptr) {
        uint64_t idx = (uint64_t)a + (uint64_t)a * 4;
        uint8_t* base = *(uint8_t* *)&((fields::BSStripPSysData *)self)->pStripList;
        uint8_t* entry = *(uint8_t**)(base + idx * 8);
        uint64_t offset = (uint64_t)b * 0xB8 + 0x9C;
        return entry + offset;
    }
    return &NiColorA_WHITE;
}

// @f4 0x141c7e000  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:672
namespace ns_BSStripPSysData_GetPointSize {
struct Element
{
    uint8_t unknown000[0xac];
    float value;
    uint8_t unknown0b0[0x8];
};

struct BSStripPSysData
{
    uint8_t unknown000[0xb0];
    Element** pStripList;
    float GetPointSize(uint16_t firstIndex, uint16_t secondIndex);
};

float BSStripPSysData::GetPointSize(uint16_t ausParticle, uint16_t ausPoint)
{
    uint64_t groupIndex = ausParticle;
    groupIndex *= 5;
    Element* element = pStripList[groupIndex];
    return element[ausPoint].value;
}
}   // namespace ns_BSStripPSysData_GetPointSize

// @f4 0x141c7e030  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:688
struct Inner
{
    uint8_t unknown000[0xb0];
    float unknown0b0;
    uint8_t unknown0b4[4];
};

struct Outer
{
    uint8_t unknown000[0xb0];
    Inner** unknown0b0;
};

float BSStripPSysData_GetPointRadii(const Outer* object, uint16_t firstIndex, uint16_t secondIndex)
{
    return object->unknown0b0[firstIndex * 5][secondIndex].unknown0b0;
}

// @f4 0x141c7e060  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:693
namespace ns_BSStripPSysData_GetPointVerts {
struct BSStripPSysData;
struct StripData;

struct BSStripPSysData
{
	char pad00[0xb0];
	StripData* pStripList;
    unsigned __int64 GetPointVerts(unsigned short auiArg1, unsigned short auiArg2);
};

struct StripData
{
	unsigned __int64 a0[1];
};

unsigned __int64 BSStripPSysData::GetPointVerts(unsigned short ausParticle, unsigned short ausPoint)
{

	return pStripList->a0[(unsigned __int64)((unsigned short)ausParticle) * 5] + (((unsigned __int64)((unsigned short)ausPoint) * 0xb8) + 0xc);
}
}   // namespace ns_BSStripPSysData_GetPointVerts

// @f4 0x141c7e090  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:698
struct Element_141c7e090 {
    char unk00[0x78];
    char data[0x40];  // 78
};

struct Group_141c7e090 {
    Element_141c7e090* elements;  // 00
    char unk08[0x20];
};

struct Owner_141c7e090 {
    char unk00[0xb0];
    Group_141c7e090* groups;  // b0
};

// src: reasoned; the address of the +0x78 data of element `element` in group `group`. Name unknown.
void* BSStripPSysData_GetPointNorms(Owner_141c7e090* owner, unsigned short group, unsigned short element)
{
    return owner->groups[group].elements[element].data;
}

// @f4 0x141c7e0c0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:93
extern "C" void NiPSysData_ctor(void* self);
extern "C" void* BSStripPSysData_vftable;

struct BSStripPSysData_141c7e0c0 {
    void* vtable;
    uint8_t unk08[0xa8];
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint32_t unk0c0;
    uint16_t unk0c4;
    uint8_t unk0c6;
};

extern "C" BSStripPSysData_141c7e0c0* BSStripPSysData_ctor(BSStripPSysData_141c7e0c0* self)
{
    NiPSysData_ctor(self);
    self->vtable = &BSStripPSysData_vftable;
    self->unk0b0 = 0;
    self->unk0b8 = 0;
    self->unk0c0 = 0;
    self->unk0c4 = 0;
    self->unk0c6 = 0;
    return self;
}

// @f4 0x141c7e110  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:203
// Same code as 0x14019c020 (matched). Original name unknown.
void BSStripPSysData_CreateObject();

void CreateNS_BSStripPSysData_Create(void)
{
    BSStripPSysData_CreateObject();
    return;
}

// @f4 0x141c7e8e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSStripPSysData_dtor(void*, int);

void* BSStripPSysData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSStripPSysData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c7e940  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:25
void* NiMalloc_uint64(uint64_t bytes);

struct Block_141c7e940 {
    void* data;         // 0x00
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t stride;    // 0x10
    uint32_t unk14;
    uint32_t unk18;
    float unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Particles_141c7e940 {
    uint8_t unk00[0xb0];
    Block_141c7e940* blocks;    // 0xb0
    uint8_t unkb8[0xc];
    uint16_t stride;            // 0xc4
};

void BSStripPSysData_CreatePointData(Particles_141c7e940* self, uint16_t count)
{
    for (uint16_t i = 0; i < count; i++) {
        self->blocks[i].data = NiMalloc_uint64((uint64_t)self->stride * 0xb8);
        self->blocks[i].unk08 = 0;
        self->blocks[i].unk0c = 0;
        self->blocks[i].stride = self->stride;
        self->blocks[i].unk1c = -FLT_MAX;
        self->blocks[i].unk14 = 0xffffffff;
        self->blocks[i].unk18 = 0;
        self->blocks[i].unk20 = 0;
    }
}

// @f4 0x141c7ea40  gamebryo/corelibs/niparticle/BSStripPSysData.h:29
namespace ns_BSStripPSysData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSStripPSysData_ms_RTTI;

class BSStripPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSStripPSysData::GetRTTI() const
{
    return &BSStripPSysData_ms_RTTI;
}
}   // namespace ns_BSStripPSysData_GetRTTI

// @f4 0x141c7ea50  gamebryo/corelibs/niparticle/BSStripPSysData.h:150
// Reasoned: a ring index (size at 0x10, index at 0x14); advances it.
struct BSStripPSysData_StripData_IncFirstIndex_Ring
{
    void BSStripPSysData_StripData_IncFirstIndex();

    uint8_t unk00[0x10];
    int32_t size;  // 0x10
    int32_t index; // 0x14
};

void BSStripPSysData_StripData_IncFirstIndex_Ring::BSStripPSysData_StripData_IncFirstIndex()
{
    int32_t next = (index + 1) % size;
    if (next < 0)
        next += size;
    index = next;
}

// @f4 0x141c7ea70  gamebryo/corelibs/niparticle/BSStripPSysData.h:155
struct Ring_141c7ea70 {
    char unk00[0x10];
    int count;    // 10
    int unk14;    // 14
    int current;  // 18
};

// src: reasoned; advances the ring position by one, wrapping at the count. Name unknown.
void BSStripPSysData_StripData_IncLastIndex(Ring_141c7ea70* ring)
{
    int next = (ring->current + 1) % ring->count;
    if (next < 0) {
        next += ring->count;
    }
    ring->current = next;
}

// @f4 0x141c7ea90  gamebryo/corelibs/niparticle/BSStripPSysData.h:145
struct Ring_141c7ea90 {
    char unk00[0x10];
    int count;  // 10
};

// src: reasoned; the ring position before the index, wrapping at the count. Name unknown.
int BSStripPSysData_StripData_PrevIndex(const Ring_141c7ea90* ring, int index)
{
    int previous = (index - 1) % ring->count;
    if (previous < 0) {
        previous += ring->count;
    }
    return previous;
}

// @f4 0x142af3ef0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:12
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSStripPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// src: string BSStripPSysData; registers this Gamebryo type.
void RegisterType_BSStripPSysData()
{
    NiRTTI_ctor(&BSStripPSysData_ms_RTTI, "BSStripPSysData", &NiPSysData_ms_RTTI);
}
