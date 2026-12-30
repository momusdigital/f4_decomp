// Functions of bsshader/BSPSysSimpleColorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/NiColorA.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "enums/BSVisit.h"

// @f4 0x1428c6c10  bsshader/BSPSysSimpleColorModifier.cpp:264
namespace ns_BSPSysSimpleColorModifier_CopyMembers {
struct BSPSysSimpleColorModifier;
struct Arg1;

struct BSPSysSimpleColorModifier
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int fColor3StartPct;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
};

void NiPSysModifier_CopyMembers();

void BSPSysSimpleColorModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u30 = u30;
	pkDest->u34 = u34;
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	pkDest->u40 = u40;
	pkDest->u44 = u44;
	pkDest->u48 = u48;
	pkDest->u4c = u4c;
	pkDest->u50 = u50;
	pkDest->u54 = u54;
	pkDest->u58 = u58;
	pkDest->u5c = u5c;
	pkDest->u60 = u60;
	pkDest->u64 = u64;
	pkDest->u68 = u68;
	pkDest->u6c = u6c;
	pkDest->u70 = u70;
	unsigned int u742 = fColor3StartPct;
	pkDest->u74 = u742;
}
}   // namespace ns_BSPSysSimpleColorModifier_CopyMembers

// @f4 0x1428c6cb0  bsshader/BSPSysSimpleColorModifier.cpp:285
namespace ns_BSPSysSimpleColorModifier_LoadBinary {
// BSPSysSimpleColorModifier::LoadBinary  // src: RTTI (owner class, virtual slot 27) and the NiObject stream layout
// Reads six floats and three colours after the base modifier data.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct NiStream
{
    char pad000[0x398];
    NiBinaryStream* istr;
};


struct BSPSysSimpleColorModifier
{
    char pad00[0x30];
    NiColorA colors[3];
    float fadeInPercent;
    float fadeOutPercent;
    float color1EndPercent;
    float color1StartPercent;
    float color2EndPercent;
    float color2StartPercent;
};

void NiPSysModifier_LoadBinary(BSPSysSimpleColorModifier* self, NiStream* stream);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void BSPSysSimpleColorModifier_LoadBinary(BSPSysSimpleColorModifier* self, NiStream& kStream)
{
    NiPSysModifier_LoadBinary(self, &kStream);
    StreamRead(&kStream, &self->fadeInPercent);
    StreamRead(&kStream, &self->fadeOutPercent);
    StreamRead(&kStream, &self->color1EndPercent);
    StreamRead(&kStream, &self->color1StartPercent);
    StreamRead(&kStream, &self->color2EndPercent);
    StreamRead(&kStream, &self->color2StartPercent);
    NiColorA_LoadBinary(&self->colors[0], &kStream);
    NiColorA_LoadBinary(&self->colors[1], &kStream);
    NiColorA_LoadBinary(&self->colors[2], &kStream);
}
}   // namespace ns_BSPSysSimpleColorModifier_LoadBinary

// @f4 0x1428c6dc0  bsshader/BSPSysSimpleColorModifier.cpp:302
void NiPSysModifier_LinkObject();

void BSPSysSimpleColorModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x1428c6dd0  bsshader/BSPSysSimpleColorModifier.cpp:307
void NiPSysModifier_RegisterStreamables();

void BSPSysSimpleColorModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x1428c6de0  bsshader/BSPSysSimpleColorModifier.cpp:312

struct NiStream
{
    char pad000[0x398];
    NiBinaryStream* input;  // 398
    NiBinaryStream* output; // 3A0
};


void NiPSysModifier_SaveBinary(void* modifier, NiStream* stream);
void NiColorA_SaveBinary(NiColorA* color, NiStream* stream);

struct BSPSysSimpleColorModifier
{
    char pad00[0x30];
    NiColorA colors[3];  // 30
    float fadeInPercent;   // 60
    float fadeOutPercent;  // 64
    float color1EndPercent;   // 68
    float color1StartPercent; // 6C
    float color2EndPercent;   // 70
    float color2StartPercent; // 74

    void SaveBinary(NiStream& stream);
};

