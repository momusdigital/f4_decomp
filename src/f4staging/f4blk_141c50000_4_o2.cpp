// src/f4staging/f4blk_141c50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141c54080
namespace f4m_141c54080 {
extern "C" {
void FUN_141c54820(void);
void FUN_141c54860(void);
void FUN_141c54910(void);
void FUN_141c545e0(void);
extern void* DAT_145c0aca0[];
extern void* DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0adc0[];
extern void* DAT_145c0b6c0[];
extern void* DAT_145c0aee0[];
extern void* DAT_145c0b480[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot_141c54080(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    DAT_145c0aca0[idx] = (void*)&FUN_141c54820;
    DAT_145c0ab80[idx] = 0;
    DAT_145c0b000[idx] = (void*)&FUN_141c54860;
    DAT_145c0adc0[idx] = 0;
    DAT_145c0b6c0[idx] = (void*)&FUN_141c54910;
    DAT_145c0aee0[idx] = 0;
    DAT_145c0b480[idx] = (void*)&FUN_141c545e0;
}
}   // namespace f4m_141c54080

// @f4 0x141c54260
namespace f4m_141c54260 {
struct SaveStream
{
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetSize();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t position;

    void WriteValue(const uint32_t& value)
    {
        position += Write(&value, sizeof(value));
    }
};

struct SaveWriter
{
    unsigned char writerState[0x398];
    SaveStream* stream;
};

struct SaveRecord
{
    uint32_t recordType;
    uint32_t recordHeader[4];
    uint32_t firstValue;
    uint32_t secondValue;
    uint32_t thirdValue;
};

void FUN_141c2dd30(const SaveRecord* record, SaveWriter* writer);

void FUN_141c54260(const SaveRecord* record, SaveWriter* writer)
{
    FUN_141c2dd30(record, writer);
    writer->stream->WriteValue(record->firstValue);
    writer->stream->WriteValue(record->secondValue);
    writer->stream->WriteValue(record->thirdValue);
}
}   // namespace f4m_141c54260

// @f4 0x141c542f0
namespace f4m_141c542f0 {
class Stream_141c542f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c542f0 {
    uint8_t unk00[0x3a0];
    Stream_141c542f0* stream;
};

struct Record_141c542f0 {
    uint8_t unk00[0x14];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk20[0x20];
};

void FUN_141c2dd80(Loader_141c542f0* loader, Record_141c542f0* record);

void FUN_141c542f0(Loader_141c542f0* loader, Record_141c542f0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c542f0* record = &records[i];
        FUN_141c2dd80(loader, record);
        Stream_141c542f0* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace f4m_141c542f0

// @f4 0x141c543b0
namespace f4m_141c543b0 {
uint64_t FUN_141c2dd80();
class DispatchInterface141c543b0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c543b0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c543b0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c543b0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2dd80();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c543b0_31*>(value2)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c543b0_4f*>(value6)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c543b0_6d*>(value10)->Invoke(arg2 + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141c543b0

// @f4 0x141c54440
namespace f4m_141c54440 {
class NiAnimationKey;
struct TCBRotationKeyData
{
    TCBRotationKeyData& operator=(const TCBRotationKeyData& other)
    {
        time = other.time;
        rotationW = other.rotationW;
        rotationX = other.rotationX;
        rotationY = other.rotationY;
        rotationZ = other.rotationZ;
        tension = other.tension;
        continuity = other.continuity;
        bias = other.bias;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk28 = other.unk28;
        unk2c = other.unk2c;
        unk30 = other.unk30;
        unk34 = other.unk34;
        unk38 = other.unk38;
        unk3c = other.unk3c;
        return *this;
    }

    float time;     // 0x00
    float rotationW;     // 0x04
    float rotationX;     // 0x08
    float rotationY;     // 0x0c
    float rotationZ;     // 0x10
    float tension;     // 0x14
    float continuity;     // 0x18
    float bias;     // 0x1c
    float unk20;     // 0x20
    float unk24;     // 0x24
    float unk28;     // 0x28
    float unk2c;     // 0x2c
    float unk30;     // 0x30
    float unk34;     // 0x34
    float unk38;     // 0x38
    float unk3c;     // 0x3c
};

// Copy function in the table of the animation keys: assigns one rotation key with tension, continuity and bias to another.
void FUN_141c54440(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<TCBRotationKeyData*>(target) = *reinterpret_cast<const TCBRotationKeyData*>(source);
}
}   // namespace f4m_141c54440

// @f4 0x141c54580
namespace f4m_141c54580 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, int* initState);
void FUN_141b0f2e0(void* heap, void* block, int flags);

// Frees a block allocated with a 4-byte header, initialising the heap first if needed.
void FUN_141c54580(void* memory)
{
    if (memory) {
        char* block = static_cast<char*>(memory) - 4;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141c54580

// @f4 0x141c54820
namespace f4m_141c54820 {
struct Arg2;
struct Arg1;

struct Member4_Arg2
{
	char data[0x2c];
};

struct Member30_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x4];
	Member4_Arg2 k4;
	Member30_Arg2 k30;
};

struct Member4_Arg1
{
	char data[0x1c];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	Member20_Arg1 k20;
};

void FUN_141ba9200(unsigned __int64, float, void*, void*, void*, void*);

void FUN_141c54820(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	FUN_141ba9200(auiArg3, afArg0, &apArg1->k4, &apArg1->k20, &apArg2->k30, &apArg2->k4);
}
}   // namespace f4m_141c54820

// @f4 0x141c54910
namespace f4m_141c54910 {
class NiAnimationKey {
public:
    float m_fTime;
};

class NiQuaternion {
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

class NiTCBRotKey : public NiRotKey {
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;

    void CalculateDVals(const NiTCBRotKey* pkPrev, const NiTCBRotKey* pkNext);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

extern "C" void FUN_141c2de90(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
extern "C" void FUN_141c549c0(NiTCBRotKey* key, const NiTCBRotKey* pkPrev, const NiTCBRotKey* pkNext);

// src: PC_PDB_2019 0x141c54910
void NiTCBRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys < 2)
        return;

    unsigned int count = uiNumKeys;
    NiTCBRotKey* keys = static_cast<NiTCBRotKey*>(pkKeys);
    FUN_141c2de90(pkKeys, uiNumKeys, ucSize);

    FUN_141c549c0(keys, keys, reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + 0x40));

    unsigned int last = count - 1;
    if (last <= 1)
        goto tail;

    NiTCBRotKey* current = keys;
    uint64_t loopCount = static_cast<uint64_t>(last - 1);
    do {
        NiTCBRotKey* next = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(current) + 0x40);
        FUN_141c549c0(next, current, reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(current) + 0x80));
        current = next;
        --loopCount;
    } while (loopCount != 0);

tail:
    NiTCBRotKey* tail = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + (static_cast<size_t>(last) << 6));
    NiTCBRotKey* prev = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + (static_cast<size_t>(count - 2) << 6));
    FUN_141c549c0(tail, prev, tail);
}
}   // namespace f4m_141c54910

// @f4 0x141c549c0
namespace f4m_141c549c0 {
// src: PC_PDB_2019 0x141c549c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, operators, UnitInverse, Exp, Log and their parameters)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);

