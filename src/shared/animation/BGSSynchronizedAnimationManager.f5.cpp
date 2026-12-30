// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager[16*4]; }

// @f4 0x14080e110  shared/animation/BGSSynchronizedAnimationManager.cpp:1674
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_BGSSynchronizedAnimationInstance_MoveActorsPostPhysics {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager


class TESFileArray;
class TESObjectREFR;
class TESObjectCELL;
class Actor;

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    bool ToEulerAnglesZXY(float& arZAngle, float& arXAngle, float& arYAngle) const;

    NiPoint4 m_pEntry[3];
};

class __declspec(align(16)) NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    void Invert(NiTransform& arDest) const;
    NiTransform operator*(const NiTransform& arRhs) const;
    NiTransform& operator=(const NiTransform& arRhs);

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};



template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* const& apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };
    unsigned uiHandle;
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
template<class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};


namespace {
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    T* begin()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(this->data);
    }
    T* end()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
};
}

struct TESFileContainer { const TESFileArray* pSourceFiles; };

class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void SetAngleOnReferenceZ(float afAngle);
    void SetLocationOnReference(const NiPoint3& arLocation);
};

class bhkCharacterController {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;   // slot 55 (+0x1b8), src: reasoned

    void GetPosition(NiPoint3& arPos) const;
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
};

extern float real_3dcccccd;
extern const __m128 vHk2BSScaleSC_BGSSynchronizedAnimationManager;   // vHk2BSScaleSC

struct CharacterData {
    NiTransform kUnknown00;
    NiTransform kUnknown40;
    NiTransform kUnknown80;
    NiTransform kUnknownC0;
    void* pUnknown100;
    BSPointerHandle<TESObjectREFR> hRefr;   // +108
    char unknown10C[0x24];
    float fLastZ;              // +130
    float fDeltaZ;             // +134
    char unknown138[0xa];
    bool bActive;              // +142
    char bRemovedEarly;
    bool bUnknown144;
};

class BSTransformDeltaEvent;

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    void MoveActorsPostPhysics();
    void Revert();
    bool GetAnimTransformForCharacter(CharacterData* apCharacter, NiTransform& arTransform, float& arTime) const;
    void RevertActorForSyncAnim(Actor& arActor);

    BSTArray<CharacterData> CurSceneCharactersA;   // +10
    char unknown28[0x6c];
    float fTotalSyncTime;                  // +94
    unsigned int uiFramesSinceProcessed;   // +98
    unsigned int uiNumCharactersInScene;   // +9c
    unsigned int uiCurrentNumCharactersInScene;   // +a0
    unsigned int uiCharacterUpdated;       // +a4
    unsigned __int64 uiStartTime;          // +a8
    unsigned int uiProcessEventsLockCount; // +b0
};

// src: PC_PDB_2019 0x14080e110
void BGSSynchronizedAnimationInstance::MoveActorsPostPhysics()
{
    if ((++uiFramesSinceProcessed > 1 && !uiProcessEventsLockCount) || uiFramesSinceProcessed > 200) {
        Revert();
        return;
    }
    if (!uiProcessEventsLockCount)
        return;

    if (uiProcessEventsLockCount != CurSceneCharactersA.size && real_3dcccccd < fTotalSyncTime) {
        bool bRevert = true;
        for (CharacterData* it = CurSceneCharactersA.begin(), *end = CurSceneCharactersA.end(); it != end; ++it) {
            if (it->bActive) {
                NiTransform animTransform;
                float ftime;
                if (!GetAnimTransformForCharacter(it, animTransform, ftime)) {
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, spRef);
                    TESObjectREFR* pRef = spRef.m_pObject;
                    if (pRef) {
                        Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                        if (pActor)
                            RevertActorForSyncAnim(*pActor);
                    }
                } else {
                    bRevert = false;
                }
            } else if (!it->bUnknown144) {
                bRevert = true;
                break;
            }
        }
        if (bRevert)
            Revert();
    }

    uiProcessEventsLockCount = 0;
    for (CharacterData* it = CurSceneCharactersA.begin(), *end = CurSceneCharactersA.end(); it != end; ++it) {
        if (it->bActive) {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, spref);
            TESObjectREFR* pRef = spref.m_pObject;
            if (pRef) {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                if (pActor) {
                    bhkCharacterController* pController = pActor->GetCharController();
                    if (pController) {
                        hkTransformf transf;
                        pController->GetTransformImpl(transf);
                        NiTransform nitrans;
                        using namespace DirectX;
                        _mm_store_ps(&nitrans.m_Rotate.m_pEntry[0].x, XMVectorAndInt(transf.getColumn(0).m_quad, g_XMMask3));
                        _mm_store_ps(&nitrans.m_Rotate.m_pEntry[1].x, XMVectorAndInt(transf.getColumn(1).m_quad, g_XMMask3));
                        _mm_store_ps(&nitrans.m_Rotate.m_pEntry[2].x, XMVectorAndInt(transf.getColumn(2).m_quad, g_XMMask3));
                        _mm_store_ps(&nitrans.m_Translate.x, XMVectorOrInt(XMVectorAndInt(_mm_load_ps(&nitrans.m_Translate.x), g_XMMaskW), XMVectorMultiply(transf.getTranslation().m_quad, vHk2BSScaleSC_BGSSynchronizedAnimationManager)));

                        NiPoint3 euler;
                        it->kUnknown80.m_Rotate.ToEulerAnglesZXY(euler.z, euler.x, euler.y);
                        pRef->SetAngleOnReferenceZ(euler.z);
                        NiPoint3 location;
                        pController->GetPosition(location);
                        pRef->SetLocationOnReference(location);
                        float fZ = location.z;
                        it->fDeltaZ = fZ - it->fLastZ;
                        it->fLastZ = fZ;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_MoveActorsPostPhysics
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