// src: RTTI BSPSysSimpleColorModifier, virtual slot 30 (stream save)
void BSPSysSimpleColorModifier::SaveBinary(NiStream& stream)
{
    NiPSysModifier_SaveBinary(this, &stream);
    stream.output->Write(&fadeInPercent, 4);
    stream.output->Write(&fadeOutPercent, 4);
    stream.output->Write(&color1EndPercent, 4);
    stream.output->Write(&color1StartPercent, 4);
    stream.output->Write(&color2EndPercent, 4);
    stream.output->Write(&color2StartPercent, 4);
    NiColorA_SaveBinary(&colors[0], &stream);
    NiColorA_SaveBinary(&colors[1], &stream);
    NiColorA_SaveBinary(&colors[2], &stream);
}

// @f4 0x1428c6fb0  bsshader/BSPSysSimpleColorModifier.cpp:282
namespace ns_BSPSysSimpleColorModifier_CreateObject {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned int etMemContextS;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);
};

struct Saved { unsigned int value; };

class NiPSysModifier;

extern const void* const BSPSysSimpleColorModifier_vftable[];
void NiPSysModifier_ctor(NiPSysModifier* modifier);

class BSPSysSimpleColorModifier {
public:
    static NiObject* CreateObject();

    const void* const* vtable;
    uint64_t unk08, unk10, unk18, unk20, unk28;
    float kColor1[4];
    float kColor2[4];
    float kColor3[4];
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;
};

// src: PC_PDB_2019 0x1428c6fb0
NiObject* BSPSysSimpleColorModifier::CreateObject()
{
    Saved previous = { etMemContextS };
    etMemContextS = 0x3b;

    BSPSysSimpleColorModifier* obj = (BSPSysSimpleColorModifier*)MemoryManager::GetInstance()->Allocate(0x80, 0, false);
    if (obj) {
        NiPSysModifier_ctor((NiPSysModifier*)obj);
        obj->vtable = BSPSysSimpleColorModifier_vftable;
        obj->kColor1[0] = 0.0f;
        obj->kColor1[1] = 0.0f;
        obj->kColor1[2] = 0.0f;
        obj->kColor1[3] = 0.0f;
        obj->kColor2[0] = 0.0f;
        obj->kColor2[1] = 0.0f;
        obj->kColor2[2] = 0.0f;
        obj->kColor2[3] = 0.0f;
        obj->kColor3[0] = 0.0f;
        obj->kColor3[1] = 0.0f;
        obj->kColor3[2] = 0.0f;
        obj->kColor3[3] = 0.0f;
        obj->fFadeInPct = 0.0f;
        obj->fFadeOutPct = 0.0f;
        obj->fColor1EndPct = 0.0f;
        obj->fColor2StartPct = 0.0f;
        obj->fColor2EndPct = 0.0f;
        obj->fColor3StartPct = 0.0f;
        obj->bSetupSystem = false;
    }
    etMemContextS = previous.value;
    return (NiObject*)obj;
}
}   // namespace ns_BSPSysSimpleColorModifier_CreateObject

// @f4 0x1428c7080  bsshader/BSPSysSimpleColorModifier.cpp:33
namespace ns_BSPSysSimpleColorModifier_ctor_char {
// The engine's pooled string.  src: symbol map (??0BSFixedString@@QEAA@PEBD@Z, ??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};


// The particle-system modifier base class (src: RTTI); its constructor is NiPSysModifier_ctor_BSFixedString.
class BSPSysModifier_NiPSysModifier_ctor_BSFixedString
{
public:
    BSPSysModifier_NiPSysModifier_ctor_BSFixedString(const BSFixedString& name, uint32_t order) throw();
    virtual ~BSPSysModifier_NiPSysModifier_ctor_BSFixedString();

    BSFixedString name;
    uint32_t order;
    bool active;
    void* system;
    void* target;
    void* next;
};

// Fades particles through three colours.  src: RTTI (BSPSysSimpleColorModifier)
class BSPSysSimpleColorModifier : public BSPSysModifier_NiPSysModifier_ctor_BSFixedString
{
public:
    BSPSysSimpleColorModifier(const char* name, const NiColorA& color1, const NiColorA& color2, const NiColorA& color3,
                              float fadeInEnd, float fadeOutStart, float color1End, float color2Start, float color2End,
                              float color3Start) throw();

