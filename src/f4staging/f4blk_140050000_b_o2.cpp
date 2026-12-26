// src/f4staging/f4blk_140050000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14005b140
namespace f4m_14005b140 {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    template <int I>
    float getComponent() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I))); }

    __m128 m_quad;
};

// src: RTTI (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;    // slot 3

    uint8_t pad08[0x10 - 0x08];
};

namespace BGSMotorAction
{
    class Action;

    // src: PC_PDB_2019 (BGSMotorAction::FanMotor)
    class FanMotor : public InitActionI
    {
    public:
        virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        Action* spAction;       // 10
        BSFixedString Target;   // 18
        hkVector4f VelForce;    // 20
        bool bOn;               // 30
    };
}

// src: PC_PDB_2019 0x14005b140
void BGSMotorAction::FanMotor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    InitActionI::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(Target.QString(), 0);
    float x = VelForce.getComponent<0>();
    float y = VelForce.getComponent<1>();
    float z = VelForce.getComponent<2>();
    float w = VelForce.getComponent<3>();
    apSaveGameBuffer->Write(x);
    apSaveGameBuffer->Write(y);
    apSaveGameBuffer->Write(z);
    apSaveGameBuffer->Write(w);
    apSaveGameBuffer->Write(bOn);
}
}   // namespace f4m_14005b140

// @f4 0x14005b4f0
namespace f4m_14005b4f0 {
class hknpBodyId
{
public:
    unsigned int m_value;
};

class hknpAction
{
public:
    virtual ~hknpAction();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

class hknpUnaryAction : public hknpAction
{
public:
    hknpBodyId m_bodyId;

