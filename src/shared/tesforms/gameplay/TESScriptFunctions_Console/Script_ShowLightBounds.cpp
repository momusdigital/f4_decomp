#include "f4_common.h"
#include "BSTArray.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"

class TESObjectREFR;
class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject() throw() {}
    uint8_t pad08[0x20];
    NiNode* m_parent; // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void vfunc03() {}
    virtual void vfunc04() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData() {}
    virtual void UpdateTransformAndBounds() {}
    virtual void UpdateTransforms() {}
    virtual void PreAttachUpdate() {}
    virtual void PostAttachUpdate() {}
    virtual void OnVisible() {}
    virtual void AttachChild() {}
    virtual void InsertChildAt() {}
    virtual void vfunc60() {}
    virtual void DetachChild(NiAVObject* apChild) throw(); // 0x1e8 (slot 61)
};

class BSFadeNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObj) throw();
    bool UpdateGeomArray(unsigned int auiFlags) throw();
};

class BSFixedString {
public:
    BSFixedString(const char* apData) throw();
    void* data;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : allocator(0), data(0), capacity(0) {}
    void Deallocate() throw();

    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class Script {
public:
    static bool ParseParameters(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        unsigned int& auiOffset,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        ...) throw();

    static bool ShowLightBounds(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

extern "C" int atexit(void (*)()) throw();
extern "C" void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern "C" void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde(NiAVObject*, void*) throw();
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883(NiAVObject*, void*) throw();

extern "C" NiAVObject* BSShaderManager_St;
extern "C" BSFixedString objname;
extern "C" unsigned int S38_TESScriptFunctions_Console;
extern "C" void atexit_Script_ShowLightBounds_objname();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* p) : p(p) {}
        bool operator!=(iterator const& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    BSTArray() throw() {
        BSTArrayBase_ctor(this);
    }

    ~BSTArray() throw() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool empty() const throw() { return this->size == 0; }
    iterator begin() const throw() { return iterator(empty() ? 0 : (T*)this->data); }
    iterator end() const throw() { return iterator(empty() ? 0 : (T*)this->data + this->size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct CollectNodesVisitor {
    BSScrapArray<NiAVObject*>* nodes;
};

struct AddBoundsVisitor {
    uint8_t dummy;
};

// src: PC_PDB_2019 0x1405193a0
bool Script::ShowLightBounds(
    SCRIPT_PARAMETER const* apParameters,
    char const* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    char param1[512];
    char param2[512];
    char param0[512];
    char input[512];

    param2[0] = '\0';
    param1[0] = '\0';
    param0[0] = '\0';
    input[0] = '\0';

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, input, param0, param1, param2)) {
        return false;
    }

    if (!(S38_TESScriptFunctions_Console & 1)) {
        S38_TESScriptFunctions_Console |= 1;
        new (&objname) BSFixedString("Debug Light Radius Geometry");
        atexit(&atexit_Script_ShowLightBounds_objname);
    }

    BSScrapArray<NiAVObject*> old;
    {
        CollectNodesVisitor visitor = { &old };
        BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde(BSShaderManager_St, &visitor);
    }

    for (BSScrapArray<NiAVObject*>::iterator it = old.begin(), itEnd = old.end(); it != itEnd; ++it) {
        NiAVObject* obj = *it;
        NiNode* parent = obj->m_parent;
        if (parent) {
            parent->DetachChild(obj);
            BSFadeNode* fadeNode = BSFadeNode::FindParentFadeNode(parent);
            if (fadeNode) {
                fadeNode->UpdateGeomArray((unsigned int)-1);
            }
        }
    }

    if (strcmp(input, "clear") != 0) {
        AddBoundsVisitor addVisitor = {};
        BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883(BSShaderManager_St, &addVisitor);
    }

    return true;
}
