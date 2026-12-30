// Functions of gamebryo/corelibs/nimain/NiSpotLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NiColor.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiNode.h"
#include "types/NiCloningProcess.h"
#include "types/NiTimeController.h"

// @f4 0x141bd45f0  gamebryo/corelibs/nimain/NiSpotLight.cpp:42
namespace ns_NiSpotLight_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

enum MEM_CONTEXT { kLightContext = 0x3B };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};






class __declspec(align(16)) NiPoint3A { float x, y, z; };

class NiLight : public NiAVObject {
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiPoint3A m_kWorldPosition;
    uint64_t lightingState;
};

class NiPointLight : public NiLight {
public:
    void CopyMembers(NiPointLight* clone, NiCloningProcess& process);

private:
    float m_fConstantAttenuation;
    float m_fLinearAttenuation;
    float m_fQuadraticAttenuation;
    unsigned char pointLightData[0x14];
};

class NiSpotLight : public NiPointLight {
public:
    NiSpotLight();
    virtual NiObject* CreateClone(NiCloningProcess& process);

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 16, true);
    }
    static void operator delete(void* storage);

private:
    void CopyMembers(NiSpotLight* clone, NiCloningProcess& process) {
        NiPointLight::CopyMembers(clone, process);
        clone->m_kWorldDirection = m_kWorldDirection;
        clone->m_fSpotAngle = m_fSpotAngle;
        clone->m_fInnerSpotAngle = m_fInnerSpotAngle;
        clone->m_fSpotExponent = m_fSpotExponent;
    }

    NiPoint3 m_kWorldDirection;
    float m_fSpotAngle;
    float m_fInnerSpotAngle;
    float m_fSpotExponent;
};

// src: PC_PDB_2019 0x141bd45f0
NiObject* NiSpotLight::CreateClone(NiCloningProcess& kCloning) {
    static_assert(sizeof(NiPointLight) == 0x190, "NiPointLight layout");
    static_assert(sizeof(NiSpotLight) == 0x1B0, "NiSpotLight layout");
    AutoMemContext context(kLightContext);
    NiSpotLight* clone = new NiSpotLight;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiSpotLight_CreateClone