    NiColorA color1;
    NiColorA color2;
    NiColorA color3;
    float fadeInEnd;
    float fadeOutStart;
    float color1End;
    float color2Start;
    float color2End;
    float color3Start;
    bool initialized;
};

// src: RTTI (the vtable stored is BSPSysSimpleColorModifier's)
BSPSysSimpleColorModifier::BSPSysSimpleColorModifier(const char* pcName, const NiColorA& akColor1, const NiColorA& akColor2,
                                                     const NiColorA& akColor3, float afFadeInPct, float afFadeOutPct,
                                                     float afColor1EndPct, float afColor2StartPct, float afColor2EndPct,
                                                     float afColor3StartPct) throw()
    : BSPSysModifier_NiPSysModifier_ctor_BSFixedString(BSFixedString(pcName), 3000)
{
    this->color1 = akColor1;
    this->color2 = akColor2;
    this->color3 = akColor3;
    this->fadeInEnd = afFadeInPct;
    this->fadeOutStart = afFadeOutPct;
    this->color1End = afColor1EndPct;
    this->color2Start = afColor2StartPct;
    this->color2End = afColor2EndPct;
    this->color3Start = afColor3StartPct;
    initialized = false;
}
}   // namespace ns_BSPSysSimpleColorModifier_ctor_char

// @f4 0x1428c7460  bsshader/BSPSysSimpleColorModifier.cpp:245
namespace ns_BSPSysSimpleColorModifier_SetSystemPointer {
struct NiRTTI
{
    const char* name;                 // 0x00
    const NiRTTI* base;     // 0x08
};

class NiObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI();   // 0x10
};

struct NiParticleSystem
{
    char pad000[0x160];
    NiObject* m_spModelData;  // 0x160
};

extern NiRTTI NiMeshPSysData_ms_RTTI;

static inline int IsKindOf(const NiRTTI* rtti, NiObject* object)
{
    if (!object)
        return 0;
    for (const NiRTTI* r = object->GetRTTI(); r; r = r->base)
    {
        if (r == rtti)
            return 1;
    }
    return 0;
}

// src: RTTI (BSPSysSimpleColorModifier, virtual slot 44)
class BSPSysSimpleColorModifier
{
public:
    char pad00[0x20];
    NiParticleSystem* target;   // 0x20
    char pad28[0x78 - 0x28];
    uint8_t sourceIsKind;               // 0x78

    void SetSystemPointer();
};

void NiPSysModifier_SetSystemPointer(BSPSysSimpleColorModifier* modifier);

// Runs the base update, then records whether the target's color source is of the NiMeshPSysData_ms_RTTI kind.
void BSPSysSimpleColorModifier::SetSystemPointer()
{
    NiPSysModifier_SetSystemPointer(this);
    if (target)
        sourceIsKind = IsKindOf(&NiMeshPSysData_ms_RTTI, target->m_spModelData);
}
}   // namespace ns_BSPSysSimpleColorModifier_SetSystemPointer

// @f4 0x1428c74d0  bsshader/BSPSysSimpleColorModifier.cpp:67
namespace ns_BSPSysSimpleColorModifier_ctor {
struct BSPSysSimpleColorModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char bSetupSystem;
};
extern void* BSPSysSimpleColorModifier_vftable[];
void NiPSysModifier_ctor(BSPSysSimpleColorModifier* apThis);

BSPSysSimpleColorModifier* BSPSysSimpleColorModifier_ctor(BSPSysSimpleColorModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = BSPSysSimpleColorModifier_vftable;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->bSetupSystem = 0;
	return apThis;
}
}   // namespace ns_BSPSysSimpleColorModifier_ctor

// @f4 0x1428c7520  bsshader/BSPSysSimpleColorModifier.cpp:202
namespace ns_BSPSysSimpleColorModifier_EnsureUniqueMaterials {
struct NiRTTI
{
    const char* name;
    const NiRTTI* base;
    const NiRTTI* GetBaseRTTI() const { return base; }
};
extern NiRTTI NiMeshPSysData_ms_RTTI, NiPSysMeshUpdateModifier_ms_RTTI;
struct NiNode;
struct BSGeometry;
struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsObject();
    virtual NiNode* AsNode();
    virtual void* AsSwitch();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    template <class T> static T* DynamicCast(const NiRTTI* type, NiObject* object)
    {
        if (object && object->IsKindOf(type))
            return static_cast<T*>(object);
        return 0;
    }
    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* r = GetRTTI(); r; r = r->GetBaseRTTI())
            if (r == type)
                return true;
        return false;
    }
};
struct NiAVObject : NiObject
{
};
template <class T> struct NiPointer
{
    T* m_pObject;
    T* get() const { return m_pObject; }
    operator T*() const { return get(); }
};
struct BSShaderProperty
{
    char propertyState[0x58];
    NiPointer<BSShaderMaterial> material;
    BSShaderMaterial* GetMaterial() const { return material; }
};
extern void BSShaderProperty_SetMaterial(BSShaderProperty*, BSShaderMaterial*, bool);
struct BSGeometry : NiAVObject
{
    char geometryState[0x130];
    NiPointer<BSShaderProperty> shaderProperty;
    BSShaderProperty* GetShaderProperty() const { return shaderProperty; }
};
template <typename T> struct NiTObjectArray
{
    const T& operator[](unsigned int index) const { return m_pBase[index]; }
    unsigned short GetSize() const { return m_usESize; }
    void* vtable;
    T* m_pBase;
    unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
};

