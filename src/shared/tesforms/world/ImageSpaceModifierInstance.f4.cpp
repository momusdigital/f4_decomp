// Functions of shared/tesforms/world/ImageSpaceModifierInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x140396450  shared/tesforms/world/ImageSpaceModifierInstance.cpp:85
namespace ns_ImageSpaceModifierInstanceForm_dtor {
class NiRefObject {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

template <class T>
struct NiPointer {
    ~NiPointer()
    {
        T* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            const long count = _InterlockedDecrement(&old->refCount);
            if (count == 0) {
                old->DeleteThis();
            }
        }
    }

    T* ptr;
};

class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    uint8_t unk08[0x38];
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstanceForm();

    NiPointer<NiRefObject> form;   // +0x40
};

extern BSSpinLock CrossFadeLock;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance;
extern ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance;

// src: RTTI (vtable ??_7ImageSpaceModifierInstanceForm@@6B@)
// Drops the form and forgets this instance in the two current-instance slots, under the instance lock.
ImageSpaceModifierInstanceForm::~ImageSpaceModifierInstanceForm()
{
    BSAutoLock<BSSpinLock> guard(CrossFadeLock);
    form.Reset();
    if (ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance == this) {
        ImageSpaceModifierInstanceForm_pCurrentCrossFadeInstance = 0;
    }
    if (ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance == this) {
        ImageSpaceModifierInstanceForm_pPreviousCrossFadeInstance = 0;
    }
}
}   // namespace ns_ImageSpaceModifierInstanceForm_dtor

// @f4 0x140396840  shared/tesforms/world/ImageSpaceModifierInstance.cpp:128
namespace ns_ImageSpaceModifierInstanceForm_Trigger_TESImageSpaceModifier {
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
static inline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_2;

// src: PC_PDB_2019 0x140396840
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::Trigger(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &tes_2->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_Trigger_TESImageSpaceModifier

// @f4 0x140396a70  shared/tesforms/world/ImageSpaceModifierInstance.cpp:178
namespace ns_ImageSpaceModifierInstanceForm_TriggerIfNotActive {
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
static __forceinline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
    virtual ~ImageSpaceModifierInstance();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void IsExpired();
    virtual void Apply();
    virtual void PrintInfo();
    virtual ImageSpaceModifierInstanceForm* GetInstanceForm();
    long refCount;
    char instanceData[0x1c];
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { unsigned count = _InterlockedDecrement(&refCount); if (!count) DeleteThis(); }
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier*, float, NiAVObject*);
    TESImageSpaceModifier *pImageSpaceMod, *pLastImageSpaceMod;
    float fLastStrength;
    NiAVObject* spLastTarget;
    float fTransitionTime;
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier*, float, NiAVObject*);
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static __forceinline void* operator new(size_t n) { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* tes_2;

static __forceinline bool IsActive(TESImageSpaceModifier* apMod) {
    for (InstanceList* node = &tes_2->modifiers; node; node = node->m_pkNext) {
        ImageSpaceModifierInstance* existing = node->m_item.ptr;
        if (existing && existing->GetInstanceForm() && existing->GetInstanceForm()->pImageSpaceMod == apMod)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140396a70
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::TriggerIfNotActive(
        TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceForm* instance = 0;
    if (apMod && !IsActive(apMod)) {
        instance = new ImageSpaceModifierInstanceForm(apMod, afStrength, apTarget);
        if (instance) {
            InstanceList entry = {instance, 0};
            InstanceList* tail = &tes_2->modifiers;
            while (tail->m_pkNext) tail = tail->m_pkNext;
            if (tail->m_item.ptr)
                tail->m_pkNext = new InstanceNode(entry);
            else
                tail->m_item = entry.m_item;
        }
    }
    return instance;
}
}   // namespace ns_ImageSpaceModifierInstanceForm_TriggerIfNotActive

// @f4 0x1403979a0  shared/tesforms/world/ImageSpaceModifierInstance.cpp:534
namespace ns_ImageSpaceModifierInstanceRB_ctor {

class NiObject
{
public:
    virtual ~NiObject();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    NiObject();

private:
    long refCount;
};



class NiAVObject : public NiObjectNET
{
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
};

class ImageSpaceModifierInstance : public NiObject
{
public:
    virtual ~ImageSpaceModifierInstance();

protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0.0f), flags(0)
    {}

private:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    uint32_t flags;
};

class __declspec(novtable) ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration)
    {}

private:
    float fDuration;
};

class ImageSpaceModData
{
public:
    struct DepthOfField
    {
        float strength, distance, range, vignetteRadius, vignetteStrength, mode;
    };

