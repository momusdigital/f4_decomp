// src/f4staging/f4blk_141c40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>

// @f4 0x141c44010
namespace f4m_141c44010 {
void FUN_141c2bd50();

void FUN_141c44010(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c44010

// @f4 0x141c44020
namespace f4m_141c44020 {
void FUN_141c2bd80();

void FUN_141c44020(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c44020

// @f4 0x141c44030
namespace f4m_141c44030 {
// src: PC_PDB_2019 0x141c44030
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
};

// The base Update overloads share one implementation.
extern bool FUN_141c2bd70(NiInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) override;
};

// src: PC_PDB_2019 0x141c44030
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    return FUN_141c2bd70(this, fTime, pkInterpTarget, bValue);
}
}   // namespace f4m_141c44030

// @f4 0x141c44040
namespace f4m_141c44040 {
void FUN_141c2bd90();

void FUN_141c44040(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c44040

// @f4 0x141c44050
namespace f4m_141c44050 {
void FUN_141c2bd40();

void FUN_141c44050(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c44050

// @f4 0x141c44060
namespace f4m_141c44060 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c44060
{
    explicit ScopedMemoryContext_141c44060(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c44060() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiTimeController (ctor at 0x141ba68d0)
class NiTimeController_FUN_141ba68d0
{
public:
    NiTimeController_FUN_141ba68d0() throw();
    virtual ~NiTimeController_FUN_141ba68d0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    void FUN_141c566a0(NiTimeController_FUN_141ba68d0* clone, NiCloningProcess& cloning) throw();   // NiFloatController::CopyMembers

    char data08[0x48 - 0x8];
};

class NiInterpolator
{
public:
    virtual ~NiInterpolator() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

// src: RTTI
class NiInterpController : public NiTimeController_FUN_141ba68d0
{
public:
    NiInterpController() throw() {}
    virtual ~NiInterpController() throw();

    uint32_t f48;
};

// src: RTTI
class NiSingleInterpController : public NiInterpController
{
public:
    NiSingleInterpController() throw() {}
    virtual ~NiSingleInterpController() throw();

    NiPointer<NiInterpolator> m_spInterpolator;   // 0x50
};

// src: RTTI
class NiFloatController : public NiSingleInterpController
{
public:
    NiFloatController() throw() {}
    virtual ~NiFloatController() throw();
};

// src: RTTI
class NiRollController : public NiFloatController
{
public:
    NiRollController() throw() { f48 = 0; }
    virtual ~NiRollController() throw();

    NiRollController* FUN_141c44060(NiCloningProcess& cloning);   // CreateClone
};

NiRollController* NiRollController::FUN_141c44060(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141c44060 context(0x74);
    NiRollController* clone = new NiRollController;
    FUN_141c566a0(clone, cloning);
    return clone;
}
}   // namespace f4m_141c44060

// @f4 0x141c44150
namespace f4m_141c44150 {
void FUN_141c56710();

void FUN_141c44150(void)
{
    FUN_141c56710();
    return;
}
}   // namespace f4m_141c44150

// @f4 0x141c44160
namespace f4m_141c44160 {
void FUN_141c56740();

void FUN_141c44160(void)
{
    FUN_141c56740();
    return;
}
}   // namespace f4m_141c44160

// @f4 0x141c44170
namespace f4m_141c44170 {
void FUN_141c567a0();

void FUN_141c44170(void)
{
    FUN_141c567a0();
    return;
}
}   // namespace f4m_141c44170

// @f4 0x141c44180
namespace f4m_141c44180 {
void FUN_141c567f0();

void FUN_141c44180(void)
{
    FUN_141c567f0();
    return;
}
}   // namespace f4m_141c44180

// @f4 0x141c44190
namespace f4m_141c44190 {
void FUN_141c56830();

void FUN_141c44190(void)
{
    FUN_141c56830();
    return;
}
}   // namespace f4m_141c44190

// @f4 0x141c441a0
namespace f4m_141c441a0 {
struct NiRollController {
    void* vtable;
    uint8_t pad8[0x40];
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
};

extern int DAT_1438cce00;
extern int8_t DAT_1438cc980[];
extern uint32_t DAT_142e238d8[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141ba68d0(void*) throw();
void FUN_141b0f450(void*, void*) throw();
void* FUN_141b0efd0(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_141c441a0()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    NiRollController* obj = (NiRollController*)FUN_141b0efd0(DAT_1438cc980, 0x58, 0, false);
    if (obj != nullptr)
    {
        FUN_141ba68d0(obj);
        obj->m50 = 0;
        (&obj->vtable)[0] = (void*)DAT_142e238d8;
        (&obj->m48)[0] = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c441a0

// @f4 0x141c44260
namespace f4m_141c44260 {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtra;
};

class NiMatrix3 {
public:
    void SetRow(unsigned int uiRow, DirectX::FXMVECTOR kRow)
    {
        m_pEntry[uiRow][0] = DirectX::XMVectorGetX(kRow);
        m_pEntry[uiRow][1] = DirectX::XMVectorGetY(kRow);
        m_pEntry[uiRow][2] = DirectX::XMVectorGetZ(kRow);
        m_pEntry[uiRow][3] = DirectX::XMVectorGetW(kRow);
    }

    union {
        __declspec(align(16)) float m_pEntry[3][4];
        DirectX::XMVECTOR m_kRow[3];
    };
};

__forceinline DirectX::XMVECTOR NiXform(DirectX::FXMVECTOR kV, NiMatrix3 kM)
{
    DirectX::XMVECTOR v[3];
    v[0] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(0, 0, 0, 0));
    v[1] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(1, 1, 1, 1));
    v[2] = _mm_shuffle_ps(kV, kV, _MM_SHUFFLE(2, 2, 2, 2));
    v[0] = _mm_mul_ps(v[0], kM.m_kRow[0]);
    v[1] = _mm_mul_ps(v[1], kM.m_kRow[1]);
    v[2] = _mm_mul_ps(v[2], kM.m_kRow[2]);
    return _mm_add_ps(_mm_add_ps(v[0], v[1]), v[2]);
}

// Q14: DirectX::g_XMIdentityR2 and DirectX::g_XMNegateX have no names in the symbol map
extern const DirectX::XMVECTORF32 DAT_142c5aed0;
extern const DirectX::XMVECTORF32 DAT_142c5af30;

// DirectX::XMMatrixRotationZ, with the two unnamed constants
inline DirectX::XMMATRIX NiMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX::XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    DirectX::XMVECTOR vSin = _mm_set_ss(SinAngle);
    DirectX::XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    DirectX::XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    return M;
}

class NiNode;

class NiAVObject : public NiObjectNET {
public:
    const NiMatrix3& GetRotate() const { return m_kRotate; }

    NiNode* m_pkParent;
    NiMatrix3 m_kRotate;
};

class NiCamera;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiFloatKey : public NiAnimationKey {
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize);
};

class NiFloatData;

class NiTimeController : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void v44();
    virtual void Update(NiUpdateData& UpdateData);

    bool DontDoUpdate(float fTime);

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiFloatController : public NiTimeController {
public:
    NiFloatKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const;

    unsigned int m_uiLastIdx;
    NiPointer<NiFloatData> m_spFloatData;
};

class NiRollController : public NiFloatController {
public:
    virtual void Update(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c44260
void NiRollController::Update(NiUpdateData& UpdateData)
{
    if (!m_pkTarget || DontDoUpdate(UpdateData.fTime))
        return;

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiFloatKey* pkKeys = GetAnim(uiNumKeys, eType, ucSize);
    float fRoll = NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);

    NiAVObject* pkTarget = (NiAVObject*)m_pkTarget;
    DirectX::XMMATRIX kRoll = NiMatrixRotationZ(fRoll);
    DirectX::XMVECTOR kRow0 = NiXform(kRoll.r[0], pkTarget->m_kRotate);
    DirectX::XMVECTOR kRow1 = NiXform(kRoll.r[1], pkTarget->m_kRotate);
    DirectX::XMVECTOR kRow2 = NiXform(kRoll.r[2], pkTarget->m_kRotate);
    pkTarget->m_kRotate.m_pEntry[0][0] = DirectX::XMVectorGetX(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][1] = DirectX::XMVectorGetY(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][2] = DirectX::XMVectorGetZ(kRow0);
    pkTarget->m_kRotate.m_pEntry[0][3] = DirectX::XMVectorGetW(kRow0);
    pkTarget->m_kRotate.m_pEntry[1][0] = DirectX::XMVectorGetX(kRow1);
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][1], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(1, 1, 1, 1)));
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][2], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(2, 2, 2, 2)));
    _mm_store_ss(&pkTarget->m_kRotate.m_pEntry[1][3], _mm_shuffle_ps(kRow1, kRow1, _MM_SHUFFLE(3, 3, 3, 3)));
    pkTarget->m_kRotate.m_pEntry[2][0] = DirectX::XMVectorGetX(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][1] = DirectX::XMVectorGetY(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][2] = DirectX::XMVectorGetZ(kRow2);
    pkTarget->m_kRotate.m_pEntry[2][3] = DirectX::XMVectorGetW(kRow2);
}
}   // namespace f4m_141c44260

// @f4 0x141c44410
namespace f4m_141c44410 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c441a0();

void FUN_141c44410(void)
{
    FUN_141c441a0();
    return;
}
}   // namespace f4m_141c44410