typedef NiTObjectArray<NiPointer<NiAVObject>> MeshArray;
struct NiNode : NiAVObject
{
    char nodeState[0x118];
    MeshArray m_kChildren;
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren[i]; }
    unsigned int GetChildCount() const { return m_kChildren.GetSize(); }
};
struct NiMeshPSysData : NiObject
{
    char dataState[0xc];
    unsigned short m_usVertices;
    unsigned short GetVertexCount() const { return m_usVertices; }
    NiAVObject* GetParticleMesh(unsigned int i) const { return m_spParticleMeshes.get()->GetAt(i); }
    char particleState[0x9a];
    NiPointer<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned int m_uiDefaultPoolSize;
    NiTObjectArray<MeshArray*> m_kPools;
    unsigned short GetNumPools() const { return m_kPools.GetSize(); }
    unsigned int GetPoolSize(unsigned int index) const { return m_kPools[index]->GetSize(); }
};
extern MeshArray* NiMeshPSysData_GetPool(NiMeshPSysData*, unsigned int);
struct NiPSysMeshUpdateModifier : NiObject
{
    char modifierState[0x28];
    MeshArray m_kMeshes;
    unsigned int GetMeshCount() const { return m_kMeshes.GetSize(); }
    NiAVObject* GetMesh(unsigned int j) const { return j < m_kMeshes.GetSize() ? m_kMeshes[j].get() : 0; }
};
struct ModifierEntry
{
    ModifierEntry* next;
    ModifierEntry* prev;
    NiPointer<NiObject> value;
    static NiPointer<NiObject>& GetNext(ModifierEntry*& p)
    {
        NiPointer<NiObject>& item = p->value;
        p = p->next;
        return item;
    }
};
struct NiParticleSystem
{
    char geometryState[0x160];
    NiPointer<NiMeshPSysData> data;
    void* particleState;
    ModifierEntry* head;
    ModifierEntry* tail;
    unsigned int count;
    unsigned int GetModifierCount() const { return count; }
    NiMeshPSysData* GetData() const { return data; }
    NiObject* GetModifierAt(unsigned int index) const
    {
        if (index < count)
        {
            unsigned int i = 0;
            for (ModifierEntry* p = head; p;)
            {
                NiObject* value = ModifierEntry::GetNext(p);
                if (i++ == index)
                    return value;
            }
        }
        return 0;
    }
};
struct CreateUniqueMaterialFunctor
{
    __forceinline int operator()(BSGeometry* geometry) const
    {
        BSShaderProperty* property = geometry->GetShaderProperty();
        if (property)
            BSShaderProperty_SetMaterial(property, property->GetMaterial(), true);
        return 0;
    }
};
// The recursive visit returns its control enum in a full integer register.
extern int BSVisit_TraverseScenegraphGeometries_CreateUniqueMaterialFunctor(NiAVObject*, CreateUniqueMaterialFunctor&);
static __forceinline int Visit(NiAVObject* object, CreateUniqueMaterialFunctor& visitor)
{
    int result = 0;
    if (!object)
        return 0;
    if (BSGeometry* geometry = object->AsGeometry())
    {
        return visitor(geometry);
    }
    else if (NiNode* node = object->AsNode())
    {
        unsigned int count = node->GetChildCount();
        for (unsigned int i = 0; i < count && result != 1; ++i)
            result = BSVisit_TraverseScenegraphGeometries_CreateUniqueMaterialFunctor(node->GetAt(i), visitor);
    }
    return result;
}
class BSPSysSimpleColorModifier
{
    char modifierState[0x20];
    NiPointer<NiParticleSystem> m_pkTarget;
    NiParticleSystem* GetTarget() const { return m_pkTarget; }