    float fadeAmount, fadeR, fadeG, fadeB;
    float blurRadius, doubleVisionStrength;
    float radiusBlurStrength, radiusBlurRampUp, radiusBlurStart, radiusBlurRampDown, radiusBlurDownStart;
    float radiusBlurCenterX, radiusBlurCenterY;
    DepthOfField depthOfField;
    float motionBlurStrength;
};

class ImageSpaceManager
{
public:
    static void GetRadialBlurCenterFromWorldBound(const NiBound& bound, NiPoint2& center);
};

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp
{
public:
    ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration, float afRampup,
        float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter);
    virtual ~ImageSpaceModifierInstanceRB();

private:
    ImageSpaceModData kData;
};

// src: PC_PDB_2019 0x1403979a0
ImageSpaceModifierInstanceRB::ImageSpaceModifierInstanceRB(float afStrength, NiAVObject* apTarget, float afDuration,
    float afRampup, float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter)
    : ImageSpaceModifierInstanceTemp(afStrength, apTarget, afDuration), kData()
{
    NiPoint2 kparams;
    if (apTarget)
        ImageSpaceManager::GetRadialBlurCenterFromWorldBound(apTarget->GetWorldBound(), kparams);

    kData.radiusBlurStrength = afStrength;
    kData.radiusBlurStart = afStart;
    kData.radiusBlurRampUp = afRampup;
    kData.radiusBlurRampDown = afRampdown;
    kData.radiusBlurDownStart = afDownStart;
    kData.radiusBlurCenterX = aCenter.x;
    kData.radiusBlurCenterY = aCenter.y;
}
}   // namespace ns_ImageSpaceModifierInstanceRB_ctor

// @f4 0x140397b70  shared/tesforms/world/ImageSpaceModifierInstance.cpp:576
namespace ns_ImageSpaceModifierInstanceRB_Trigger_NiAVObject {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}
extern __declspec(thread) unsigned etMemContextS;struct MemoryContext{unsigned old;MemoryContext(unsigned n):old(etMemContextS){etMemContextS=n;}~MemoryContext(){etMemContextS=old;}};
class NiPoint2{public:float x,y;NiPoint2():x(0),y(0){}};class ImageSpaceModifierInstanceRB{public:virtual void Delete(unsigned);virtual void Release();long refs;unsigned unk0c;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;
ImageSpaceModifierInstanceRB(float,NiAVObject*,float,float,float,float,float,const NiPoint2&);static void* operator new(size_t n){return Allocate(n);}static ImageSpaceModifierInstanceRB* Trigger(float,float,float,float,float,NiAVObject*,float);
void Add(){_InterlockedIncrement(&refs);}void Drop(){if(!_InterlockedDecrement(&refs))Release();}};
struct Smart{ImageSpaceModifierInstanceRB* ptr;Smart(){}Smart(ImageSpaceModifierInstanceRB* p):ptr(p){if(p){p->Add();ptr=p;}}};
typedef BSSimpleList<Smart> List; struct Node:List{Node(ImageSpaceModifierInstanceRB* p){new(&m_item)Smart(p);m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Manager{unsigned long long unk00;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;List list;};extern Manager* tes_2;
// src: PC_PDB_2019 0x140397b70
ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB::Trigger(float afStrength,float afRampup,float afStart,float afRampdown,float afDownStart,NiAVObject* apTarget,float afDuration){MemoryContext context(0x1f);ImageSpaceModifierInstanceRB* p=new ImageSpaceModifierInstanceRB(afStrength,apTarget,afDuration,afRampup,afStart,afRampdown,afDownStart,NiPoint2());if(p){p->Add();List* last=&tes_2->list;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item.ptr){last->m_pkNext=new Node(p);}else{p->Add();last->m_item.ptr=p;}p->Drop();}return p;}
}   // namespace ns_ImageSpaceModifierInstanceRB_Trigger_NiAVObject
