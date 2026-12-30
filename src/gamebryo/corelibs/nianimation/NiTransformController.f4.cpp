// Functions of gamebryo/corelibs/nianimation/NiTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "shared/NiQuaternion.h"
#include "NiObjectNET.h"

// @f4 0x141c26520  gamebryo/corelibs/nianimation/NiTransformController.cpp:34
namespace ns_NiTransformController_CreatePoseInterpolator {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAlignedBlock);
    void Deallocate(void* pvMemory, bool bAlignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class names)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x, y, z;
};

// src: PC_PDB_2019 (class and member names)
class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& kRot);

    float m_fW, m_fX, m_fY, m_fZ;
};

// src: PC_PDB_2019 (class and member names)
class NiQuatTransform {
public:
    NiQuatTransform(const NiPoint3& kTranslate, const NiQuaternion& kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale)
    {
    }
    NiQuatTransform(const NiQuatTransform& kOther)
        : m_kTranslate(kOther.m_kTranslate), m_kRotate(kOther.m_kRotate), m_fScale(kOther.m_fScale)
    {
    }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (class and member names)
class NiAVObject {
public:
    const NiMatrix3& GetRotate() const { return m_kLocal.m_Rotate; }
    const NiPoint3& GetTranslate() const { return m_kLocal.m_Translate; }
    float GetScale() const { return m_kLocal.m_fScale; }

    uint8_t unk00[0x30];
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 (class name)
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    uint8_t unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (class and member names)
class NiTransformInterpolator : public NiInterpolator {
public:
    NiTransformInterpolator(NiQuatTransform kPoseValue);

    uint8_t unk18[0x48 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class NiTransformController {
public:
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);

    uint8_t unk08[0x38 - 0x08];
    void* m_pkTarget;
};

// src: PC_PDB_2019 0x141c26520
NiInterpolator* NiTransformController::CreatePoseInterpolator(unsigned short usIndex)
{
    NiAVObject* pkTarget = static_cast<NiAVObject*>(m_pkTarget);
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetTranslate(), kRotate, pkTarget->GetScale());
    return new NiTransformInterpolator(kTransform);
}
}   // namespace ns_NiTransformController_CreatePoseInterpolator

// @f4 0x141c26960  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.inl:52
namespace ns_NiBlendAccumTransformInterpolator_ctor_bool {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& r) { x = r.x; y = r.y; z = r.z; return *this; }
    float x, y, z;
};


extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;      // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;  // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;         // NiQuatTransform::INVALID_SCALE

class NiQuatTransform {
public:
    NiQuatTransform()
    {
        m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
        m_kRotate = NiQuatTransform_INVALID_ROTATE;
        m_fScale = NiQuatTransform_INVALID_SCALE;
    }
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;


};


class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();
protected:
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
public:
    unsigned char pad08[0x10];
    unsigned char m_ucFlags;      // 0x18
    unsigned char m_ucArraySize;  // 0x19
    unsigned char pad1a[0x2e];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    class AccumArrayItem {
    public:
        AccumArrayItem();
        static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        unsigned char data[0x80];
    };

    NiBlendAccumTransformInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual ~NiBlendAccumTransformInterpolator();

    NiQuatTransform m_kAccumulatedTransformValue;  // 0x48
    AccumArrayItem* m_pkAccumArray;               // 0x68
    bool m_bReset;                                // 0x70
};

// src: PC_PDB_2019 0x141c26960
NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize)
    : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize), m_pkAccumArray(0), m_bReset(false)
{
    if (m_ucArraySize)
        m_pkAccumArray = new AccumArrayItem[m_ucArraySize];
}
}   // namespace ns_NiBlendAccumTransformInterpolator_ctor_bool