  protected:
    void EnsureUniqueMaterials();
};
// src: PC_PDB_2019 0x1428c7520
void BSPSysSimpleColorModifier::EnsureUniqueMaterials()
{
    NiMeshPSysData* data = NiObject::DynamicCast<NiMeshPSysData>(&NiMeshPSysData_ms_RTTI, GetTarget()->GetData());
    if (!data)
        return;
    CreateUniqueMaterialFunctor createMatFunctor;
    unsigned short poolCount = data->GetNumPools();
    for (unsigned int i = 0; i < poolCount; ++i)
    {
        unsigned int count = data->GetPoolSize(i);
        MeshArray* pool = NiMeshPSysData_GetPool(data, i);
        for (unsigned int j = 0; j < count; ++j)
        {
            Visit((*pool)[j], createMatFunctor);
        }
    }
    unsigned int modifierCount = GetTarget()->GetModifierCount();
    for (unsigned int i = 0; i < modifierCount; ++i)
    {
        NiObject* object = GetTarget()->GetModifierAt(i);
        if (NiPSysMeshUpdateModifier* modifier =
                NiObject::DynamicCast<NiPSysMeshUpdateModifier>(&NiPSysMeshUpdateModifier_ms_RTTI, object))
        {
            unsigned int count = modifier->GetMeshCount();
            for (unsigned int j = 0; j < count; ++j)
                Visit(modifier->GetMesh(j), createMatFunctor);
        }
    }
    int count = data->GetVertexCount();
    for (unsigned short i = 0; i < count; ++i)
        Visit(data->GetParticleMesh(i), createMatFunctor);
}
}   // namespace ns_BSPSysSimpleColorModifier_EnsureUniqueMaterials

// @f4 0x1428c7960  bsshader/BSPSysSimpleColorModifier.cpp:282
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysSimpleColorModifier_CreateObject();

void CreateNS_BSPSysSimpleColorModifier_Create(void)
{
    BSPSysSimpleColorModifier_CreateObject();
    return;
}

// @f4 0x1428c7970  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_CreateUniqueMaterialFunctor {
// src: PC_PDB_2019 0x1428c7970
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x138 - 0x8];
    BSShaderProperty* pShaderProperty; // +0x138
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};


class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};


namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

namespace {
struct CreateUniqueMaterialFunctor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->pShaderProperty;
        if (pProperty)
            pProperty->SetMaterial(pProperty->pMaterial, true);
        return BSVisit::kContinue;
    }
};
}

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<CreateUniqueMaterialFunctor>(NiAVObject*, CreateUniqueMaterialFunctor&);
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_CreateUniqueMaterialFunctor

// @f4 0x1428c7a50  bsshader/BSPSysSimpleColorModifier.cpp:189
namespace ns_CreateUniqueMaterialFunctor_operator_call {
struct Inner {
    char pad00[0x58];
    void* value;  // 58
};
struct Source {
    char pad00[0x138];
    Inner* inner;  // 138
};
void BSShaderProperty_SetMaterial(Inner* inner, void* value, bool flag);

// Runs BSShaderProperty_SetMaterial on the source's inner object (+0x138) when there is one; answers 0.
uint32_t CreateUniqueMaterialFunctor_operator_call(void* unused, Source* apGeometry)
{
    Inner* inner = apGeometry->inner;
    if (inner) {
        BSShaderProperty_SetMaterial(inner, inner->value, true);
    }
    return BSVisit::Continue;
}
}   // namespace ns_CreateUniqueMaterialFunctor_operator_call

// @f4 0x1428c7a80
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSPSysSimpleColorModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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

// @f4 0x1428c7b00  bsshader/BSPSysSimpleColorModifier.h:35
namespace ns_BSPSysSimpleColorModifier_GetRTTI {
class NiRTTI;
class BSPSysSimpleColorModifier;
extern const NiRTTI BSPSysSimpleColorModifier_ms_RTTI;

// src: RTTI identifies the receiver of BSPSysSimpleColorModifier_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPSysSimpleColorModifier_GetRTTI(const BSPSysSimpleColorModifier*)
{
    return &BSPSysSimpleColorModifier_ms_RTTI;
}
}   // namespace ns_BSPSysSimpleColorModifier_GetRTTI

// @f4 0x142b4fc40  bsshader/BSPSysSimpleColorModifier.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysSimpleColorModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSimpleColorModifier type by name.  src: STRING "BSPSysSimpleColorModifier"
void init_BSPSysSimpleColorModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysSimpleColorModifier_ms_RTTI, "BSPSysSimpleColorModifier", &NiPSysModifier_ms_RTTI);
}