    NiQuaternion operator+(const NiQuaternion& q) const;
    NiQuaternion operator-(const NiQuaternion& q) const;
    NiQuaternion& operator*=(const NiQuaternion& q);

    NiQuaternion operator*(const NiQuaternion& q) const
    {
        NiQuaternion qtemp = *this;
        return qtemp *= q;
    }

    friend NiQuaternion operator*(float scale, const NiQuaternion& q)
    {
        return NiQuaternion(scale * q.m_fW, scale * q.m_fX, scale * q.m_fY, scale * q.m_fZ);
    }

    static NiQuaternion UnitInverse(const NiQuaternion& p);
    static NiQuaternion Exp(const NiQuaternion& q);
    static NiQuaternion Log(const NiQuaternion& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (member)
class NiAnimationKey
{
protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member)
class NiRotKey : public NiAnimationKey
{
protected:
    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, CalculateDVals and its parameters)
class NiTCBRotKey : public NiRotKey
{
protected:
    void CalculateDVals(const NiTCBRotKey* pPrev, const NiTCBRotKey* pNext);

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// The control quaternions on each side of this key for squad interpolation: the tangents are weighted sums of the
// logarithms of the turns from the previous key and to the next one, weighted by the key's tension, continuity and
// bias and by where this key lies between its neighbours in time.
void NiTCBRotKey::CalculateDVals(const NiTCBRotKey* pPrev, const NiTCBRotKey* pNext)
{
    // the turns from the previous key to this one and from this one to the next, as logarithms
    NiQuaternion logPrev = NiQuaternion::Log(NiQuaternion::UnitInverse(pPrev->m_quat) * m_quat);
    NiQuaternion logNext = NiQuaternion::Log(NiQuaternion::UnitInverse(m_quat) * pNext->m_quat);

    // the tension, continuity and bias factors
    float inverseSpan = 1.0f / (pNext->m_fTime - pPrev->m_fTime);
    float tension = 1.0f - m_fTension;
    float continuityLess = 1.0f - m_fContinuity;
    float continuityMore = 1.0f + m_fContinuity;
    float biasLess = 1.0f - m_fBias;
    float biasMore = 1.0f + m_fBias;

    // the outgoing tangent and the control quaternion after this key
    float share = (m_fTime - pPrev->m_fTime) * inverseSpan;
    float prevWeight = share * tension * continuityMore * biasMore;
    float nextWeight = share * tension * continuityLess * biasLess;
    NiQuaternion Tout = nextWeight * logNext + prevWeight * logPrev;
    m_A = m_quat * NiQuaternion::Exp(0.5f * (Tout - logNext));

    // the incoming tangent and the control quaternion before this key
    share = (pNext->m_fTime - m_fTime) * inverseSpan;
    prevWeight = share * tension * continuityLess * biasMore;
    nextWeight = share * tension * continuityMore * biasLess;
    NiQuaternion Tin = nextWeight * logNext + prevWeight * logPrev;
    m_B = m_quat * NiQuaternion::Exp(0.5f * (logPrev - Tin));
}
}   // namespace f4m_141c549c0

// @f4 0x141c54e10
namespace f4m_141c54e10 {
void FUN_141ba8a70(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* FUN_141c54e10(Object* object)
{
    object->unknown000 = -1.0f;
    FUN_141ba8a70(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c54e10

// @f4 0x141c54e40
namespace f4m_141c54e40 {
extern int DAT_145c0bcd4;
int FUN_141c53fc0(void*);

void* FUN_141c54e40(void* apArg1)
{
    DAT_145c0bcd4 = FUN_141c53fc0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c54e40

// @f4 0x141c54e70
namespace f4m_141c54e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c54e70(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c54e70

// @f4 0x141c54f00
namespace f4m_141c54f00 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

struct Member50_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	Member50_Arg1 k50;
};

void FUN_141c1f7e0();
void FUN_141b41ed0(void*, void*);

void FUN_141c54f00(Object* apThis, Arg1* apArg1)
{
	FUN_141c1f7e0();
	FUN_141b41ed0(&apArg1->k50, &apThis->k50);
}
}   // namespace f4m_141c54f00

// @f4 0x141c54f40
namespace f4m_141c54f40 {
// Links an extra-data controller after loading: its base class's links, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class NiStream
{
public:
    void FUN_141bb9a50(BSFixedString& string);   // the string of the stream being loaded
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    void FUN_141c1f850(NiStream& stream);   // NiSingleInterpController::LinkObject, the base class's own

    unsigned char unknown000[0x50];
};

// src: RTTI (NiExtraDataController); the field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    void FUN_141c54f40(NiStream& stream);

    BSFixedString extraDataName;
};

void NiExtraDataController::FUN_141c54f40(NiStream& stream)
{
    NiSingleInterpController::FUN_141c1f850(stream);
    stream.FUN_141bb9a50(extraDataName);
}
}   // namespace f4m_141c54f40

// @f4 0x141c54f80
namespace f4m_141c54f80 {
void FUN_141c1f8b0();

void FUN_141c54f80(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c54f80

// @f4 0x141c54f90
namespace f4m_141c54f90 {
// Registers an extra-data controller with the stream: its base class's objects, then the name of its extra data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController : public NiObject
{
public:
    bool FUN_141c1f8c0(NiStream& stream);   // NiSingleInterpController::RegisterStreamables, the base class's own
};

// src: RTTI (NiExtraDataController); the name field as the NIF format names it (NifTools nif.xml).
class NiExtraDataController : public NiSingleInterpController
{
public:
    bool FUN_141c54f90(NiStream& stream);

    unsigned char unknown010[0x40];
    BSFixedString extraDataName;
};

bool NiExtraDataController::FUN_141c54f90(NiStream& stream)
{
    if (!NiSingleInterpController::FUN_141c1f8c0(stream))
        return false;
    stream.RegisterFixedString(extraDataName);
    return true;
}
}   // namespace f4m_141c54f90

// @f4 0x141c54fe0
namespace f4m_141c54fe0 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void FUN_141c1f910();
void FUN_141bb9af0(unsigned __int64, void*);

void FUN_141c54fe0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c1f910();
	FUN_141bb9af0(auiArg1, &apThis->k50);
}
}   // namespace f4m_141c54fe0
