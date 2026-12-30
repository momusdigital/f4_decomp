#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include "shared/HandleManager.h"

class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    struct Vec4
    {
        __m128 v;
        Vec4(__m128 x) : v(x) {}
        Vec4 operator*(Vec4 o) const { return Vec4(_mm_mul_ps(v, o.v)); }
        Vec4 operator+(Vec4 o) const { return Vec4(_mm_add_ps(v, o.v)); }
        template<int Lane> Vec4 Splat() const { return Vec4(_mm_shuffle_ps(v, v, Lane * 0x55)); }
    };

    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        NiMatrix3 result;
        const Vec4 col0(_mm_load_ps(mat.m_pEntry[0].m_pt));
        const Vec4 col1(_mm_load_ps(mat.m_pEntry[1].m_pt));
        const Vec4 row0(_mm_load_ps(m_pEntry[0].m_pt));
        const Vec4 row1(_mm_load_ps(m_pEntry[1].m_pt));
        const Vec4 row2(_mm_load_ps(m_pEntry[2].m_pt));
        const __m128* right = reinterpret_cast<const __m128*>(mat.m_pEntry);
        __m128* out = reinterpret_cast<__m128*>(result.m_pEntry);
        const Vec4 x0 = row0 * col0.Splat<0>();
        const Vec4 y0 = row1 * col0.Splat<1>();
        const Vec4 z0 = row2 * col0.Splat<2>();
        out[0] = (y0 + x0 + z0).v;
        out[1] = (row0 * col1.Splat<0>() + row1 * col1.Splat<1>() + row2 * col1.Splat<2>()).v;
        const Vec4 col2(right[2]);
        out[2] = (row0 * col2.Splat<0>() + row1 * col2.Splat<1>() + row2 * col2.Splat<2>()).v;
        return result;
    }

    static void SetEntry(NiPoint4& dst, float fX, float fY, float fZ, float fW)
    {
        dst.v.x = fX;
        dst.v.y = fY;
        dst.v.z = fZ;
        dst.v.w = fW;
    }

    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        SetEntry(m_pEntry[0], mat.m_pEntry[0].v.x, mat.m_pEntry[0].v.y, mat.m_pEntry[0].v.z, mat.m_pEntry[0].v.w);
        SetEntry(m_pEntry[1], mat.m_pEntry[1].v.x, mat.m_pEntry[1].v.y, mat.m_pEntry[1].v.z, mat.m_pEntry[1].v.w);
        SetEntry(m_pEntry[2], mat.m_pEntry[2].v.x, mat.m_pEntry[2].v.y, mat.m_pEntry[2].v.z, mat.m_pEntry[2].v.w);
        return *this;
    }
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfYAngle, float& rfXAngle) const;
    NiPoint4 m_pEntry[3];
};
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

class TESObject : public TESForm
{
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738(NiPoint3& origin, NiPoint3& direction, bool flag);
    NiMatrix3& GetActorOrientation(NiMatrix3& orientation) const;
};

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
    T* m_pObject;
};

struct HandleEntry
{
    uint32_t iHandleEntryBits;
    uint32_t pad04;
    NiPointer<BSHandleRefObject> spPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class U> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer)
    {
        const uint32_t iBits = handle.iBits;
        const uint32_t iIndex = iBits & 0x1fffff;
        if (iBits != 0)
        {
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            smartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) ||
                (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
                !smartPointer.m_pObject ||
                (static_cast<BSHandleRefObject*>(smartPointer.m_pObject)->GetRefCount() >> 11) != iIndex)
            {
                smartPointer = 0;
            }
        }
        else
        {
            smartPointer = 0;
        }
        return smartPointer.m_pObject != 0;
    }
};

template<class T0> class BSPointerHandleSmartPointer;
template<class T, class U> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, U> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle)
    {
        BSPointerHandleManagerInterface<T, U>::GetSmartPointer(handle, *this);
    }
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SpawnFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

namespace ScriptUtil
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(TESObjectREFR* apRefObject, TESObject* apItem, unsigned int auiCount, const NiPoint3& aOrigin, const NiPoint3& aAngle, float fScale, bool abForcePersist, bool abPlayer);
}

void Script_PutNumericIDInFloat(const unsigned int& iid, float& afReturnValue); // Script::PutNumericIDInFloat

extern Actor* pPlayer_2;
extern float real_3f800000;

bool Script::SpawnFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset) // src: PC_PDB_2019 0x1404f7010
{
    afReturnValue = 0.0f;
    TESObject* pitem = 0;
    int icount = 1;
    int idistance = 0;
    int idirection = 0;
    int iforcepersist = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pitem, &icount, &idistance, &idirection, &iforcepersist))
        return false;
    if (pPlayer_2 == 0)
        return true;
    if (pitem == 0)
        return true;
    if (idistance == 0)
        idistance = 0x100;
    NiPoint3 origin;
    NiPoint3 direction;
    pPlayer_2->unknown738(origin, direction, true);
    origin += direction * static_cast<float>(idistance);
    NiPoint3 angle;
    angle.x = pPlayer_2->data.Angle.x;
    angle.y = pPlayer_2->data.Angle.y;
    angle.z = pPlayer_2->data.Angle.z;
    if (pitem->cFormType == 0x5a)
    {
        NiMatrix3 rotMult;
        NiMatrix3 rot;
        pPlayer_2->GetActorOrientation(rot);
        rotMult.FromEulerAnglesXYZ(angle.x, 0.0f, 0.0f);
        rot = rotMult * rot;
        rot.ToEulerAnglesZXY(angle.z, angle.x, angle.y);
    }
    else
    {
        NiMatrix3 rot;
        rot.FromEulerAnglesXYZ(0.0f, 0.0f, angle.z);
        angle = rot * angle;
    }
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplacedref(ScriptUtil::PlaceAtMeFunctionBase(pPlayer_2, pitem, static_cast<unsigned int>(icount), origin, angle, real_3f800000, iforcepersist != 0, false));
    if (spplacedref)
    {
        unsigned int iid = spplacedref->GetFormID();
        Script_PutNumericIDInFloat(iid, afReturnValue);
    }
    return true;
}