// @f4 0x141c44420
namespace f4m_141c44420 {
extern uint8_t DAT_142e23738[];
void FUN_141ba68d0();

uint64_t * FUN_141c44420(uint64_t *argument1,int64_t argument2)

{
  FUN_141ba68d0();
  *argument1 = (uint64_t)DAT_142e23738;
  argument1[10] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  *(uint32_t *)(argument1 + 9) = 0;
  return argument1;
}
}   // namespace f4m_141c44420

// @f4 0x141c44470
namespace f4m_141c44470 {
struct NiFloatData
{
    void* vtable;
    volatile long refCount;
};

struct NiFloatDataPointer
{
    NiFloatData* object;

    void Init(NiFloatData* data)
    {
        object = data;
        if (object)
            _InterlockedIncrement((long*)&object->refCount);
    }
};

struct NiRollController
{
    const void* vtable;
    char timeControllerData[0x40];
    float lastValue;
    NiFloatDataPointer floatData;
};

extern const void* const DAT_142e23738; // NiFloatController vtable
extern const void* const DAT_142e238d8; // NiRollController vtable
void FUN_141ba68d0(NiRollController* controller); // NiTimeController::NiTimeController

// src: RTTI NiRollController; constructor taking the float data
NiRollController* FUN_141c44470(NiRollController* controller, NiFloatData* data)
{
    FUN_141ba68d0(controller);
    controller->vtable = &DAT_142e23738;
    controller->floatData.Init(data);
    controller->lastValue = 0.0f;
    controller->vtable = &DAT_142e238d8;
    return controller;
}
}   // namespace f4m_141c44470