    virtual void getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const;
};

// src: PC_PDB_2019 0x14005b4f0
void hknpUnaryAction::getBodies(hknpBodyId const*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = &m_bodyId;
    numBodiesOut = 1;
}
}   // namespace f4m_14005b4f0

// @f4 0x14005b500
namespace f4m_14005b500 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void FUN_1414b2500(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void FUN_1414b2640(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        FUN_1414b2500(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        FUN_1414b2640(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& FUN_14005b500(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::FUN_14005b500(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_14005b500

// @f4 0x14005b5c0
namespace f4m_14005b5c0 {
// src: PC_PDB_2019 0x14005b5c0

typedef int hkBool;

// Handle to a body in the world, invalid value 0x7fffffff.
struct hknpBodyId
{
    unsigned int m_value;

    bool isValid() const { return m_value != 0x7fffffff; }
    unsigned int getValue() const { return m_value; }
};

// One body slot, 144 bytes; the low flag bits mark a live slot.
class hknpBody
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    unsigned char m_flags;      // 0x40
    unsigned char unk041;
    unsigned char unk042;
    unsigned char unk043;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;

    bool isValid() const { return (m_flags & 3) != 0; }
};

// The body pool: a buffer of hknpBody plus its capacity.
class hknpBodyManager
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBody* m_bodies;              // 0x10
    int m_numBodies;                 // 0x18
    unsigned int m_capacityAndFlags; // 0x1c
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;

    unsigned int getBodyCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkBool isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid()
            && bodyId.getValue() < getBodyCapacity()
            && m_bodies[(int)bodyId.getValue()].isValid();
    }
};

// Read lock around a query on the world.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld
{
public:
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    hknpBodyManager m_bodyManager;   // 0x10
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    unsigned int isBodyValid(hknpBodyId bodyId) const;
};

unsigned int hknpWorld::isBodyValid(hknpBodyId bodyId) const
{
    hknpThreadSafetyCheck::ReadAccess lock(m_threadSafetyCheck);
    return bodyId.isValid()
        && bodyId.getValue() < (m_bodyManager.m_capacityAndFlags & 0x3fffffff)
        && m_bodyManager.m_bodies[(int)bodyId.getValue()].isValid();
}
}   // namespace f4m_14005b5c0

// @f4 0x14005b660
namespace f4m_14005b660 {
class hknpActionManager;

class hknpAction
{
public:
    virtual void onActionAdded(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b660
void hknpAction::onActionAdded(hknpActionManager* manager)
{
}
}   // namespace f4m_14005b660

// @f4 0x14005b670
namespace f4m_14005b670 {
class hknpActionManager;

class hknpAction {
public:
    virtual void __stdcall onActionRemoved(hknpActionManager* manager);
};

// src: PC_PDB_2019 0x14005b670
void __stdcall hknpAction::onActionRemoved(hknpActionManager* manager) {}
}   // namespace f4m_14005b670

// @f4 0x14005b680
namespace f4m_14005b680 {
class hkVector4f;

class hknpAction
{
public:
    virtual void onWorldShifted(hkVector4f const& offset);
};

// src: PC_PDB_2019 0x14005b680
void hknpAction::onWorldShifted(hkVector4f const& offset)
{
}
}   // namespace f4m_14005b680

// @f4 0x14005b690
namespace f4m_14005b690 {
struct hknpBodyId
{
    unsigned int m_uiId;   // 0x00
};

class hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x14005b690
void hknpAction::removeBody(hknpBodyId bodyId)
{
}
}   // namespace f4m_14005b690

// @f4 0x14005b6a0
namespace f4m_14005b6a0 {
// src: PC_PDB_2019 0x14005b6a0

// The Havok physics action classes are not part of the shared headers, so the pieces this
// override needs are declared here.

// A body id: the id value. The engine keeps the top value of the id space for "no body".
class hknpBodyId
{
public:
    bool operator==(const hknpBodyId& other) const
    {
        return m_value == other.m_value;
    }

    unsigned int m_value;
};

// The base action: its virtual table and the world it was registered with.
class hknpAction
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();

    void* m_pWorld;           // 0x08
    unsigned int m_flags;     // 0x10
    unsigned int m_type;      // 0x14
};

// An action that drives exactly one body.
class hknpUnaryAction : public hknpAction
{
public:
    virtual void removeBody(hknpBodyId bodyId);

    hknpBodyId m_bodyId;      // 0x18
};

// Forgets the driven body when the action is asked to remove it.
void hknpUnaryAction::removeBody(hknpBodyId bodyId)
{
    if (m_bodyId == bodyId)
        m_bodyId.m_value = 0x7fffffffu;
}
}   // namespace f4m_14005b6a0

// @f4 0x14005b6b0
namespace f4m_14005b6b0 {
void FUN_14005b6b0(void* dst, const void* src)
{
    __m128i v = _mm_load_si128((const __m128i*)src);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(v));
}
}   // namespace f4m_14005b6b0

// @f4 0x14005b6d0
namespace f4m_14005b6d0 {
void FUN_14005b6d0(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}
}   // namespace f4m_14005b6d0

// @f4 0x14005b6e0
namespace f4m_14005b6e0 {
struct SimdVector_14005b6e0
{
    __m128 quad;

    void SetSelect(const SimdVector_14005b6e0& mask, const SimdVector_14005b6e0& trueValue, const SimdVector_14005b6e0& falseValue);
};

// src: reasoned name (bitwise select: mask ? trueValue : falseValue per lane)
void SimdVector_14005b6e0::SetSelect(const SimdVector_14005b6e0& mask, const SimdVector_14005b6e0& trueValue, const SimdVector_14005b6e0& falseValue)
{
    quad = _mm_or_ps(_mm_and_ps(trueValue.quad, mask.quad), _mm_andnot_ps(mask.quad, falseValue.quad));
}
}   // namespace f4m_14005b6e0

// @f4 0x14005b700
namespace f4m_14005b700 {
// Returns the pointer held at the start of the object.
void* FUN_14005b700(void** object)
{
    return *object;
}
}   // namespace f4m_14005b700

// @f4 0x14005b710
namespace f4m_14005b710 {
// Reads the 32-bit value stored at the address passed in.
int FUN_14005b710(int *pValue)
{
    return *pValue;
}
}   // namespace f4m_14005b710

// @f4 0x14005b720
namespace f4m_14005b720 {
// src: signed comparisons bound the input to the supplied minimum and maximum.
int ClampSignedInteger(int value, int minimum, int maximum)
{
    if (value < minimum)
        return minimum;
    return value > maximum ? maximum : value;
}
}   // namespace f4m_14005b720

// @f4 0x14005b740
namespace f4m_14005b740 {
extern "C" long DAT_145c08e70;
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* a1);
extern "C" void FUN_141b10d00(BSTArrayBase* a1);

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual void Unknown00();
    unsigned int m_uiRefCount;   // 0x08
};

struct CollisionArray
{
    BSTArrayHeapAllocator m_allocator;   // 0x00
    BSTArrayBase m_base;                 // 0x10

    CollisionArray()
    {
        FUN_141b10fd0(&m_allocator);
        FUN_141b10d00(&m_base);
    }
};

class CellHfCollision : public NiRefObject
{
public:
    CellHfCollision();
    virtual void Unknown01();
    CollisionArray CollisionA;   // 0x10
};

CellHfCollision::CellHfCollision()
{
}
}   // namespace f4m_14005b740

// @f4 0x14005b7a0
namespace f4m_14005b7a0 {
uint64_t FUN_14005c1d0();
uint64_t FUN_14005df10(uint64_t);

extern unsigned char DAT_142c4cc80[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_14005b7a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc80);
    FUN_14005c1d0();
    FUN_14005df10(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_14005b7a0
