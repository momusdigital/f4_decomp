// Functions of game/ai/BSPlayerDistanceCheckController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "types/NiCamera.h"
#include "types/NiRTTI.h"

// @f4 0x140e91510  game/ai/BSPlayerDistanceCheckController.cpp:83
namespace ns_BSPlayerDistanceCheckController_Update {

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject
{
public:
    virtual ~NiObject();

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject);
};

class NiPoint3A
{
public:
    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };
        __m128 m_quad;
    };
};

class NiAVObject : public NiObject
{
public:
    char unk08[0xa0 - 0x08];
    NiPoint3 worldTranslate;   // 0xa0
};

class PlayerCharacter
{
public:
    char unk00[0xd0];
    NiPoint3A location;   // 0xd0
};

class GameStateObject
{
public:
    char unk00[0xc5];
    bool bFlagC5;   // 0xc5
    bool bFlagC6;   // 0xc6
};

class NiTimeController : public NiObject
{
public:
    char unk08[0x38 - 0x08];
    NiObject* m_pTarget;   // 0x38
    char unk40[0x48 - 0x40];
};

typedef void (*PlayerDistanceCallback)(NiAVObject* pObject, unsigned int uiIndex, bool bInside);

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& __formal);

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    PlayerDistanceCallback pfnCallback;  // 0x58
};

extern PlayerCharacter* pPlayer_2;
extern GameStateObject* tes_2;
extern const NiRTTI NiAVObject_ms_RTTI;
extern const __m128 DirectX_g_XMInfinity;

// src: PC_PDB_2019 0x140e91510
void BSPlayerDistanceCheckController::Update(NiUpdateData& __formal)
{
    if (pfnCallback && pPlayer_2 && tes_2 && !tes_2->bFlagC5 && !tes_2->bFlagC6)
    {
        NiAVObject* pObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&NiAVObject_ms_RTTI, m_pTarget));
        if (pObject)
        {
            NiPoint3A objectPos;
            objectPos.x = pObject->worldTranslate.x;
            objectPos.y = pObject->worldTranslate.y;
            objectPos.z = pObject->worldTranslate.z;

            __m128 delta = _mm_sub_ps(pPlayer_2->location.m_quad, objectPos.m_quad);
            delta = _mm_mul_ps(delta, delta);
            __m128 zy = _mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 2, 1, 2));
            delta = _mm_add_ss(delta, zy);
            zy = _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1, 1, 1, 1));
            delta = _mm_add_ss(delta, zy);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(0, 0, 0, 0)));
            const float fDistance = _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, length), length));

            if (fLastDistance > -1.0f)
            {
                for (int i = 0; i < 2; ++i)
                {
                    const float fCheck = fCheckDistance[(unsigned int)i > 1 ? 1u : (unsigned int)i];
                    if (fLastDistance > fCheck && fDistance < fCheck)
                    {
                        pfnCallback(pObject, i, true);
                    }
                    else if (fLastDistance <= fCheck && fDistance > fCheck)
                    {
                        pfnCallback(pObject, i, false);
                    }
                }
            }
            fLastDistance = fDistance;
        }
    }
}
}   // namespace ns_BSPlayerDistanceCheckController_Update