// @f4 0x141c444d0
namespace f4m_141c444d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c56880(void*, int);

void* FUN_141c444d0(void* apArg1, int apArg2)
{
    FUN_141c56880(apArg1, apArg2);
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
}   // namespace f4m_141c444d0

// @f4 0x141c44530
namespace f4m_141c44530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c56880(void*, int);

void* FUN_141c44530(void* apArg1, int apArg2)
{
    FUN_141c56880(apArg1, apArg2);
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
}   // namespace f4m_141c44530

// @f4 0x141c44590
namespace f4m_141c44590 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bd38;

class NiFloatController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatController::GetRTTI() const
{
    return &DAT_145c0bd38;
}
}   // namespace f4m_141c44590

// @f4 0x141c445a0
namespace f4m_141c445a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb20;

class NiRollController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiRollController::GetRTTI() const
{
    return &DAT_145c0bb20;
}
}   // namespace f4m_141c445a0

// @f4 0x141c445b0
namespace f4m_141c445b0 {
class NiRollController;

bool FUN_141c445b0(const NiRollController*)
{
    return true;
}
}   // namespace f4m_141c445b0

// @f4 0x141c445c0
namespace f4m_141c445c0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c445c0(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c445c0

// @f4 0x141c44600
namespace f4m_141c44600 {
class StreamReader_141c44600 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c44600 {
public:
    uint64_t unk000[115];
    StreamReader_141c44600* reader;
};

typedef void* (*MakeFunc_141c44600)(Stream_141c44600*, uint32_t);
typedef void (*FillFunc_141c44600)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t DAT_145c0b7ec[];
extern MakeFunc_141c44600 DAT_145c0aac0[];
extern FillFunc_141c44600 DAT_145c0b720[];

void FUN_141b94a40(void* self, Stream_141c44600* stream);

struct Value_141c44600 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void FUN_141c44990(Value_141c44600* value, void* data, int count, int type);

static inline void ReadBytes_141c44600(Stream_141c44600* stream, void* buffer, uint32_t size)
{
    StreamReader_141c44600* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void FUN_141c44600(Value_141c44600* self, Stream_141c44600* stream)
{
    int type;
    uint32_t count;

    FUN_141b94a40(self, stream);
    ReadBytes_141c44600(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c44600(stream, &type, 4);
        self->unk24 = DAT_145c0b7ec[type];
        MakeFunc_141c44600 make = DAT_145c0aac0[type];
        void* data = make(stream, count);
        DAT_145c0b720[type](data, count, self->unk24);
        FUN_141c44990(self, data, count, type);
    }
}
}   // namespace f4m_141c44600

// @f4 0x141c446d0
namespace f4m_141c446d0 {
void FUN_141b94a50();

void FUN_141c446d0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c446d0

// @f4 0x141c446e0
namespace f4m_141c446e0 {
void FUN_141b94a60();

void FUN_141c446e0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c446e0

// @f4 0x141c446f0
namespace f4m_141c446f0 {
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

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiRotDataSaveKey;
typedef void (*NiRotDataKeySave)(PairStream& stream, NiRotDataSaveKey* keys, unsigned int count);

extern NiRotDataKeySave DAT_145c0b600[];  // the save function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiRotDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void FUN_141b94a80(NiRotDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiRotData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiRotDataSaveView* data, PairStream& stream)
{
    FUN_141b94a80(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b600[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c446f0

// @f4 0x141c447a0
namespace f4m_141c447a0 {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiRotDataKey;
typedef bool (*NiRotDataKeyEqual)(const NiRotDataKey& key, const NiRotDataKey& other);

extern NiRotDataKeyEqual DAT_145c0b060[];  // NiRotKey's equality function for each key type

// src: RTTI (.?AVNiRotData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiRotDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool FUN_141b94a90(NiRotDataView* data, NiRotDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiRotDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiRotDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiRotData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiRotDataView* data, NiRotDataView* other)
{
    if (!FUN_141b94a90(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiRotDataKeyEqual equal = DAT_145c0b060[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c447a0

// @f4 0x141c44900
namespace f4m_141c44900 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142e23a98[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c44900(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e23a98;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_141c44900

// @f4 0x141c44940
namespace f4m_141c44940 {
extern volatile long DAT_145c08e70;   // live NiRefObject count
extern void (*DAT_145c0b3c0[])(void*);   // per-type free functions

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

// src: RTTI (vtable ??_7NiRotData@@6B@)
class NiRotData : public NiRefObject
{
public:
    virtual ~NiRotData() throw();

    uint64_t pad10;
    void* data;         // 0x18
    int type;           // 0x20
};

NiRotData::~NiRotData() throw()
{
    if (data)
        DAT_145c0b3c0[type](data);
}
}   // namespace f4m_141c44940

// @f4 0x141c44990
namespace f4m_141c44990 {
extern "C" unsigned char __ImageBase[];

typedef void (*Handler)(void*);

// A typed payload holder: hands the outgoing payload to the handler for its old
// type, then installs a new payload and refreshes the cached type flag.
struct TypedValue {
    void* vtable;       // 0x00
    uint64_t reserved;  // 0x08
    int count;          // 0x10
    void* data;         // 0x18
    int type;           // 0x20
    uint8_t flag;       // 0x24

    void assign(void* a_data, int a_count, int a_type);
};

// src: reasoned name (fields 0x10/0x18/0x20/0x24 and a type-indexed handler table)
void TypedValue::assign(void* a_data, int a_count, int a_type) {
    unsigned char* base = __ImageBase;
    if (data)
        ((Handler*)(void*)&base[0x5c0b3c0])[type](data);
    if (a_data && a_count) {
        flag = base[0x5c0b7ec + a_type];
        count = a_count;
        data = a_data;
        type = a_type;
    } else {
        count = 0;
        data = 0;
        type = 0;
        flag = 0;
    }
}
}   // namespace f4m_141c44990

// @f4 0x141c44a60
namespace f4m_141c44a60 {
class NiAnimationKey;
class NiRotKey;

// src: reasoned names for the key category and interpolation type.
enum class KeyContent : uint32_t {
    Rotation = 1
};

enum class KeyType : uint32_t;

void FUN_141c2c4b0(KeyContent content, KeyType type, NiAnimationKey*& keys, uint32_t& keyCount,
                  float startTime, float endTime);

// src: RTTI for NiRotData. The fields reflect the rotation key count, storage and interpolation type.
class NiRotData : public NiObject {
public:
    void GuaranteeKeysAtStartAndEnd(float startTime, float endTime);

private:
    uint32_t keyCount;
    NiRotKey* keys;
    KeyType keyType;
};

// src: reasoned name, forwards the rotation keys and time interval to the key adjustment routine.
void NiRotData::GuaranteeKeysAtStartAndEnd(float startTime, float endTime) {
    if (keyCount > 0) {
        NiAnimationKey* adjustedKeys = reinterpret_cast<NiAnimationKey*>(keys);
        FUN_141c2c4b0(KeyContent::Rotation, keyType, adjustedKeys, keyCount, startTime, endTime);
        keys = reinterpret_cast<NiRotKey*>(adjustedKeys);
    }
}
}   // namespace f4m_141c44a60

// @f4 0x141c44ab0
namespace f4m_141c44ab0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern "C" void FUN_141b94d80(Object2*, Object**, float, void*);
extern "C" void FUN_141c2c070(int, int, void*, int, float, float, void*, void*);
extern "C" void FUN_141c44990(Object*, void*, int, int);

void FUN_141c44ab0(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    FUN_141b94d80(apArg1, &tmp, apArg3, apArg4);
    Object* value8 = tmp;
    if (value8 != 0)
    {
        _InterlockedIncrement((long*)&value8->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        (&tmp3)[0] = 0;
        (&tmp2)[0] = 0;
        FUN_141c2c070(2, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        FUN_141c44990(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        (&apArg4->m0)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c44ab0

// @f4 0x141c44be0
namespace f4m_141c44be0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c44840();

void FUN_141c44be0(void)
{
    FUN_141c44840();
    return;
}
}   // namespace f4m_141c44be0

// @f4 0x141c44bf0
namespace f4m_141c44bf0 {
extern const void* const DAT_142e23a98[];
extern const void* const DAT_142c4cc38[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern long DAT_145c08e70;
extern void (*DAT_145c0b3c0[])(void*);

struct RotData_141c44bf0
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    void* unk18;                
    int32_t callbackIndex;      
};
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(uint64_t* heap, RotData_141c44bf0* object, int mode);

void* FUN_141c44bf0(RotData_141c44bf0* object, uint32_t flags)
{
    object->vtable = DAT_142e23a98;

    if (object->unk18)
    {
        int index = object->callbackIndex;
        DAT_145c0b3c0[index](object->unk18);
    }

    object->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((void*)(reinterpret_cast<uint64_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<uint64_t*>(&DAT_1438cc980), object, 0);
    }

    return object;
}
}   // namespace f4m_141c44bf0

// @f4 0x141c44c80
namespace f4m_141c44c80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb38;

class NiRotData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiRotData::GetRTTI() const
{
    return &DAT_145c0bb38;
}
}   // namespace f4m_141c44c80

// @f4 0x141c44c90
namespace f4m_141c44c90 {
// Layouts from the 1.10.155 PDB (src: PDB 1.10.155).
struct NiStream;

struct NiBinaryStream
{
    virtual ~NiBinaryStream();
    virtual bool GetIsLittleEndian() const;
    virtual void SetIsLittleEndian(bool bLittleEndian);
    virtual void Seek(__int64 iOffset);
    virtual __int64 GetPosition();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos; // 0x08
};

struct NiTPrimitiveArrayCharPtr
{
    virtual ~NiTPrimitiveArrayCharPtr();
    char** m_pBase;             // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

struct NiStream
{
    char _padStream[0x398];
    NiBinaryStream* m_pkIstr; // 0x398
};

struct NiSequence
{
    char _padNiObject[0x10];                // NiObject base
    char* m_pcName;                         // 0x10
    NiTPrimitiveArrayCharPtr m_kObjectName; // 0x18
    char _padCtrl[0x18];                    // m_kCtrl
    void* m_spTextKeys;                     // 0x48
    unsigned int m_uiTextKeyReference;      // 0x50

    void LoadBinary(NiStream* kStream);
};

void FUN_141b94a40(NiSequence* pThis, NiStream* kStream);                   // NiObject::LoadBinary
void FUN_141bb9920(NiStream* kStream, char** ppcString);                    // NiStream::LoadCString
void FUN_141bb9fe0(NiStream* kStream);                                      // NiStream::ReadLinkID
void FUN_141c45ff0(NiTPrimitiveArrayCharPtr* pArray, unsigned int uiCount); // NiTArray::SetSize

// NiSequence::LoadBinary (src: PDB 1.10.155)
void NiSequence::LoadBinary(NiStream* kStream)
{
    FUN_141b94a40(this, kStream);

    m_pcName = nullptr;
    FUN_141bb9920(kStream, &m_pcName);

    NiBinaryStream* pIstr = kStream->m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&m_uiTextKeyReference, 4);

    FUN_141bb9fe0(kStream);

    unsigned int uiNumKeys;
    pIstr = kStream->m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&uiNumKeys, 4);

    NiTPrimitiveArrayCharPtr* pArray = &m_kObjectName;
    FUN_141c45ff0(pArray, uiNumKeys);

    for (unsigned int i = 0; i < uiNumKeys; ++i)
    {
        char* pcKeyName = nullptr;
        FUN_141bb9920(kStream, &pcKeyName);

        if (i >= pArray->m_usSize)
        {
            pArray->m_usSize = (unsigned short)(i + 1);
            if (pcKeyName != nullptr)
                ++pArray->m_usESize;
        }
        else if (pcKeyName != nullptr)
        {
            if (pArray->m_pBase[i] == nullptr)
                ++pArray->m_usESize;
        }
        else if (pArray->m_pBase[i] != nullptr)
        {
            --pArray->m_usESize;
        }
        pArray->m_pBase[i] = pcKeyName;

        FUN_141bb9fe0(kStream);
    }
}
}   // namespace f4m_141c44c90

// @f4 0x141c44db0
namespace f4m_141c44db0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char DAT_142bfe220[];
extern unsigned char DAT_145c0bb58[];
extern unsigned char DAT_145c0bb60[];
void FUN_141b94a50();
__int64 FUN_141bba1a0(__int64);
__int64 FUN_141c460e0(__int64, int);
void FUN_142936bcc(__int64);

void FUN_141c44db0(__int64 a0, __int64 a1)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    unsigned int v1070;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    __int64 v1078;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1108;
    __int64 v1109;
    __int64 v1122;
    __int64 v1123;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t18;
    int t20;
    unsigned char t21;
    __int64 t31;
    int t33;
    __int64 t35;
    int t37;
    __int64 t41;
    int t43;
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    FUN_141b94a50();
    v1024 = (__int64)(v1009);
    v1029 = (__int64)FUN_141bba1a0((__int64)(v1024));
    v1038 = (__int64)(*(__int64*)((char*)(v1010) + 72));
    if (v1038 != v1029) {
        if (v1029 != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(v1029) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(v1010) + 72) = (__int64)(v1029);
        if (v1038 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1038) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1039 = (__int64)(*(__int64*)((char*)(v1038)));
                ((vc0*)(v1038))->s1();
            }
        }
    }
    v1053 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 42));
    v1054 = (__int64)(v1010 + (__int64)48);
    v1055 = (unsigned int)(v1053);
    v1060 = (__int64)FUN_141c460e0((__int64)(v1054), (int)((int)(v1055)));
    v1069 = (unsigned int)((unsigned int)0);
    v1070 = (unsigned int)((unsigned int)(v1069));
    if (v1053 != (unsigned int)0) {
        v1071 = (unsigned int)((unsigned int)(v1069));
        v1072 = (unsigned int)((int)65535);
        do {
            v1073 = (__int64)(v1009);
            v1078 = (__int64)FUN_141bba1a0((__int64)(v1073));
            v1087 = (__int64)(v1078);
            if (v1078 != (__int64)0) {
                t18 = (__int64)((__int64)&*(int*)((char*)(v1078) + 8));
                t20 = (int)_InterlockedIncrement((long*)(t18));
            }
            v1088 = (unsigned int)((int)(*(int*)DAT_145c0bb60));
            t21 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
            if (t21 == (unsigned char)0) {
                v1089 = (unsigned int)(v1088 | (unsigned int)1);
                v1090 = (__int64)((__int64)DAT_142bfe220);
                *(__int64*)DAT_145c0bb58 = (__int64)(v1069);
                *(int*)DAT_145c0bb60 = (int)(v1089);
                FUN_142936bcc((__int64)(v1090));
            }
            v1104 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 66));
            if (v1070 >= v1104) {
                v1105 = (unsigned int)(v1070 + (unsigned int)1);
                *(unsigned short*)((char*)(v1010) + 66) = (unsigned short)((unsigned short)(v1105));
                if (v1087 == (__int64)(*(__int64*)DAT_145c0bb58)) goto L141c44eaf;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto L141c44eaf;
            }
            v1106 = (__int64)((__int64)(*(__int64*)DAT_145c0bb58));
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            if (v1087 != v1106) {
                if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) goto L141c44eaf;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto L141c44eaf;
            }
            if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) {
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)(v1072);
            }
            L141c44eaf:;
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            v1108 = (__int64)(*(__int64*)((char*)(v1071) + v1060));
            if (v1108 != v1087) {
                if (v1087 != (__int64)0) {
                    t31 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                    t33 = (int)_InterlockedIncrement((long*)(t31));
                }
                *(__int64*)((char*)(v1071) + v1060) = (__int64)(v1087);
                if (v1108 != (__int64)0) {
                    t35 = (__int64)((__int64)&*(int*)((char*)(v1108) + 8));
                    t37 = (int)_InterlockedDecrement((long*)(t35));
                    if (t37 == (int)0) {
                        v1109 = (__int64)(*(__int64*)((char*)(v1108)));
                        v1060 = (__int64)((vc1*)(v1108))->s1();
                    }
                }
            }
            if (v1087 != (__int64)0) {
                t41 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                t43 = (int)_InterlockedDecrement((long*)(t41));
                if (t43 == (int)0) {
                    v1122 = (__int64)(*(__int64*)((char*)(v1087)));
                    v1123 = (__int64)(v1087);
                    v1060 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1122) + 8)))((__int64)(v1123));
                }
            }
            v1070 = (unsigned int)(v1070 + (unsigned int)1);
            v1071 = (__int64)(v1071 + (__int64)8);
        } while (v1070 < v1053);
    }
    (__int64)(v1060);
}
}   // namespace f4m_141c44db0

// @f4 0x141c44f20
namespace f4m_141c44f20 {
void FUN_141b94a60();

void FUN_141c44f20(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c44f20

// @f4 0x141c44f30
namespace f4m_141c44f30 {
void FUN_141b94a80();

void FUN_141c44f30(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_141c44f30

// @f4 0x141c44f40
namespace f4m_141c44f40 {
void FUN_141b94a90();

void FUN_141c44f40(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141c44f40

// @f4 0x141c44f50
namespace f4m_141c44f50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141c45310(void*, int, int, int);

void FUN_141c44f50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        FUN_141c45310(result, 0, 12, 12);
    }
}
}   // namespace f4m_141c44f50
