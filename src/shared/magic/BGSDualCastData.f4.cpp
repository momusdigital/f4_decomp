// Functions of shared/magic/BGSDualCastData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "types/BGSImpactDataSet.h"
#include "types/TESEffectShader.h"

// @f4 0x14006c280  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSDualCastData_133_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESBoundObject;
extern void TESBoundObject_ctor(TESBoundObject*);
class __declspec(novtable) TESBoundObject : public TESForm {
    unsigned char boundComponents[0x48];
public:
    TESBoundObject() { TESBoundObject_ctor(this); }
};

class BGSProjectile;
class BGSExplosion;
class BGSArtObject;

struct BGSDualCastDataDEF {
    BGSProjectile* projectile;
    BGSExplosion* explosion;
    TESEffectShader* effectShader;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    unsigned flags;
    BGSDualCastDataDEF() : projectile(0), explosion(0), effectShader(0), hitEffectArt(0), impactDataSet(0), flags(0) {}
};

class BGSDualCastData : public TESBoundObject {
    BGSDualCastDataDEF Data;
public:
    virtual ~BGSDualCastData();
    BGSDualCastData() { formType = 133; }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x14006c280
TESForm* ConcreteFormFactory<BGSDualCastData, 133>::Create() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSDualCastData), 0, false);
    return new (storage) BGSDualCastData;
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_Create
