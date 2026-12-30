// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "shared/IAnimationStreamWrite.h"
#include "BSFixedString.h"
#include "shared/RenderTargetManager.h"
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "Actor.h"
#include "shared/HandlePolicy.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSAnimationDBData.h"
#include "types/ActorKnowledge.h"
#include "types/HighProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/ClearDetectionStatesFunctor.h"
#include "types/BGSLocation.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/BGSAction.h"
#include "types/TESContainer.h"
#include "types/Script.h"
#include "types/BGSBaseAlias.h"
#include "types/MiddleLowProcessData.h"
#include "IAnimationGraphManagerHolder.h"
#include "enums/BSContainer.h"
#include "enums/BSGraphics.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "shared/BSSystemFile.h"

// @f4 0x1405186b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:4097
namespace ns_Script_TriggerPipboyEffect {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class PipboyManager {
public:
    void TriggerLargeBurst();
    void TriggerSmallBurst();
    void TriggerShudder();
    void TriggerVHold();
};

class NiPoint3 {
public:
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

class NiColor {
public:
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    float r, g, b;
};


namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& astrName);
    static void DisableAll(bool abDisable);
    static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    static bool Offscreen_QDebugMode();
    void Disable();
    void Enable(bool aUnhideGeometries);
    void Debug_HighlightFirstObjectInOffscreen3D();
    void MainScreen_ClearLights();
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);

    char pad0[0x53];
    bool postAA;
    char pad1[0x208 - 0x54];
    BSFixedString name;
};
}

namespace InterfaceStrings {
const BSFixedString& QExamineMenuItem3D();
const BSFixedString& QBookMenu();
}

extern void BSGraphics_RenderTargetManager_SaveRenderTargetToFile(RenderTargetManager* self, int aTarget, const char* apFilename, int eFormat, bool aSaveAlphaChannel);
extern bool Interface3D_Renderer_Debug_QEnablePreAA();
extern void Interface3D_Renderer_Debug_EnablePreAA(bool abValue);
extern bool Interface3D_Renderer_Debug_QEnablePostAA();
extern void Interface3D_Renderer_Debug_EnablePostAA(bool abValue);

struct Callback {
    const void* vtable;
    void* space[2];
    void* implementation;
};

extern char std_Func_impl_vftable_Interface3D;
extern unsigned int Interface3D_EnumerateRenderers(void* apFn, bool abEnabledOnly);

class Script;

namespace SettingHandlerMap {
void SettingUpdated(const Setting& arSetting);
}

extern void PipboyManager_TriggerVScan(PipboyManager* self);
extern void PipboyManager_TriggerFlicker(PipboyManager* self);
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern SettingT<INISettingCollection> bPipboyDisableFX;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405186b0
bool Script::TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                 ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char input[512], param0[512], param1[512], param2[512];
    input[0] = param0[0] = param1[0] = param2[0] = 0;
    if (apParameters &&
        !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         input, param0, param1, param2))
        return false;

    BSFixedString strparam0(param0);
    if (!strcmp(input, "burst")) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->TriggerLargeBurst();
    } else if (!strcmp(input, "smallburst")) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->TriggerSmallBurst();
    } else if (!strcmp(input, "vscan")) {
        PipboyManager_TriggerVScan(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    } else if (!strcmp(input, "shudder")) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->TriggerShudder();
    } else if (!strcmp(input, "vhold")) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->TriggerVHold();
    } else if (!strcmp(input, "flicker")) {
        PipboyManager_TriggerFlicker(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    } else if (!strcmp(input, "fx")) {
        bPipboyDisableFX.uValue.b = !bPipboyDisableFX.uValue.b;
        SettingHandlerMap::SettingUpdated(bPipboyDisableFX);
    } else if (!strcmp(input, "preaa")) {
        Interface3D_Renderer_Debug_EnablePreAA(!Interface3D_Renderer_Debug_QEnablePreAA());
    } else if (!strcmp(input, "postaa")) {
        Interface3D_Renderer_Debug_EnablePostAA(!Interface3D_Renderer_Debug_QEnablePostAA());
    } else if (!strcmp(input, "debug")) {
        if (!strcmp(param0, "small")) {
            int target = atoi(param1) ? atoi(param1) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(true, true, target);
        } else {
            int target = atoi(param0) ? atoi(param0) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, target);
        }
    } else if (!strcmp(input, "list")) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Interface3D Renderers:");
        Callback callback;
        callback.vtable = &std_Func_impl_vftable_Interface3D;
        callback.implementation = &callback;
        Interface3D_EnumerateRenderers(&callback, false);
    } else if (!strcmp(input, "enableall")) {
        Interface3D::Renderer::DisableAll(false);
    } else if (!strcmp(input, "disableall")) {
        Interface3D::Renderer::DisableAll(true);
    } else if (!strcmp(input, "dumphud")) {
        BSGraphics_RenderTargetManager_SaveRenderTargetToFile(&BSGraphics_gRenderTargetManager, 62, "hud_target.tga", BSGraphics::TEXTURE_FILE_FORMAT_TGA, true);
    } else if (!strcmp(input, "disable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(strparam0);
        if (renderer)
            renderer->Disable();
    } else if (!strcmp(input, "switch")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(strparam0);
        if (renderer) {
            bool postAA = !renderer->postAA;
            renderer->postAA = postAA;
            const char* name = renderer->name.QString();
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s is now rendering %s.", name, postAA ? "after AA" : "before AA");
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("usage: pip switch <renderername>");
        }
    } else if (!strcmp(input, "enable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(strparam0);
        if (renderer)
            renderer->Enable(false);
    } else if (!strcmp(input, "hl")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QExamineMenuItem3D());
        if (renderer)
            renderer->Debug_HighlightFirstObjectInOffscreen3D();
        else
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("couldn't find renderer");
    } else if (!strcmp(input, "testlight")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QBookMenu());
        float x = static_cast<float>(atof(param2));
        float y = static_cast<float>(atof(param1));
        float z = static_cast<float>(atof(param0));
        renderer->MainScreen_ClearLights();
        renderer->MainScreen_AddPointLight(NiPoint3(z, y, x), NiColor(1.0f, 1.0f, 1.0f), 650.0f, 4.0f);
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unknown pipboy command.");
    }
    return true;
}
}   // namespace ns_Script_TriggerPipboyEffect

// @f4 0x14051cae0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6755
namespace ns_Script_PickNextRefFunction {

// Whether console commands on this thread print their results.
extern __declspec(thread) bool Script_m_bSystemOutput;
// The reference last picked in the console on this thread.
extern __declspec(thread) TESObjectREFR* Script_pScopeRef;




// A counted pointer.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    // Takes over a count that was already taken on the object.
    struct Adopt {
        Adopt(T* apObject) : m_pObject(apObject) {}
        T* m_pObject;
    };
    NiPointer(const Adopt& aAdopted) : m_pObject(aAdopted.m_pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// The object a handle stands for, with one count held on it; null when it is gone.  The manager fills a smart
// pointer, which is one plain pointer in memory; the count it took is handed over to the returned smart pointer.
template <class T>
inline NiPointer<T> GetSmartPointer(BSPointerHandle<T>& arHandle)
{
    T* pObject = 0;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<T>&>(pObject));
    return typename NiPointer<T>::Adopt(pObject);
}

class Console {
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abBackwards);
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class ConsoleLog {
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }

    void PrintLine(const char* apFormat, ...);
};


void Script_PutNumericIDInFloat(int* apNumericID, float* apValue);

class Script {
public:
    static bool PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                    unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14051cae0
bool Script::PickNextRefFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                 TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                 unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> href = Console::PickNextRef(false);
    NiPointer<TESObjectREFR> spref(GetSmartPointer(href));
    if (Script_m_bSystemOutput && spref) {
        ConsoleLog::GetSingleton()->PrintLine("Selected Ref: %s (%08X)", spref->GetFormEditorID(), spref->GetFormID());
    }
    Script_pScopeRef = spref;
    int irefID = spref ? spref->GetFormID() : 0;
    Script_PutNumericIDInFloat(&irefID, &afReturnValue);
    return true;
}
}   // namespace ns_Script_PickNextRefFunction

// @f4 0x14051cbe0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6790
namespace ns_Script_PickNextActorFunction {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};



class Script;

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: uiFormID at 0x14, its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual const char* GetFormEditorID() const;   // slot 58 (+0x1d0)

    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x14 - 8];
    unsigned int uiFormID;                // 0x14
    char cFormData18[0x20 - 0x18];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Console::PickNextRef)
class Console
{
public:
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly) throw();
};

// src: PC_PDB_2019 (ConsoleLog::PrintLine)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...) throw();
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                              // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;                  // the thread's script runs from the console
extern __declspec(thread) TESObjectREFR* Script_pScopeRef;        // the thread's selected console reference
__declspec(noalias) void Script_PutNumericIDInFloat(const int& aiFormID, float& afResult) throw();   // returns a form as a script result

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Selects the next actor in the console, reports it when run from the console and returns it as the result.
// src: PC_PDB_2019 0x14051cbe0
bool Script::PickNextActorFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSPointerHandle<TESObjectREFR> href = Console::PickNextRef(true);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
    if (Script_m_bSystemOutput && spref)
    {
        ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const unsigned int uiFormID = spref->uiFormID;
        pLog->PrintLine("Selected Actor: %s (%08X)", spref->GetFormEditorID(), uiFormID);
    }
    Script_pScopeRef = spref;
    unsigned int uiFormID = 0;
    if (spref)
        uiFormID = spref->uiFormID;
    Script_PutNumericIDInFloat(uiFormID, afReturnValue);
    return true;
}
}   // namespace ns_Script_PickNextActorFunction

// @f4 0x140520230  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:3190
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Script_SetTargetRefractionFire {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    explicit BSScrapArray(unsigned count) { InitialReserve(Functor(this), count, sizeof(T)); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void Add(T object) {
        unsigned index = AddUninitialized(Functor(this), capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(object);
    }
};

class NiNode;
class BSTriShape;
class NiObject {
public:
    struct VTable {
        void* beforeIsNode[6];
        NiNode* (*IsNode)(NiObject*);
        void* beforeIsTriShape[3];
        BSTriShape* (*IsTriShape)(NiObject*);
    };
    const VTable* methods;
};
class NiAVObject : public NiObject {
public:
    char sceneState[0x100];
    unsigned long long m_uFlags;
    bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    char renderState[0x10];
};
class NiNode : public NiAVObject {
public:
    struct Children {
        void* allocator;
        NiAVObject** data;
    } m_kChildren;
    void DetachAllChildren();
};
class TESObjectREFR {
public:
    struct VTable {
        void* beforeGet3D[140];
        NiAVObject* (*Get3D)(TESObjectREFR*);
    };
    const VTable* methods;
};
class BSShaderUtil {
public:
    static void CombineObjects(NiNode*, BSScrapArray<BSTriShape*>&, unsigned, bool, unsigned);
};

class NiStream {
public:
    NiStream();
    virtual ~NiStream();
    void InsertObject(NiObject*);
    char streamState[0x6f8 - 8];
};

extern void BSTScatterTableBase_dtor_NiObjectNET(void* table);
struct BSStreamObjectRefMap {
    void* traits;
    char table[0x30];
    ~BSStreamObjectRefMap() { BSTScatterTableBase_dtor_NiObjectNET(table); }
    static void operator delete(void* object) { MemoryManager::Instance().Deallocate(object, false); }
};
class BSStream : public NiStream {
public:
    BSStream() { pObjectRefMap = 0; }
    virtual ~BSStream() { delete pObjectRefMap; pObjectRefMap = 0; }
    virtual bool Save(const char* apFileName);
    BSStreamObjectRefMap* pObjectRefMap;
    NiPointer<NiRefObject> spNodeReferences;
};
extern bool bon;

class Script {
public:
    static bool SetTargetRefractionFire(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                        Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x140520230
bool Script::SetTargetRefractionFire(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned& auiOffset) {
    if (apRefObject) {
        BSScrapArray<BSTriShape*> apShapes(4);
        NiAVObject* root = apRefObject->methods->Get3D(apRefObject);
        NiNode* node = root->TestFlag(14) ? root->methods->IsNode(root) : 0;
        for (unsigned i = 0; i < 4; ++i) {
            NiAVObject* child = node->m_kChildren.data[i];
            apShapes.Add(child->methods->IsTriShape(child));
        }
        node->DetachAllChildren();
        BSShaderUtil::CombineObjects(node, apShapes, 4, true, 0);
        BSStream s;
        s.InsertObject(node);
        s.Save("Data\\Meshes\\TestSave.nif");
        bon = !bon;
    }
    return true;
}
}   // namespace ns_Script_SetTargetRefractionFire
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405211f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:16984
namespace ns_Script_FindForm {
class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* QString() const;
};


class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0xc];
    uint32_t formID;
    uint8_t pad18[2];
    uint8_t formType;
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    // src: PC_PDB_2019 0x1405211f0
    static bool FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFmt, ...);
};
extern "C" ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct FormTypeInfo
{
    uint32_t formType;
    uint32_t pad;
    const char* name;
    uint8_t pad10[8];
};
extern "C" FormTypeInfo formEnumString[];

struct TableEntry
{
    BSFixedString name;
    TESForm* form;
    TableEntry* next;
};

class FormMap
{
public:
    uint8_t pad0[0xc];
    uint32_t m_size;
    uint8_t pad10[0x18];
    TableEntry* m_entries;

    struct Iterator
    {
        TableEntry* cur;
        TableEntry* end;
        __forceinline Iterator() : cur(0), end(0) {}
        __forceinline Iterator& operator++()
        {
            do
            {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }
        __forceinline bool operator!=(const TableEntry* p) const { return cur != p; }
    };

    __forceinline Iterator begin() const
    {
        Iterator it;
        if (m_entries)
        {
            it.cur = m_entries;
            it.end = m_entries + m_size;
        }
        while (m_entries && it.cur < it.end && !it.cur->next)
            ++it.cur;
        return it;
    }
    __forceinline TableEntry* end() const
    {
        return m_entries ? (m_entries + m_size) : 0;
    }
};
extern "C" FormMap* TESForm_pAllFormsByEditorID;

const char* BSstristr(const char* apHaystack, const char* apNeedle);

bool Script::FindForm(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pstring1[512];
    memset(pstring1, 0, sizeof(pstring1));
    char pstring2[512];
    memset(pstring2, 0, sizeof(pstring2));

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pstring1, pstring2))
        return false;

    FormMap* pMap = TESForm_pAllFormsByEditorID;
    if (pMap)
    {
        FormMap::Iterator it = pMap->begin();
        while (it != pMap->end())
        {
            BSFixedString editorID;
            TESForm* form = 0;
            if (it.cur)
            {
                editorID = it.cur->name;
                form = it.cur->form;
            }
            if ((pstring2[0] == 0 && BSstristr(editorID.QString(), pstring1)) ||
                (pstring2[0] != 0 && _stricmp(pstring1, formEnumString[form->formType].name) == 0 && BSstristr(editorID.QString(), pstring2)))
            {
                uint32_t id = form->formID;
                const char* s = editorID.QString();
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s %s(%08X)", formEnumString[form->formType].name, s, id);
            }
            ++it;
        }
    }
    return true;
}
}   // namespace ns_Script_FindForm

// @f4 0x140521b50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:2082
namespace ns_Script_ShowQuestVarsFunction {

class ConsoleLog { public: void PrintLine(const char* apFormat, ...); };
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog::pinstanceS

extern const char str_Stopped[];  // "Stopped"
extern const char str_Waiting_For_Stage[];  // "Waiting For Stage"
extern const char str_Waiting_For_Promotion[];  // "Waiting For Promotion"
extern const char str_Running[];  // "Running"
extern const char str_Enabled_but_not_running_or_waiting[];  // "Enabled (but not running or waiting)"
extern const char str_Quest_state[];  // "--- Quest state ----..."
extern const char str_Dormant[];  // " (Dormant)"
extern const char str_Yes[];  // "Yes"
extern const char str_No[];  // "No"
extern const char str_Enabled_s_s[];  // "Enabled?\t\t\t%s%s"
extern const char str_State_s[];  // "State:\t\t\t%s"
extern const char str_Current_stage_u[];  // "Current stage:\t%u"
extern const char str_Priority_u[];  // "Priority:\t\t%u"
extern const char str_empty[];  // ""

class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
    void OutputAliases();
    unsigned int GetCurrentStage();
    bool QStopping() const { return kFlags.bStopping; }
    bool QDormant() const { return kFlags.bDormant; }
    bool QEnabled() const { return kFlags.bEnabled; }
    bool QRunning() const { return QEnabled() && !QStopping() && !pPromoteTask; }
    char pad020[0xf4 - 0x20];
    struct QuestFlags { unsigned short bEnabled : 1; unsigned short bFlags1 : 6; unsigned short bStopping : 1; unsigned short bFlags8 : 6; unsigned short bDormant : 1; unsigned short bFlags15 : 1; } kFlags;   // +0xf4
    unsigned char ucPriority;           // +0xf6
    char pad0F7[0x2d0 - 0xf7];
    QueuedPromoteQuestTask* pPromoteTask;   // +0x2d0
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06();
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);   // +0x38
    };
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void V001();
        virtual void V002();
        virtual void V003();
        virtual void V004();
        virtual void V005();
        virtual void V006();
        virtual void V007();
        virtual void V008();
        virtual void V009();
        virtual void V010();
        virtual void V011();
        virtual void V012();
        virtual void V013();
        virtual void V014();
        virtual void V015();
        virtual void V016();
        virtual void V017();
        virtual void V018();
        virtual void V019();
        virtual void V020();
        virtual void V021();
        virtual void V022();
        virtual void V023();
        virtual void V024();
        virtual void V025();
        virtual void V026();
        virtual void V027();
        virtual void V028();
        virtual void V029();
        virtual void V030();
        virtual void V031();
        virtual void V032();
        virtual void V033();
        virtual void V034();
        virtual void V035();
        virtual void V036();
        virtual void V037();
        virtual void V038();
        virtual void V039();
        virtual void V040();
        virtual void V041();
        virtual void V042();
        virtual void V043();
        virtual void V044();
        virtual void V045();
        virtual void V046();
        virtual void V047();
        virtual void V048();
        virtual void V049();
        virtual void V050();
        virtual IObjectHandlePolicy* GetObjectHandlePolicy();   // +0x198
        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        volatile long uiRefCount;   // +0x08
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(0) { *this = arRhs; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pObject;
        if (pOld != arRhs.pObject)
        {
            T* pNew = arRhs.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class GameVM
{
public:
    char pad000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // +0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // GameVM::pinstanceS

void PrintPapyrusValues_lambda_deab2244(unsigned __int64 auiHandle, BSTSmartPointer<BSScript::IVirtualMachine>& arVM, const char* apScriptName, bool* apbResult);

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: dumps a quest's script variables and, unless a script name is given, its aliases and state.
// src: PC_PDB_2019 0x140521b50
bool Script::ShowQuestVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pQuest = 0;
    char spapyrusVarAndScriptName[512] = { 0 };
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest, spapyrusVarAndScriptName))
        return false;
    if (pQuest)
    {
        bool printHeader = spapyrusVarAndScriptName[0] != 0;
        BSTSmartPointer<BSScript::IVirtualMachine> pvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
        bool bOut;
        PrintPapyrusValues_lambda_deab2244(pvm->GetObjectHandlePolicy()->GetHandleForObject(pQuest->cFormType, pQuest), pvm, spapyrusVarAndScriptName, &bOut);
        if (!printHeader)
        {
            pQuest->OutputAliases();
            const char* pState = str_Stopped;
            if (pQuest->QStopping())
                pState = str_Waiting_For_Stage;
            else if (pQuest->pPromoteTask)
                pState = str_Waiting_For_Promotion;
            else if (pQuest->QRunning())
                pState = str_Running;
            else if (pQuest->QEnabled())
                pState = str_Enabled_but_not_running_or_waiting;
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Quest_state);
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Enabled_s_s, pQuest->QEnabled() ? str_Yes : str_No, pQuest->QDormant() ? str_Dormant : str_empty);
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_State_s, pState);
            ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            pLog->PrintLine(str_Current_stage_u, pQuest->GetCurrentStage());
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Priority_u, pQuest->ucPriority);
        }
    }
    return true;
}
}   // namespace ns_Script_ShowQuestVarsFunction

// @f4 0x140521eb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1990
namespace ns_Script_SetPapyrusVariable {

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
    BSFixedString(const char* apStr);
    BSFixedString& operator=(BSFixedString&& arRhs);
    ~BSFixedString();
};

class IObjectHandlePolicy
{
public:
    virtual void v0();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apSrcData) const;
};

struct ThreadScrapFunctionImpl
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void DeleteThis(bool abDealloc);
};

struct ThreadScrapFunction
{
    uint64_t storage[3];
    ThreadScrapFunctionImpl* pImpl;
    uint64_t pad20;

    ~ThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ThreadScrapFunctionImpl*>(this));
    }
};

class IVirtualMachine
{
public:
    volatile long uiRefCount;

    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void ForEachObject(uint64_t auiHandle, const ThreadScrapFunction& arFunc);
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct GameVM
{
    uint8_t pad0[0xb0];
    IVirtualMachine* spVM;
};

extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct SmartVM
{
    IVirtualMachine* ptr;
    SmartVM(IVirtualMachine* apVM) : ptr(0)
    {
        if (apVM)
        {
            ptr = apVM;
            _InterlockedIncrement(&apVM->uiRefCount);
        }
    }
    SmartVM(const SmartVM& arOther) : ptr(arOther.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~SmartVM()
    {
        IVirtualMachine* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

struct SetPapyrusVarFunctor
{
    SmartVM spVM;
    BSFixedString kVarName;
    const char* pVarValue;
};

extern "C" void BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(ThreadScrapFunction* apOut, const SetPapyrusVarFunctor* apFunctor);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);

    // src: PC_PDB_2019 0x140521eb0
    static bool SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140521eb0
bool Script::SetPapyrusVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    if (apRefObject)
    {
        char pvarnameA[512] = { 0 };
        char pvarvalueA[512] = { 0 };

        bResult = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pvarnameA, pvarvalueA);
        if (bResult && pvarnameA[0] && pvarvalueA[0])
        {
            SmartVM spVM(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
            IObjectHandlePolicy* pPolicy = spVM.ptr->GetObjectHandlePolicy();
            uint32_t uiFormType = apRefObject->cFormType;
            uint64_t uiHandle = pPolicy->GetHandleForObject(uiFormType, apRefObject);

            SetPapyrusVarFunctor kfunctor = { spVM, BSFixedString(), pvarvalueA };
            char* pSuffix = strstr(pvarnameA, "_var");
            if (pSuffix)
                *pSuffix = '\0';
            kfunctor.kVarName = BSFixedString(pvarnameA);

            ThreadScrapFunction kFunc;
            BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(&kFunc, &kfunctor);
            spVM.ptr->ForEachObject(uiHandle, kFunc);
        }
    }

    return bResult;
}
}   // namespace ns_Script_SetPapyrusVariable

// @f4 0x1405227a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17998
#pragma push_macro("VF1")
namespace ns_Script_PlaceFurnTestFunction {
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
class Script;

#define VF1(n) virtual void vf##n();

class TESForm {
public:
  virtual ~TESForm();
  VF1(1) VF1(2) VF1(3) VF1(4) VF1(5) VF1(6) VF1(7) VF1(8)
  VF1(9) VF1(10) VF1(11) VF1(12) VF1(13) VF1(14) VF1(15) VF1(16)
  VF1(17) VF1(18) VF1(19) VF1(20) VF1(21) VF1(22) VF1(23) VF1(24)
  VF1(25) VF1(26) VF1(27) VF1(28) VF1(29) VF1(30) VF1(31) VF1(32)
  VF1(33) VF1(34) VF1(35) VF1(36) VF1(37) VF1(38) VF1(39) VF1(40)
  VF1(41) VF1(42) VF1(43) VF1(44) VF1(45) VF1(46) VF1(47) VF1(48)
  VF1(49) VF1(50) VF1(51) VF1(52) VF1(53) VF1(54) VF1(55) VF1(56)
  VF1(57)
  virtual const char *GetName();
  __forceinline const char *Name() throw() { return GetName(); }
  char pad08[0xc];
  unsigned formID;
  __forceinline unsigned GetFormID() const { return formID; }
  char pad18[2];
  unsigned char formType;
  char pad1b[5];
};

class TESObject : public TESForm {};

class TESFaction : public TESForm {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  __forceinline void Release() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      Release();
  }
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsFurniture() const throw();
  void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword) throw();
};

class Actor : public TESObjectREFR {
public:
  void AddFaction(TESFaction *apFaction, int aiRank) throw();
};

class BSExtraData {
public:
  char pad[0x18];
  TESForm *data;
};

class BGSDefaultObjectManager {
public:
  char pad[0xb98];
  TESObject *object;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

class ReferencePointer : public NiPointer<TESObjectREFR> {
public:
  explicit ReferencePointer(const ObjectHandle &handle) {
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(handle,
                                                                    *this);
  }
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
__forceinline ConsoleLog *GetLog() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }

extern TESObjectREFR *pPlayer_2;
extern ObjectHandle Console_hPickRef;
extern const char str_PlaceFurnitureTest_the_default_Furniture[];
extern const char str_Furniture_Tester_cannot_use_s_08x_becaus[];
extern const char str_The_NPC_s_08x_was_created_as_a_ref_s_08x[];
extern const char str_Please_select_or_PRID_the_furniture_ref[];
extern const char str_PlaceFurnitureTest_the_parameter_s_08x_s[];
extern float real_3f800000;

extern bool Script_ParseParameters(const SCRIPT_PARAMETER *arg0, const char *arg1,
                          unsigned &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6,
                          ...) throw();
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern ObjectHandle ScriptUtil_PlaceAtMeFunctionBase_int(TESObjectREFR *apPlaceAtRef,
                                  TESObject *apObject, int aiCount,
                                  int aiDistance, int aiDirection,
                                  float afHealthPerc,
                                  bool abForcePersist) throw();
extern BSExtraData *TESObjectREFR_GetExtraData(const TESObjectREFR *self,
                                  unsigned char aType) throw();

class Script {
public:
  static bool PlaceFurnTestFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1405227a0
bool Script::PlaceFurnTestFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESObject *pitem = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &pitem))
    return false;
  if (!pitem) {
    pitem = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().object;
    if (!pitem) {
      GetLog()->PrintLine(str_PlaceFurnitureTest_the_default_Furniture);
      return true;
    }
  }
  if (pitem->formType == 0x2d) {
    ObjectHandle handle = Console_hPickRef;
    ReferencePointer sptarget(handle);
    if (sptarget.ptr) {
      if (sptarget.ptr->IsFurniture()) {
        ReferencePointer spplacedref(
            ScriptUtil_PlaceAtMeFunctionBase_int(pPlayer_2, pitem, 1, 0, 0, real_3f800000, false));
        if (spplacedref.ptr) {
          Actor *actor = spplacedref.ptr->formType == 0x41
                             ? static_cast<Actor *>(spplacedref.ptr)
                             : 0;
          if (actor) {
            actor->SetLinkedRef(sptarget.ptr, 0);
            BSExtraData *extra = TESObjectREFR_GetExtraData(sptarget.ptr, 0x21);
            if (extra) {
              TESForm *faction = extra->data;
              if (faction && faction->formType == 0xe)
                actor->AddFaction(static_cast<TESFaction *>(faction), 10);
              else {
                unsigned formID = sptarget.ptr->GetFormID();
                ConsoleLog *log = GetLog();
                log->PrintLine(str_Furniture_Tester_cannot_use_s_08x_becaus, sptarget.ptr->Name(), formID);
              }
            }
            afReturnValue = 1.0f;
          } else {
            {
              unsigned itemID = pitem->GetFormID();
              unsigned placedID = spplacedref.ptr->GetFormID();
              ConsoleLog *log = GetLog();
              log->PrintLine(str_The_NPC_s_08x_was_created_as_a_ref_s_08x, pitem->Name(), itemID,
                             spplacedref.ptr->Name(), placedID);
            }
          }
        } else {
          {
            unsigned formID = pitem->GetFormID();
            ConsoleLog *log = GetLog();
            log->PrintLine("The NPC %s (%08x) failed to instantiate.",
                           pitem->Name(), formID);
          }
        }
      } else {
        {
          unsigned formID = sptarget.ptr->GetFormID();
          ConsoleLog *log = GetLog();
          log->PrintLine("The target ref %s (%08x) is not furniture.",
                         sptarget.ptr->Name(), formID);
        }
      }
    } else {
      GetLog()->PrintLine(str_Please_select_or_PRID_the_furniture_ref);
    }
    return true;
  }
  {
    unsigned formID = pitem->GetFormID();
    ConsoleLog *log = GetLog();
    log->PrintLine(str_PlaceFurnitureTest_the_parameter_s_08x_s, pitem->Name(), formID);
  }
  return true;
}
}   // namespace ns_Script_PlaceFurnTestFunction
#pragma pop_macro("VF1")

// @f4 0x140523c40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:8855
namespace ns_Script_DumpTexturePalette {
extern const char *BSFixedString_QString(const BSFixedString *);

struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct Texture {
  char pad[0x3d];
  unsigned char uiDegradeLevel;
};
class NiTexture : public NiObject {
public:
  BSFixedString name;
  char pad[0x10];
  NiTexture *next;
  char pad2[0x8];
  Texture *rendererData;
};
extern const char *NiTexture_GetFormatString(const NiTexture *);
extern NiTexture *NiTexture_ms_pkHead;
extern NiRTTI NiTexture_ms_RTTI;
extern char BSGraphics_gRenderer;
extern void BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer(void *, void *, unsigned &, unsigned &);

class TESForm;
struct FormMethods {
  void *formOperations[58];
  const char *(*GetFormEditorID)(const TESForm *);
};
class TESForm {
public:
  FormMethods *methods;
};
class TESWorldSpace : public TESForm {};
class TES {
public:
  char pad[0x48];
  int gridX;
  int gridY;
  char pad2[0x8];
  TESForm *interiorCell;
};
extern TES *tes_2;
extern TESWorldSpace *TES_GetWorldSpace(const TES *);

struct MemoryManager {
  void UpdateInitState(unsigned *);
  ScrapHeap *GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static ScrapHeap *currentHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
}
struct ScrapString {
  char *data;
  ScrapString() {
    data = static_cast<char *>(currentHeap()->Allocate(512, 8));
    data[0] = 0;
  }
  void release() { currentHeap()->Deallocate(data); }
};

struct BSSystemFile {
  unsigned state;
  void *file;
  ~BSSystemFile();
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
};
extern void BSSystemFile_ctor_char(BSSystemFile *, const char *, int, int, bool,
                          unsigned __int64, bool);
extern void BSSystemFile_dtor(BSSystemFile *);
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, unsigned __int64,
                         unsigned __int64 &);
inline BSSystemFile::~BSSystemFile() { BSSystemFile_dtor(this); }

extern int FormatTextBuffer(char *, size_t, const char *, ...);

class Script;
extern bool Script_ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned &,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, ...);

class Script {
public:
  static bool DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                 const char *apCompiledParams,
                                 TESObjectREFR *apRefObject,
                                 TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals,
                                 double &afReturnValue,
                                 unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140523c40
bool Script::DumpTexturePalette(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams,
                                TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals,
                                double &afReturnValue, unsigned &auiOffset) {
  ScrapString input;
  if (apParameters &&
      !Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &input)) {
    input.release();
    return false;
  }
  if (!input.data[0]) {
    if (tes_2->interiorCell) {
      FormatTextBuffer(input.data, 512, "%s-INT-%s.txt", "TexDump",
                       tes_2->interiorCell->methods->GetFormEditorID(
                           tes_2->interiorCell));
    } else {
      TESWorldSpace *world = TES_GetWorldSpace(tes_2);
      if (world) {
        int y = tes_2->gridY;
        int x = tes_2->gridX;
        FormatTextBuffer(input.data, 512, "%s-%s.%i.%i.txt", "TexDump",
                         world->methods->GetFormEditorID(world), x, y);
      } else {
        FormatTextBuffer(input.data, 512, "%s-UNKNOWN.txt", "TexDump");
      }
    }
    if (!input.data[0]) {
      const char *src = "TexDump.txt";
      char *dst = input.data;
      while ((*dst++ = *src++))
        ;
    }
  }
  BSSystemFile outfile;
  BSSystemFile_ctor_char(&outfile, input.data, ::BSSystemFile::AM_WRONLY, ::BSSystemFile::OM_CREAT, false, 0, false);
  input.release();
  if (!(outfile.state & 0x3fffffff)) {
    NiPointer<NiTexture> pLargestTex[3000];
    memset(pLargestTex, 0, sizeof(pLargestTex));
    for (NiTexture *tex = NiTexture_ms_pkHead; tex; tex = tex->next) {
      if (tex->rendererData) {
        __int64 slot = -1;
        int n = 0;
        size_t idx = 0;
        do {
          if (slot != -1)
            break;
          if (!pLargestTex[idx].ptr)
            slot = idx;
          idx++;
        } while (++n < 3000);
        if (slot != -1) {
          for (__int64 j = 2999; j > slot; j--)
            pLargestTex[j] = pLargestTex[j - 1];
          pLargestTex[slot] = tex;
        }
      }
    }
    int i = 0;
    NiPointer<NiTexture> *entry = pLargestTex;
    for (; i < 3000; i++, entry++) {
      NiTexture *tex = entry->ptr;
      if (!tex)
        continue;
      char ptextext[260];
      bool rendered = false;
      bool source = false;
      for (const NiRTTI *rtti = tex->GetRTTI(); rtti; rtti = rtti->base) {
        if (rtti == &NiTexture_ms_RTTI) {
          source = true;
          break;
        }
      }
      if (source) {
        const char *path = BSFixedString_QString(&tex->name);
        if (!path || !*path)
          path = BSFixedString_QString(&tex->name);
        if (path && *path)
          strcpy_s(ptextext, 260, path);
        else
          strcpy_s(ptextext, 260, "UNNAMED SOURCE TEXTURE");
      } else {
        rendered = true;
        const char *path = BSFixedString_QString(&tex->name);
        if (path && *path)
          FormatTextBuffer(ptextext, 260, "RENDERED_TEXTURE (%s)", path);
        else
          FormatTextBuffer(ptextext, 260, "RENDERED_TEXTURE (none)");
      }
      _strlwr_s(ptextext, 260);
      const char *category = "SYSTEM";
      if (!rendered) {
        if (strstr(ptextext, "\\armor\\") || strstr(ptextext, "\\actors\\") ||
            strstr(ptextext, "\\pipboy3000\\") || strstr(ptextext, "\\weapons\\") ||
            strstr(ptextext, "\\decals\\") || strstr(ptextext, "\\projectiles\\"))
          category = "ACTOR";
        else if (strstr(ptextext, "\\fonts\\") || strstr(ptextext, "\\interface\\"))
          category = "MENUS";
        else if (strstr(ptextext, "\\effects\\") || strstr(ptextext, "\\gore\\"))
          category = "EFFECTS";
        else if (strstr(ptextext, "\\sky\\"))
          category = "SKY";
        else if (strstr(ptextext, "textures\\terrain\\"))
          category = "LOD";
        else
          category = !strstr(ptextext, "\\water\\") ? "MISCREF" : "WATER";
      }
      const char *format = NiTexture_GetFormatString(tex);
      unsigned levels = tex->rendererData->uiDegradeLevel;
      unsigned ulscratch = 0;
      unsigned uiw, uih;
      BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer(&BSGraphics_gRenderer, tex->rendererData, uiw, uih);
      char buf[512];
      FormatTextBuffer(buf, 512,
                       "%d:\t%s\t%s\t%ux%u\t%u\t%s\trefcount %u\t%u\t%s\r\n",
                       i + 1, category, ptextext, uiw, uih, ulscratch, format,
                       tex->m_uiRefCount - 1, levels,
                       tex->GetRTTI()->name);
      unsigned __int64 written;
      outfile.setStatus(
          BSSystemFile_DoWrite(&outfile, buf, strlen(buf) + 1, written));
    }
  }
  return true;
}
}   // namespace ns_Script_DumpTexturePalette

// @f4 0x140524370  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9095
namespace ns_Script_DumpModelMap {

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);

    static bool DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                             TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                             unsigned int& auiOffset);
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class NiBinaryStream
{
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();

    size_t PutS(const char* apString);

protected:
    uint64_t m_uiAbsoluteCurrentPos;
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };

    enum AccessMode
    {
        AM_READ = 0,
        AM_WRITE = 1
    };

    enum OpenMode
    {
        OM_OPEN_EXISTING = 0,
        OM_OPEN_ALWAYS = 1,
        OM_CREATE_ALWAYS = 2
    };

    BSSystemFile(const char* apPath, AccessMode aeAccessMode, OpenMode aeOpenMode, bool abSynchronous, size_t auiBufferSize,
                 bool abNoCache);
    ~BSSystemFile();

    ErrorCode Write(const void* apBuffer, size_t auiSize, size_t& auiWritten)
    {
        ErrorCode eErrorCode = DoWrite(apBuffer, auiSize, auiWritten);
        m_uiState = (m_uiState & 0x80000000) | eErrorCode;
        return eErrorCode;
    }

private:
    ErrorCode DoWrite(const void* apBuffer, size_t auiSize, size_t& auiWritten) const;

    unsigned int m_uiState; // the last error code below the top bit, which is a flag
    void* m_hFile;
};



typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

class ModelLoader
{
public:
    void OutputModelMapContents(NiBinaryStream* apStream, unsigned int auiFlags);
};

class BSFaceGenManager;

namespace BSFaceGenDB
{
    void OutputCaches(NiBinaryStream* apStream);
}

namespace BGSBtrDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

namespace BGSBtoDB
{
    void OutputCache(NiBinaryStream* apStream, unsigned int auiFlags);
}

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;      // the model loader singleton
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager; // the face generation manager singleton

namespace
{
    // A stream that buffers what is written to it and writes it to a file.
    class OutputInfoStream : public NiBinaryStream
    {
    public:
        OutputInfoStream(const char* apFileName)
            : kFile(apFileName, BSSystemFile::AM_WRITE, BSSystemFile::OM_CREATE_ALWAYS, false, 0, false), uiBufferedBytes(0)
        {
        }

        virtual ~OutputInfoStream() { Flush(); }

        void Flush()
        {
            if (uiBufferedBytes)
            {
                size_t uiWritten = 0;
                kFile.Write(cBuffer, uiBufferedBytes, uiWritten);
                uiBufferedBytes = 0;
            }
        }

        char cBuffer[512];
        BSSystemFile kFile;
        unsigned int uiBufferedBytes;
    };

    // Writes one line per face generation model to a stream.
    class OutputFaceGenModelsToFile
    {
    public:
        OutputFaceGenModelsToFile(NiBinaryStream* apStream) : pStream(apStream) {}

        char cLine[520];
        NiBinaryStream* pStream;
    };
}

void BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(void* apModelMap, OutputFaceGenModelsToFile& arFunctor);

// src: PC_PDB_2019 0x140524370
bool Script::DumpModelMap(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                          TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                          unsigned int& auiOffset)
{
    char input[512];
    input[0] = '\0';
    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                         apScriptLocals, input))
        return false;

    char pfileName[260];
    BSsprintf(pfileName, sizeof(pfileName), "ModelDump%s.txt", input);
    OutputInfoStream outfile(pfileName);

    if (BSTSingletonSDMBase_pinstanceS_ModelLoader)
        BSTSingletonSDMBase_pinstanceS_ModelLoader->OutputModelMapContents(&outfile, 0);

    OutputFaceGenModelsToFile fileFunctor(&outfile);
    outfile.PutS("BSFaceGenModelMap contents\n");
    {
        // The model map (offset 0x34b8) and the lock that guards it (offset 0x34e0) are not in the shared headers yet.
        BSFaceGenManager* pManager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
        BSAutoReadLock kLock(*reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(pManager) + 0x34e0));
        BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(reinterpret_cast<char*>(pManager) + 0x34b8, fileFunctor);
    }

    outfile.PutS("BSFaceGenDB cache contents:\r\n");
    BSFaceGenDB::OutputCaches(&outfile);
    outfile.PutS("Terrain chunk cache contents:\r\n");
    BGSBtrDB::OutputCache(&outfile, 0);
    outfile.PutS("LOD object block cache contents:\r\n");
    BGSBtoDB::OutputCache(&outfile, 0);
    return true;
}
}   // namespace ns_Script_DumpModelMap

// @f4 0x1405245d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17572
namespace ns_Script_PerformActionFunction {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  unsigned int QLength() const throw();
};

class TESForm {
public:
  virtual void v00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v05();
  virtual void v06();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void v50();
  virtual void v51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual const char *GetFormEditorID() const;
  char formData[0x1a - 8];
  unsigned char formType;
};
static inline const char *EditorIDOf(const TESForm *apForm) throw() {
  return apForm->GetFormEditorID();
}
static inline Actor *AsActor(TESForm *p) { return p->formType == 0x41 ? (Actor *)p : 0; }
class TESIdleForm;
class TESObjectREFR : public TESForm {};

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 0 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(unsigned value) : u(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
static inline ConsoleLog *GetConsole() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }

namespace BGSAnimationSystemUtils {
bool RunActionOnActor(Actor &arActor, TESActionData &arActionData,
                      bool abAllowActiveButReleasedRoots) throw();
}

class Script : public TESForm {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned int &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...) throw();
  static bool PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                    const char *apCompiledParams,
                                    TESObjectREFR *apRefObject,
                                    TESObjectREFR *apContainer,
                                    Script *apScript,
                                    ScriptLocals *apScriptLocals,
                                    float &afReturnValue,
                                    unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1405245d0
bool Script::PerformActionFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer,
                                   Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue,
                                   unsigned int &auiOffset) {
  BGSAction *paction = 0;
  unsigned uidata = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, &paction,
                       &uidata))
    return false;
  afReturnValue = 0;
  if (paction) {
    TESActionData actionData(ActionInput::Normal, apRefObject, paction, 0,
                             ActionInput::Data(uidata));
    Actor *pActor = apRefObject ? AsActor(apRefObject) : 0;
    if (pActor &&
        BGSAnimationSystemUtils::RunActionOnActor(*pActor, actionData, false)) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' succeeded with event '%s'",
                              paction->GetFormEditorID(), pEvent);
      afReturnValue = 1.0f;
    } else if (actionData.AnimEvent.QLength()) {
      const char *pEvent = actionData.AnimEvent.QString();
      GetConsole()->PrintLine("Action '%s' failed with event '%s'",
                              paction->GetFormEditorID(), pEvent);
    } else {
      GetConsole()->PrintLine("Action '%s' failed to find an event",
                               paction->GetFormEditorID());
    }
  }
  return true;
}
}   // namespace ns_Script_PerformActionFunction

// @f4 0x140526080  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1859
namespace ns_Script_ShowInventoryVarsFunction {
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);

struct BSAutoReadLock {
    BSReadWriteLock *pLock;
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T *pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            delete pOld;
    }
    BSTSmartPointer &operator=(T *apObject) {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *pObject;
};


class GameVM {
public:
    char pad00[0xb0];
    IVirtualMachine *pVM;
    char padb8[0x1e0 - 0xb8];
    HandlePolicy handlePolicy;
    static GameVM *GetSingleton();
};
extern GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;
inline GameVM *GameVM::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_GameVM; }

class BGSInventoryItem;
class TESBoundObject;

struct InventoryVarsFunctor {
    HandlePolicy &rPolicy;
    BSTSmartPointer<IVirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};
struct StackVarsFunctor {
    TESBoundObject *&rpObject;
    HandlePolicy &rPolicy;
    BSTSmartPointer<IVirtualMachine> &rspVM;
    char (&rBuffer)[0x200];
};

class BGSInventoryItem {
public:
    TESBoundObject *pObject;
    void *pStackData;
    static BGSInventoryItem &GetScratchItem();
};
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem();

struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem *begin() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
        BGSInventoryItem *end() const { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
        struct Iterator {
            BGSInventoryItem *ptr;
            explicit Iterator(BGSInventoryItem *p) : ptr(p) {}
            BGSInventoryItem &operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};

class TESObjectREFR {
public:
    char pad00[0xf8];
    BGSInventoryList *pInventoryList;
};

struct ContainerVisitor {
    BGSInventoryItem &rScratch;
    const InventoryVarsFunctor &rVisit;
};

extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self);
extern void TESContainer_ForEachContainerObject_lambda_4015a807(TESContainer *apContainer, const ContainerVisitor &arVisitor);
extern void BGSInventoryItem_ForEachStack_lambda_700a3085(BGSInventoryItem *apItem, const StackVarsFunctor &arVisit);

class Script;
extern bool Script_ParseParameters(const SCRIPT_PARAMETER *arg0, const char *arg1, unsigned int &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6, ...);

class Script {
public:
    static bool ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                          TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                          ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset);
};

// src: PC_PDB_2019 0x140526080
bool Script::ShowInventoryVarsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                       TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                       ScriptLocals *apScriptLocals, float &aReturnValue, unsigned &aOffset) {
    char papyrusVarAndScriptName[0x200] = "";
    if (apRefObject &&
        Script_ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals,
                      papyrusVarAndScriptName)) {
        BSTSmartPointer<IVirtualMachine> spvm;
        spvm = GameVM::GetSingleton()->pVM;
        InventoryVarsFunctor visit = {GameVM::GetSingleton()->handlePolicy, spvm, papyrusVarAndScriptName};
        BGSInventoryList *list = apRefObject->pInventoryList;
        if (list) {
            BSAutoReadLock lock(list->RWLock);
            for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
                BGSInventoryItem &item = *it;
                TESBoundObject *pObject = item.pObject;
                if (pObject) {
                    StackVarsFunctor stackVisit = {pObject, visit.rPolicy, visit.rspVM, visit.rBuffer};
                    BGSInventoryItem_ForEachStack_lambda_700a3085(&item, stackVisit);
                }
            }
        } else if (TESContainer *container = TESObjectREFR_HasContainer(apRefObject)) {
            ContainerVisitor v = {BGSInventoryItem_GetScratchItem(), visit};
            TESContainer_ForEachContainerObject_lambda_4015a807(container, v);
        }
    }
    return true;
}
}   // namespace ns_Script_ShowInventoryVarsFunction

// @f4 0x140526c00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12918
namespace ns_Script_ShowMenu {
// src: F03 script command ABI; target BSFixedString constructor/destructor symbols.
struct BSFixedString{const char* value;BSFixedString(const char*);~BSFixedString();};struct Manager{void UIMessageQueue_AddMessage(const BSFixedString&,unsigned);};extern Manager* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;extern bool Script_ParseParameters(void*,void*,unsigned*,void*,void*,void*,void*,...);
bool Script_ShowMenu(void* apParameters,void* apCompiledParams,void* apRefObject,void* apContainer,void* apScript,void* apScriptLocals,double* afReturnValue,unsigned* auiOffset){char movieName[0x104];if(!Script_ParseParameters(apParameters,apCompiledParams,auiOffset,apRefObject,apContainer,apScript,apScriptLocals,movieName))return false;Manager* manager=BSTSingletonSDMBase_pinstanceS_UIMessageQueue;manager->UIMessageQueue_AddMessage(BSFixedString(movieName),UIMT_SHOW);return true;}
}   // namespace ns_Script_ShowMenu

// @f4 0x14052a300  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18827
namespace ns_Script_DumpInputEnableLayers {
extern const char str_Force_enabled_controls[], str_NONE[], str_Layer_disabled_controls[];

struct DiagnosticRecord {
    uint32_t id;
    BSFixedString name;
    uint32_t firstKey;
    uint32_t secondKey;
};

struct QueueAllocator_BSTObjectArenaScrapAllocBase_ctor {
    QueueAllocator_BSTObjectArenaScrapAllocBase_ctor() throw();
    void* state;
};

template <class T>
struct DiagnosticBlock {
    T entries[32];
    DiagnosticBlock* next;
};

template <class T>
struct DiagnosticQueue {
    typedef DiagnosticBlock<T> Block;

    DiagnosticQueue() throw()
        : firstBlock(0), lastLink(&firstBlock), lastBlock(0),
          spareBlocks(0), back(0), front(0), count(0) {}

    QueueAllocator_BSTObjectArenaScrapAllocBase_ctor allocator;
    Block* firstBlock;
    Block** lastLink;
    Block* lastBlock;
    Block* spareBlocks;
    T* back;
    T* front;
    uint32_t count;
};

typedef DiagnosticQueue<BSFixedString> DiagnosticNames;

class ChunkQueue : public DiagnosticQueue<DiagnosticRecord> {
public:
    ~ChunkQueue() throw();
};

void BSInputEnableManager_GetAllActiveDisables(void*, ChunkQueue*, uint32_t*, uint32_t*) throw();
void BSInputEnableManager_UserEventFlagsToStrings(uint32_t, bool, DiagnosticNames*) throw();
void BSInputEnableManager_OtherEventFlagsToStrings(uint32_t, bool, DiagnosticNames*) throw();
void BSTObjectArena_ForEach_BSInputEnableManager(const ChunkQueue*, DiagnosticNames**) throw();
void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(DiagnosticNames*) throw();
void ConsoleLog_PrintLine(void*, const char*, ...) throw();
int FormatTextBuffer(char*, size_t, const char*, ...) throw();
const char* BSFixedString_QString(const BSFixedString*) throw();

extern int (*imp_strcat_s)(char*, size_t, const char*);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern const char str_empty_24[], str_empty_25[];

bool Script_DumpInputEnableLayers(const void*, const char*, void*, void*, void*, void*, double*, uint32_t*) {
    uint32_t uiforceEnabledInputUserFlags;
    uint32_t uiforceEnabledOtherFlags;
    ChunkQueue kactiveLayers;
    BSInputEnableManager_GetAllActiveDisables(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &kactiveLayers, &uiforceEnabledInputUserFlags, &uiforceEnabledOtherFlags);

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Force_enabled_controls);
    DiagnosticNames kconvertedFlags;
    BSInputEnableManager_UserEventFlagsToStrings(uiforceEnabledInputUserFlags, true, &kconvertedFlags);
    BSInputEnableManager_OtherEventFlagsToStrings(uiforceEnabledOtherFlags, true, &kconvertedFlags);

    char output[256];
    output[0] = 0;
    memset(output + 1, 0, sizeof(output) - 1);
    FormatTextBuffer(output, sizeof(output), str_empty_25);

    uint32_t remaining = kconvertedFlags.count;
    if (remaining) {
        DiagnosticNames::Block* block = kconvertedFlags.firstBlock;
        const BSFixedString* name = kconvertedFlags.front;
        const BSFixedString* end = block->entries + 32;
        bool first = true;
        do {
            --remaining;
            if (!first)
                imp_strcat_s(output, sizeof(output), str_empty_24);
            imp_strcat_s(output, sizeof(output), BSFixedString_QString(name));
            ++name;
            first = false;
            if (name >= end) {
                block = block->next;
                if (block) {
                    name = block->entries;
                    end = block->entries + 32;
                }
            }
        } while (remaining);
    } else {
        imp_strcat_s(output, sizeof(output), str_NONE);
    }
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, output);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Layer_disabled_controls);
    if (kactiveLayers.count > 0) {
        DiagnosticNames* scratchNames = &kconvertedFlags;
        BSTObjectArena_ForEach_BSInputEnableManager(&kactiveLayers, &scratchNames);
    }
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&kconvertedFlags);
    return true;
}
}   // namespace ns_Script_DumpInputEnableLayers

// @f4 0x14052e170  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17031
namespace ns_Script_StartPapyrusScriptProfile {

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

struct ScriptProfiler
{
    void GameScript_Profiler_RegisterScriptForProfile(const BSFixedString& scriptName);
};

struct ProfilerSource
{
    ScriptProfiler* GameVM_GetProfiler();
};

struct ConsoleLog
{
    void PrintLine(const char* message);
};

extern ProfilerSource* BSTSingletonSDMBase_pinstanceS_GameVM;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// src: STRING "StartPapyrusScriptProfile"
bool Cmd_StartPapyrusScriptProfile_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char pscriptName[0x200];
    memset(pscriptName, 0, sizeof(pscriptName));
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pscriptName))
        return false;
    ScriptProfiler* profiler = BSTSingletonSDMBase_pinstanceS_GameVM->GameVM_GetProfiler();
    if (profiler)
        profiler->GameScript_Profiler_RegisterScriptForProfile(BSFixedString(pscriptName));
    else
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Papyrus profiling is disabled - profile request ignored");
    return true;
}
}   // namespace ns_Script_StartPapyrusScriptProfile

// @f4 0x1405335a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1177
namespace ns_CalculateAliasFromString {
// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    unsigned int QLength() const;
    const char* QString() const;

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // the shared empty string
extern const char str_empty[];      // ""
void atexit_BSFixedString_QEmptyString_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

bool CalculateFormFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apLocals, TESForm*& arpForm);

extern TESQuest* Console_pScopeQuest;   // the quest console commands use when the text names none

namespace
{
// Finds the alias named by "Quest.Alias" (or just "Alias" on the default quest).
// src: PC_PDB_2019 0x1405335a0
bool CalculateAliasFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apScriptLocals, BGSBaseAlias*& arpOutAlias)
{
    TESQuest* pquestForm = Console_pScopeQuest;
    bool bFound = false;
    BSFixedString questName;
    BSFixedString aliasName;
    questName = QEmptyString();
    aliasName = apString;
    const char* pDot = strchr(apString, '.');
    if (pDot)
    {
        const unsigned int uiSize = (unsigned int)strlen(apString) + 1;
        MemoryManager::AutoScrapBuffer kBuffer(uiSize, 8);
        char* pCopy = static_cast<char*>(kBuffer.pPtr);
        strcpy_s(pCopy, uiSize, apString);
        pCopy[pDot - apString] = '\0';
        questName = pCopy;
        aliasName = pDot + 1;
    }
    if (questName.QLength())
    {
        TESForm* pForm = 0;
        if (CalculateFormFromString(questName.QString(), apScript, apScriptLocals, pForm) && pForm && pForm->cFormType == 0x50)   // a quest
            pquestForm = static_cast<TESQuest*>(pForm);
        else
            pquestForm = 0;
    }
    if (pquestForm)
    {
        arpOutAlias = pquestForm->GetAlias(aliasName);
        bFound = arpOutAlias != 0;
    }
    return bFound;
}
}
}   // namespace ns_CalculateAliasFromString

// @f4 0x140534330  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1880
namespace ns_TESScriptFunctions_Console_lambda_700a3085_operator_call {
extern char PrintPapyrusObjectsOnAliasToConsole_vftable;
extern char std_Func_impl_vftable_lambda_8698aa50;

// BSScript::IVirtualMachine: vptr@0, uiRefCount@8 (PDB size 16, BSIntrusiveRefCounted@8).
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    long uiRefCount;
};

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>: pPtr@0.
struct BSTSmartPointerVM
{
    IVirtualMachine* pPtr;
    BSTSmartPointerVM() : pPtr(0) {}
    BSTSmartPointerVM(const BSTSmartPointerVM& rhs)
    {
        pPtr = rhs.pPtr;
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->uiRefCount);
    }
    ~BSTSmartPointerVM()
    {
        IVirtualMachine* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
            delete ptr;
    }
};

// NiPointer<T> (shape from PC_PDB_2019 NiPointer<TESObjectREFR>, library L0582)
template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

struct ArStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* extraDataList;
    uint32_t unk20;
};

struct PrintItemHeader
{
    bool* headerPrinted;
    ArStack* arStack;
    void* capturedForm;
};

template<class T>
struct FuncImpl
{
    void* vtable;
    T functor;
    FuncImpl(void* vt, const T& f) : vtable(vt), functor(f) {}
};

// BSTThreadScrapFunction<void()>: std::function storage@0 (0x18), _Ptr@0x18, size 0x20.
void* ScrapHeap_Allocate(void* scrapHeap, uint64_t size, uint64_t alignment);

struct LocalBSTThreadScrapFunction
{
    void* storage00;
    void* storage08;
    void* storage10;
    void* pPtr;

    template<class T>
    LocalBSTThreadScrapFunction(T functor)
    {
        void* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t allocationSize = 0x28;
        uint32_t allocationAlignment = allocationSize - 0x20;
        FuncImpl<T>* impl = (FuncImpl<T>*)ScrapHeap_Allocate(scrapHeap, allocationSize, allocationAlignment);
        if (impl)
        {
            ::new (impl) FuncImpl<T>(&std_Func_impl_vftable_lambda_8698aa50, functor);
        }
        else
            impl = 0;
        pPtr = impl;
    }
    ~LocalBSTThreadScrapFunction()
    {
        if (pPtr)
            ((void(*)(void*, bool))(*(void***)pPtr)[4])(pPtr, pPtr != this);
    }
};

struct IAliasFunctor
{
    void* vtable;
    IAliasFunctor() { vtable = &PrintPapyrusObjectsOnAliasToConsole_vftable; }
};

struct AliasFunctor : IAliasFunctor
{
    LocalBSTThreadScrapFunction CallerHeader;
    BSTSmartPointerVM spVM;
    const char* PapyrusVarAndScriptName;

    template<class T>
    AliasFunctor(const BSTSmartPointerVM& vm, const char* name, T header)
        : CallerHeader(header), spVM(vm), PapyrusVarAndScriptName(name)
    {
    }
};

struct Lambda
{
    void* capturedForm;
    uint64_t unk08;
    BSTSmartPointerVM* spVM;
    const char* PapyrusVarAndScriptName;
};

void ExtraDataList_GetUniqueID(void* extraDataList, uint16_t* uniqueID, uint32_t* baseID);
uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t uniqueID, uint32_t baseID);
void PrintPapyrusValues_lambda_81934d21(uint64_t target, const BSTSmartPointerVM* vm, const char* name, void** printHeader);
void* ExtraDataList_GetOriginalReferenceHandle(void* extraDataList, void* handleOut);
bool TESObjectREFR_HasAlias(TESObjectREFR* reference);
void TESObjectREFR_ForEachAlias(TESObjectREFR* reference, IAliasFunctor* functor);

// Stands in for a check the release build compiles out: the game still zeroes the flag word of a conditional
// temporary on entry, which only a temporary inside such a dead condition leaves behind.
static inline bool TraceEnabled() { return false; }

// src: PC_PDB_2019 0x140534330
int TESScriptFunctions_Console_lambda_700a3085_operator_call(Lambda* lambda, ArStack* arStack)
{
    if (TraceEnabled() && NiPointer<TESObjectREFR>().m_pObject) {
    }
    bool headerPrinted;
    uint32_t uniqueID;
    void* capturedForm = lambda->capturedForm;
    auto printItemHeader = [&headerPrinted, arStack, capturedForm]() {
        headerPrinted = headerPrinted && (arStack != 0) && (capturedForm != 0);
    };
    uint32_t baseID;
    headerPrinted = false;
    *reinterpret_cast<uint16_t*>(&uniqueID) = 0;
    baseID = 0;

    ExtraDataList_GetUniqueID(arStack->extraDataList, reinterpret_cast<uint16_t*>(&uniqueID), &baseID);
    if ((uint16_t)uniqueID != 0)
    {
        uint64_t printTarget = GameScript_HandlePolicy_GetHandleForInventoryID((uint16_t)uniqueID, baseID);
        void* printHeaderPtr = &printItemHeader;
        PrintPapyrusValues_lambda_81934d21(printTarget, lambda->spVM, lambda->PapyrusVarAndScriptName, &printHeaderPtr);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    void* handlePtr = ExtraDataList_GetOriginalReferenceHandle(arStack->extraDataList, &handle);
    NiPointer<TESObjectREFR> sporiginalRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*)handlePtr, sporiginalRef);

    TESObjectREFR* originalRef = sporiginalRef.m_pObject;
    if (!originalRef)
        return BSContainer::Continue;

    if (TESObjectREFR_HasAlias(originalRef))
    {
        AliasFunctor aliasFunctor(*lambda->spVM, lambda->PapyrusVarAndScriptName, printItemHeader);
        TESObjectREFR_ForEachAlias(originalRef, &aliasFunctor);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_700a3085_operator_call

// @f4 0x140534e40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6834
namespace ns_TESScriptFunctions_Console_lambda_209a4227_operator_call {





template<int A, int B>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	H handle;
	BSPointerHandle(const BSPointerHandle& r) : handle(r.handle) {}
};


template<class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& ptr);
};

template<class A, class B>
struct BSTTuple
{
	A first;
	B second;
};


template<class T, class Alloc>
class BSTArray
{
public:
	void* data;
	template<class A, class B> unsigned int Add(A a, B b);
};

extern TESObjectREFR* pPlayer_2;

typedef BSTArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> >, BSScrapArrayAllocator> DistArray;

struct Lambda
{
	DistArray* pArray;
	int TESScriptFunctions_Console_lambda_209a4227_operator_call(BSPointerHandle<Actor>& ahActor) const;
};

// src: PC_PDB_2019 0x140534e40
int Lambda::TESScriptFunctions_Console_lambda_209a4227_operator_call(BSPointerHandle<Actor>& ahActor) const
{
	NiPointer<Actor> spactor;
	BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
	if (spactor)
	{
		pArray->Add(spactor->GetDistanceSqFromReference(pPlayer_2, false, false, true), ahActor);
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_209a4227_operator_call

// @f4 0x140535cb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18212
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESScriptFunctions_Console_lambda_b72aea2c_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The game's BSTArray over the scrap heap: the allocator, then the count.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiInitialCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiInitialCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (QBuffer()) {
            T* pItem = static_cast<T*>(QBuffer());
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
    void push_back(const T& aItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(QBuffer()) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
    }
};


class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetIndex() const { return m_uiRefCount >> 11; }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRef()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
        m_pObject = aPtr.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRef();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HANDLE {
};


template <class T, class MANAGER>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class BSTEventSinkBase {
public:
    virtual ~BSTEventSinkBase();
};

namespace {
    class ForceReloadLoadingTask;
}


class BGSLoadGameSubBuffer;
class ExtraDataList {
public:
    void SetSavedAnimation(const BGSLoadGameSubBuffer& arBuffer);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    // slot 143 (+0x478): fills the animation graph project paths to load for this reference
    virtual bool GetAnimationGraphProjects(bool abForceDefault, BSScrapArray<BSStaticStringT<260> >& arProjects);

    BSTEventSinkBase* pAnimGraphEventSink;      // 0x38
    BSTEventSinkBase* pInventoryEventSink;      // 0x40
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
    void* pKeywordFormBase;                     // 0x50
    void* pActorValueOwner;                     // 0x58
    uint8_t cReferenceData[0xa0];               // 0x60
    ExtraDataList* pExtraList;                  // 0x100
};

class Actor : public TESObjectREFR {
};
uint32_t Actor_GetProcessLevel(const Actor* apActor);

class BGSChangeFlags {
public:
    BGSChangeFlags(uint32_t auiFlags) : uiFlags(auiFlags) {}
    uint32_t uiFlags;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;                  // 0x8
    uint32_t uiBufferSize;          // 0x10
    uint32_t uiBufferPosition;      // 0x14
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aChangeFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    uint32_t uiFormID;              // 0x18
    uint32_t uiChangeFlags;         // 0x1c
    uint32_t uiDataLength;          // 0x20
    TESForm* pForm;                 // 0x28
};

class BGSSaveLoadManager {
public:
    uint8_t GetMinorVersion();
};
extern BGSSaveLoadManager* pSaveLoadManager;

class BGSLoadGameSubBuffer {
public:
    BGSLoadGameSubBuffer(BGSSaveFormBuffer& arBuffer);

    char* pBuffer;
};

class AnimationStreamSaveGame : public IAnimationStreamWrite {
public:
    AnimationStreamSaveGame(BGSSaveFormBuffer& arBuffer) : rBuffer(arBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveFormBuffer& rBuffer;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 3
};

class QueuedFile {
public:
    virtual ~QueuedFile();
    __forceinline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    void IncRef() { _InterlockedIncrement(&iRefCount); }

    uint8_t cTaskData[0x28];        // 0x8
    long iRefCount;                 // 0x30
    uint8_t cFileData[0x2c];        // 0x34
};

namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

class IAnimationGraphManagerLoadingTask : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
protected:
    IAnimationGraphManagerLoadingTask(const BSScrapArray<BSStaticStringT<260> >& arProjects, IO_TASK_PRIORITY aePriority);
public:
    virtual ~IAnimationGraphManagerLoadingTask();

    uint8_t cLoadData[0x2b0];       // 0x68
};

namespace {
    class ForceReloadLoadingTask : public IAnimationGraphManagerLoadingTask {
    public:
        ForceReloadLoadingTask(const BSScrapArray<BSStaticStringT<260> >& arProjects, Actor* apActor)
            : IAnimationGraphManagerLoadingTask(arProjects, IO_TASK_PRIORITY_LOW), pActor(apActor)
        {
            apActor->animGraphHolder.ClearAnimationGraphManager();
        }
        virtual ~ForceReloadLoadingTask();

        Actor* pActor;              // 0x318
    };
}

// One slot of the handle manager's table: the in-use and age bits, and the object.
struct HandleEntry {
    uint32_t iBits;
    BSHandleRefObject* pPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
template <class T, class MANAGER>
bool BSPointerHandleManagerInterface<T, MANAGER>::GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
{
    uint32_t uiHandle = arHandle.iHandle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge || arSmartPointerOut->GetIndex() != uiIndex) {
            arHandle.iHandle = 0;
            arSmartPointerOut = 0;
        }
    } else {
        arSmartPointerOut = 0;
    }
    return arSmartPointerOut != 0;
}

// The closure of the console command's lambda: everything is captured by reference.
struct ForceReloadAnimationsSaver {
    BGSSaveFormBuffer& rSaveBuffer;
    BSScrapArray<ForceReloadLoadingTask*>& rTasks;
    BSScrapArray<NiPointer<Actor> >& rActors;

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& arhActorHandle) const;
};

// src: PC_PDB_2019 0x140535cb0
BSContainer::ForEachResult ForceReloadAnimationsSaver::operator()(BSPointerHandle<Actor>& arhActorHandle) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arhActorHandle, spactor);
    if (spactor && Actor_GetProcessLevel(spactor) <= 1 && spactor->animGraphHolder.HasAnimationGraphManager()) {
        rSaveBuffer.uiBufferPosition = 0;
        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(spactor->cFormType);
        const BGSChangeFlags& changeFlags = BGSChangeFlags(0);
        uint32_t uiFormID = spactor->iFormID;
        rSaveBuffer.SetHeader(uiFormID, changeFlags, eFormType, pSaveLoadManager->GetMinorVersion());
        rSaveBuffer.pForm = spactor;
        AnimationStreamSaveGame saveStream(rSaveBuffer);
        spactor->animGraphHolder.SaveAnimationGraphManager(saveStream, true);
        BSScrapArray<BSStaticStringT<260> > projectsToLoad(2);
        if (spactor->GetAnimationGraphProjects(false, projectsToLoad)) {
            BGSLoadGameSubBuffer subBuffer(rSaveBuffer);
            spactor->pExtraList->SetSavedAnimation(subBuffer);
            ForceReloadLoadingTask* ptask = new ForceReloadLoadingTask(projectsToLoad, spactor);
            ptask->IncRef();
            rTasks.push_back(ptask);
            rActors.push_back(spactor);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b72aea2c_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140536500  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:20902
namespace ns_TESScriptFunctions_Console_lambda_37053430_operator_call {
// src: PC_PDB_2019 0x140536500
// A console command's per-stack lambda (Shared/TESForms/Gameplay/TESScriptFunctions_Console.cpp): adds each
// inventory stack of the source to the target reference and, when the stack was equipped and there is an actor,
// equips the item on the actor under the next stack id. Its real name is a compiler-generated lambda name.

extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager::uiinitFence
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton storage (cbuffer)
void MemoryManager_UpdateInitState(MemoryManager* apBuffer, unsigned int* apFence);   // MemoryManager::UpdateInitState

// src: PC_PDB_2019 (ExtraDataList; BSIntrusiveRefCounted count at +00)
class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
    }

    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (the reference policy of BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOther = arOther.pObject;
        if (pObject != pOther) {
            if (pOther)
                _InterlockedIncrement(&pOther->uiRefCount);
            T* pOld = pObject;
            pObject = pOther;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pObject;
};

class TESBoundObject;
class BGSEquipSlot;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (TBO_InstanceData; BSIntrusiveRefCounted count at +08)
class TBO_InstanceData {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            pData->DeleteThis(1);
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* pInstanceData;    // 08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds,
                     bool abApplyNow, bool abLocked);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;    // ActorEquipManager::pinstanceS

// src: modding community (BGSInventoryItem::Stack)
class BGSInventoryItemStack {
public:
    virtual ~BGSInventoryItemStack();

    volatile long uiRefCount;                   // 08
    BGSInventoryItemStack* pNextStack;          // 10
    BSTSmartPointer<ExtraDataList> spExtra;     // 18
    unsigned int uiCount;                       // 20
    unsigned short usFlags;                     // 24
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures, all by reference.
struct AddStackToRefLambda {
    TESObjectREFR*& rpTarget;       // 00
    TESBoundObject*& rpObject;      // 08
    Actor*& rpActor;                // 10
    unsigned int& ruiStackID;       // 18

    BSContainer::ForEachResult TESScriptFunctions_Console_lambda_37053430_operator_call(BGSInventoryItemStack& arStack) const
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = arStack.spExtra;
        unsigned int uiCount = arStack.uiCount;
        rpTarget->AddInventoryItem(rpObject, spExtra, uiCount, 0, 0, 0);
        if ((arStack.usFlags & 7) && rpActor) {
            BGSObjectInstance kInstance((TESForm*)rpObject, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(rpActor, kInstance, ruiStackID, 1, 0, false, false, true, false, false);
        }
        ++ruiStackID;
        return BSContainer::kContinue;
    }
};

// Takes the call operator's address so the inline body is emitted.
BSContainer::ForEachResult (AddStackToRefLambda::*pAddStackToRefCall)(BGSInventoryItemStack&) const = &AddStackToRefLambda::TESScriptFunctions_Console_lambda_37053430_operator_call;
}   // namespace ns_TESScriptFunctions_Console_lambda_37053430_operator_call

// @f4 0x140539400  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:725
namespace ns_TESScriptFunctions_Console_lambda_821bd9e7_operator_call {
struct BSFixedString;
struct ObjectTypeInfo;
struct PropertyInfo;
struct IFunction;
struct IndexArray;

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern const char* BSFixedString_QString(const BSFixedString* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_atonexit(void* data);
extern PropertyInfo* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo* obj, PropertyInfo* out,
                                              const BSFixedString* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* obj, BSFixedString* out, uint32_t index);
extern uint32_t SortedFind_BSFixedString_int(IndexArray* array, const BSFixedString* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(IndexArray* array, uint32_t index, int flag);
extern void TESScriptFunctions_Console_lambda_21844c15_operator_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo** arg2, uint32_t index,
                          const BSFixedString* name, void* arg5);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void* atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);
extern void BSFixedString_dtor(BSFixedString* str);

struct BSFixedString {
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* data;
};

struct IFunction {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct RefPtr {
    ~RefPtr() {
        IFunction* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->Release(1);
    }
    IFunction* ptr;
};

struct PropertyInfo {
    BSFixedString name;
    BSFixedString unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;
    RefPtr unk20;
    RefPtr unk28;
    uint32_t index;
    uint32_t unk34;
    BSFixedString unk38;
};

struct ObjectTypeInfo {
    virtual void Release(int flags) = 0;
    long refCount;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo* parent;
};

struct IndexArray {
    uint64_t unk00;
    uint64_t unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;
};

struct TypeInfoPtr {
    ObjectTypeInfo* ptr;
    ObjectTypeInfo* operator->() const { return ptr; }
    ObjectTypeInfo* get() const { return ptr; }
    operator ObjectTypeInfo*() const { return ptr; }
};
struct Context {
    const char* name;
    BSFixedString* matchName;
    ObjectTypeInfo** typeInfo;
    void* unk18;
    void* unk20;
    void* unk28;
    IndexArray* unk30;
    bool* unk38;
};

static inline void AssignRef(IFunction*& slot, IFunction* incoming)
{
    IFunction* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo(PropertyInfo* dest, const PropertyInfo* src)
{
    BSFixedString_operator_assign(&dest->name, &src->name);
    BSFixedString_operator_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef(dest->unk20.ptr, src->unk20.ptr);
    AssignRef(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_operator_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult { kStop = 0, kContinue = 1 };
ForEachResult TESScriptFunctions_Console_lambda_821bd9e7_operator_call(Context* context, BSFixedString* asPropertyName)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(asPropertyName);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue;
    }

    ObjectTypeInfo* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo kpropTypeInfo;
        BSFixedString_ctor(&kpropTypeInfo.name);
        BSFixedString_ctor(&kpropTypeInfo.unk08);
        kpropTypeInfo.index = 0xFFFFFFFF;
        kpropTypeInfo.unk10 = 0;
        kpropTypeInfo.found = 0;
        kpropTypeInfo.unk34 = 0;
        kpropTypeInfo.unk20.ptr = 0;
        kpropTypeInfo.unk28.ptr = 0;
        kpropTypeInfo.lo = 0;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&kpropTypeInfo.unk38, &BSFixedString_QEmptyString_empty);

        for (;;) {
            {
                PropertyInfo temp;
                PropertyInfo* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, asPropertyName, true);
                CopyPropertyInfo(&kpropTypeInfo, result);
            }

            ObjectTypeInfo* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || kpropTypeInfo.found != 0)
                break;
        }

        if (kpropTypeInfo.index != -1) {
            TESScriptFunctions_Console_lambda_21844c15_operator_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(kpropTypeInfo.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, asPropertyName, context->unk28)) {
                BSFixedString variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind_BSFixedString_int(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_821bd9e7_operator_call

// @f4 0x140539840  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:725
namespace ns_TESScriptFunctions_Console_lambda_bb6ebe36_operator_call {
struct BSFixedString;
struct ObjectTypeInfo;
struct PropertyInfo;
struct IFunction;
struct IndexArray;

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern const char* BSFixedString_QString(const BSFixedString* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_atonexit(void* data);
extern PropertyInfo* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo* obj, PropertyInfo* out,
                                              const BSFixedString* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* obj, BSFixedString* out, uint32_t index);
extern uint32_t SortedFind_BSFixedString_int(IndexArray* array, const BSFixedString* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(IndexArray* array, uint32_t index, int flag);
extern void TESScriptFunctions_Console_lambda_f1c41846_operator_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo** arg2, uint32_t index,
                          const BSFixedString* name, void* arg5);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void* atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);
extern void BSFixedString_dtor(BSFixedString* str);

struct BSFixedString {
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* data;
};

struct IFunction {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct RefPtr {
    ~RefPtr() {
        IFunction* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->Release(1);
    }
    IFunction* ptr;
};

struct PropertyInfo {
    BSFixedString name;
    BSFixedString unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;
    RefPtr unk20;
    RefPtr unk28;
    uint32_t index;
    uint32_t unk34;
    BSFixedString unk38;
};

struct ObjectTypeInfo {
    virtual void Release(int flags) = 0;
    long refCount;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo* parent;
};

struct IndexArray {
    uint64_t unk00;
    uint64_t unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;
};

struct TypeInfoPtr {
    ObjectTypeInfo* ptr;
    ObjectTypeInfo* operator->() const { return ptr; }
    ObjectTypeInfo* get() const { return ptr; }
    operator ObjectTypeInfo*() const { return ptr; }
};
struct Context {
    const char* name;
    BSFixedString* matchName;
    ObjectTypeInfo** typeInfo;
    void* unk18;
    void* unk20;
    void* unk28;
    IndexArray* unk30;
    bool* unk38;
};

static inline void AssignRef(IFunction*& slot, IFunction* incoming)
{
    IFunction* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo(PropertyInfo* dest, const PropertyInfo* src)
{
    BSFixedString_operator_assign(&dest->name, &src->name);
    BSFixedString_operator_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef(dest->unk20.ptr, src->unk20.ptr);
    AssignRef(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_operator_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult { kStop = 0, kContinue = 1 };
ForEachResult TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(Context* context, BSFixedString* asPropertyName)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(asPropertyName);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue;
    }

    ObjectTypeInfo* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo kpropTypeInfo;
        BSFixedString_ctor(&kpropTypeInfo.name);
        BSFixedString_ctor(&kpropTypeInfo.unk08);
        kpropTypeInfo.index = 0xFFFFFFFF;
        kpropTypeInfo.unk10 = 0;
        kpropTypeInfo.found = 0;
        kpropTypeInfo.unk34 = 0;
        kpropTypeInfo.unk20.ptr = 0;
        kpropTypeInfo.unk28.ptr = 0;
        kpropTypeInfo.lo = 0;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&kpropTypeInfo.unk38, &BSFixedString_QEmptyString_empty);

        for (;;) {
            {
                PropertyInfo temp;
                PropertyInfo* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, asPropertyName, true);
                CopyPropertyInfo(&kpropTypeInfo, result);
            }

            ObjectTypeInfo* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || kpropTypeInfo.found != 0)
                break;
        }

        if (kpropTypeInfo.index != -1) {
            TESScriptFunctions_Console_lambda_f1c41846_operator_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(kpropTypeInfo.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, asPropertyName, context->unk28)) {
                BSFixedString variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind_BSFixedString_int(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_bb6ebe36_operator_call

// @f4 0x140539c80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:725
namespace ns_TESScriptFunctions_Console_lambda_e531ef80_operator_call {
struct BSFixedString;
struct ObjectTypeInfo;
struct PropertyInfo;
struct IFunction;
struct IndexArray;

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern const char* BSFixedString_QString(const BSFixedString* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_atonexit(void* data);
extern PropertyInfo* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo* obj, PropertyInfo* out,
                                              const BSFixedString* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* obj, BSFixedString* out, uint32_t index);
extern uint32_t SortedFind_BSFixedString_int(IndexArray* array, const BSFixedString* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(IndexArray* array, uint32_t index, int flag);
extern void TESScriptFunctions_Console_lambda_92e73cb2_operator_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo** arg2, uint32_t index,
                          const BSFixedString* name, void* arg5);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void* atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);
extern void BSFixedString_dtor(BSFixedString* str);

struct BSFixedString {
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* data;
};

struct IFunction {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct RefPtr {
    ~RefPtr() {
        IFunction* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->Release(1);
    }
    IFunction* ptr;
};

struct PropertyInfo {
    BSFixedString name;
    BSFixedString unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;
    RefPtr unk20;
    RefPtr unk28;
    uint32_t index;
    uint32_t unk34;
    BSFixedString unk38;
};

struct ObjectTypeInfo {
    virtual void Release(int flags) = 0;
    long refCount;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo* parent;
};

struct IndexArray {
    uint64_t unk00;
    uint64_t unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;
};

struct TypeInfoPtr {
    ObjectTypeInfo* ptr;
    ObjectTypeInfo* operator->() const { return ptr; }
    ObjectTypeInfo* get() const { return ptr; }
    operator ObjectTypeInfo*() const { return ptr; }
};
struct Context {
    const char* name;
    BSFixedString* matchName;
    ObjectTypeInfo** typeInfo;
    void* unk18;
    void* unk20;
    void* unk28;
    IndexArray* unk30;
    bool* unk38;
};

static inline void AssignRef(IFunction*& slot, IFunction* incoming)
{
    IFunction* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo(PropertyInfo* dest, const PropertyInfo* src)
{
    BSFixedString_operator_assign(&dest->name, &src->name);
    BSFixedString_operator_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef(dest->unk20.ptr, src->unk20.ptr);
    AssignRef(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_operator_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult { kStop = 0, kContinue = 1 };
ForEachResult TESScriptFunctions_Console_lambda_e531ef80_operator_call(Context* context, BSFixedString* asPropertyName)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(asPropertyName);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue;
    }

    ObjectTypeInfo* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo kpropTypeInfo;
        BSFixedString_ctor(&kpropTypeInfo.name);
        BSFixedString_ctor(&kpropTypeInfo.unk08);
        kpropTypeInfo.index = 0xFFFFFFFF;
        kpropTypeInfo.unk10 = 0;
        kpropTypeInfo.found = 0;
        kpropTypeInfo.unk34 = 0;
        kpropTypeInfo.unk20.ptr = 0;
        kpropTypeInfo.unk28.ptr = 0;
        kpropTypeInfo.lo = 0;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&kpropTypeInfo.unk38, &BSFixedString_QEmptyString_empty);

        for (;;) {
            {
                PropertyInfo temp;
                PropertyInfo* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, asPropertyName, true);
                CopyPropertyInfo(&kpropTypeInfo, result);
            }

            ObjectTypeInfo* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || kpropTypeInfo.found != 0)
                break;
        }

        if (kpropTypeInfo.index != -1) {
            TESScriptFunctions_Console_lambda_92e73cb2_operator_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(kpropTypeInfo.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, asPropertyName, context->unk28)) {
                BSFixedString variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind_BSFixedString_int(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_e531ef80_operator_call

// @f4 0x14053a0c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:725
namespace ns_TESScriptFunctions_Console_lambda_1b052bf3_operator_call {
struct BSFixedString;
struct ObjectTypeInfo;
struct PropertyInfo;
struct IFunction;
struct IndexArray;

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern const char* BSFixedString_QString(const BSFixedString* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_atonexit(void* data);
extern PropertyInfo* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo* obj, PropertyInfo* out,
                                              const BSFixedString* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* obj, BSFixedString* out, uint32_t index);
extern uint32_t SortedFind_BSFixedString_int(IndexArray* array, const BSFixedString* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(IndexArray* array, uint32_t index, int flag);
extern void TESScriptFunctions_Console_lambda_74861679_operator_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo** arg2, uint32_t index,
                          const BSFixedString* name, void* arg5);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void* atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);
extern void BSFixedString_dtor(BSFixedString* str);

struct BSFixedString {
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* data;
};

struct IFunction {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct RefPtr {
    ~RefPtr() {
        IFunction* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->Release(1);
    }
    IFunction* ptr;
};

struct PropertyInfo {
    BSFixedString name;
    BSFixedString unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;
    RefPtr unk20;
    RefPtr unk28;
    uint32_t index;
    uint32_t unk34;
    BSFixedString unk38;
};

struct ObjectTypeInfo {
    virtual void Release(int flags) = 0;
    long refCount;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo* parent;
};

struct IndexArray {
    uint64_t unk00;
    uint64_t unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;
};

struct TypeInfoPtr {
    ObjectTypeInfo* ptr;
    ObjectTypeInfo* operator->() const { return ptr; }
    ObjectTypeInfo* get() const { return ptr; }
    operator ObjectTypeInfo*() const { return ptr; }
};
struct Context {
    const char* name;
    BSFixedString* matchName;
    ObjectTypeInfo** typeInfo;
    void* unk18;
    void* unk20;
    void* unk28;
    IndexArray* unk30;
    bool* unk38;
};

static inline void AssignRef(IFunction*& slot, IFunction* incoming)
{
    IFunction* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo(PropertyInfo* dest, const PropertyInfo* src)
{
    BSFixedString_operator_assign(&dest->name, &src->name);
    BSFixedString_operator_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef(dest->unk20.ptr, src->unk20.ptr);
    AssignRef(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_operator_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult { kStop = 0, kContinue = 1 };
ForEachResult TESScriptFunctions_Console_lambda_1b052bf3_operator_call(Context* context, BSFixedString* asPropertyName)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(asPropertyName);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue;
    }

    ObjectTypeInfo* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo kpropTypeInfo;
        BSFixedString_ctor(&kpropTypeInfo.name);
        BSFixedString_ctor(&kpropTypeInfo.unk08);
        kpropTypeInfo.index = 0xFFFFFFFF;
        kpropTypeInfo.unk10 = 0;
        kpropTypeInfo.found = 0;
        kpropTypeInfo.unk34 = 0;
        kpropTypeInfo.unk20.ptr = 0;
        kpropTypeInfo.unk28.ptr = 0;
        kpropTypeInfo.lo = 0;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&kpropTypeInfo.unk38, &BSFixedString_QEmptyString_empty);

        for (;;) {
            {
                PropertyInfo temp;
                PropertyInfo* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, asPropertyName, true);
                CopyPropertyInfo(&kpropTypeInfo, result);
            }

            ObjectTypeInfo* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || kpropTypeInfo.found != 0)
                break;
        }

        if (kpropTypeInfo.index != -1) {
            TESScriptFunctions_Console_lambda_74861679_operator_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(kpropTypeInfo.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, asPropertyName, context->unk28)) {
                BSFixedString variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind_BSFixedString_int(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1b052bf3_operator_call

// @f4 0x14053a500  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:725
namespace ns_TESScriptFunctions_Console_lambda_796055a1_operator_call {
struct BSFixedString;
struct ObjectTypeInfo;
struct PropertyInfo;
struct IFunction;
struct IndexArray;

extern void BSFixedString_ctor(BSFixedString* str);
extern void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern const char* BSFixedString_QString(const BSFixedString* str);
extern bool WildCard_Match(const char* candidate, const char* pattern, uint32_t flags);
extern void atexit_atonexit(void* data);
extern PropertyInfo* BSScript_ObjectTypeInfo_GetProperty(ObjectTypeInfo* obj, PropertyInfo* out,
                                              const BSFixedString* name, bool flag);
extern bool BSScript_ObjectTypeInfo_GetNameForVariable(ObjectTypeInfo* obj, BSFixedString* out, uint32_t index);
extern uint32_t SortedFind_BSFixedString_int(IndexArray* array, const BSFixedString* name, void* callback);
extern void CaseInsensitiveCompare();
extern void BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(IndexArray* array, uint32_t index, int flag);
extern void TESScriptFunctions_Console_lambda_1ff37b2e_operator_call(void* arg);
extern bool PrintPapyrusVariableToConsole(void* arg1, ObjectTypeInfo** arg2, uint32_t index,
                          const BSFixedString* name, void* arg5);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void* atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern void BSFixedString_ctor_2(BSFixedString* dest, const BSFixedString* src);
extern void BSFixedString_dtor(BSFixedString* str);

struct BSFixedString {
    ~BSFixedString() { BSFixedString_dtor(this); }
    const char* data;
};

struct IFunction {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct RefPtr {
    ~RefPtr() {
        IFunction* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->Release(1);
    }
    IFunction* ptr;
};

struct PropertyInfo {
    BSFixedString name;
    BSFixedString unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t found;
    RefPtr unk20;
    RefPtr unk28;
    uint32_t index;
    uint32_t unk34;
    BSFixedString unk38;
};

struct ObjectTypeInfo {
    virtual void Release(int flags) = 0;
    long refCount;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    ObjectTypeInfo* parent;
};

struct IndexArray {
    uint64_t unk00;
    uint64_t unk08;
    union { uint64_t unk10; struct { uint32_t lo; uint32_t hi; }; };
    uint32_t count;
};

struct TypeInfoPtr {
    ObjectTypeInfo* ptr;
    ObjectTypeInfo* operator->() const { return ptr; }
    ObjectTypeInfo* get() const { return ptr; }
    operator ObjectTypeInfo*() const { return ptr; }
};
struct Context {
    const char* name;
    BSFixedString* matchName;
    ObjectTypeInfo** typeInfo;
    void* unk18;
    void* unk20;
    void* unk28;
    IndexArray* unk30;
    bool* unk38;
};

static inline void AssignRef(IFunction*& slot, IFunction* incoming)
{
    IFunction* previous = slot;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}

static inline void CopyPropertyInfo(PropertyInfo* dest, const PropertyInfo* src)
{
    BSFixedString_operator_assign(&dest->name, &src->name);
    BSFixedString_operator_assign(&dest->unk08, &src->unk08);
    dest->unk10 = src->unk10;
    dest->found = src->found;
    AssignRef(dest->unk20.ptr, src->unk20.ptr);
    AssignRef(dest->unk28.ptr, src->unk28.ptr);
    dest->index = src->index;
    dest->unk34 = src->unk34;
    BSFixedString_operator_assign(&dest->unk38, &src->unk38);
}

enum ForEachResult { kStop = 0, kContinue = 1 };
ForEachResult TESScriptFunctions_Console_lambda_796055a1_operator_call(Context* context, BSFixedString* asPropertyName)
{
    if (context->name[0] != 0) {
        const char* matchText = BSFixedString_QString(context->matchName);
        const char* nameText = BSFixedString_QString(asPropertyName);
        if (!WildCard_Match(nameText, matchText, 0))
            return kContinue;
    }

    ObjectTypeInfo* typeInfo = *context->typeInfo;
    if (typeInfo)
        _InterlockedIncrement(&typeInfo->refCount);

    {
        PropertyInfo kpropTypeInfo;
        BSFixedString_ctor(&kpropTypeInfo.name);
        BSFixedString_ctor(&kpropTypeInfo.unk08);
        kpropTypeInfo.index = 0xFFFFFFFF;
        kpropTypeInfo.unk10 = 0;
        kpropTypeInfo.found = 0;
        kpropTypeInfo.unk34 = 0;
        kpropTypeInfo.unk20.ptr = 0;
        kpropTypeInfo.unk28.ptr = 0;
        kpropTypeInfo.lo = 0;

        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&kpropTypeInfo.unk38, &BSFixedString_QEmptyString_empty);

        for (;;) {
            {
                PropertyInfo temp;
                PropertyInfo* result = BSScript_ObjectTypeInfo_GetProperty(typeInfo, &temp, asPropertyName, true);
                CopyPropertyInfo(&kpropTypeInfo, result);
            }

            ObjectTypeInfo* parent = typeInfo->parent;
            if (parent != typeInfo) {
                ObjectTypeInfo* previous = typeInfo;
                typeInfo = parent;
                if (parent)
                    _InterlockedIncrement(&parent->refCount);
                if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release(1);
            }
            if (typeInfo == 0 || kpropTypeInfo.found != 0)
                break;
        }

        if (kpropTypeInfo.index != -1) {
            TESScriptFunctions_Console_lambda_1ff37b2e_operator_call(context->unk18);
            uint32_t index = static_cast<uint32_t>(kpropTypeInfo.index);
            if (PrintPapyrusVariableToConsole(context->unk20, context->typeInfo, index, asPropertyName, context->unk28)) {
                BSFixedString variableName;
                BSFixedString_ctor(&variableName);
                if (BSScript_ObjectTypeInfo_GetNameForVariable(*(TypeInfoPtr*)context->typeInfo, &variableName, index)) {
                    uint32_t slot = SortedFind_BSFixedString_int(context->unk30, &variableName, (void*)&CaseInsensitiveCompare);
                    if (slot < context->unk30->count)
                        BSTArray_BSFixedString_BSScrapArrayAllocator_Remove(context->unk30, slot, 1);
                }
                *context->unk38 = true;
            }
        }
    }

    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
        typeInfo->Release(1);
    return kContinue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_796055a1_operator_call

// @f4 0x14053f1f0  game/ai/AIProcess.h:1724
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_ForEachActorKnowledge_ClearDetectionStateFunctor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14053f1f0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};






// src: PDB 1.10.155 (pHigh, QKnowledgeLock, QKnowledgeArray, the member template ForEachActorKnowledge with its
// parameter); a private stand-in until include/ has it
class AIProcess
{
public:
    // AIProcess::QKnowledgeLock (src: PDB 1.10.155): the shared map does not name it
    BSReadWriteLock& QKnowledgeLock();
    // AIProcess::QKnowledgeArray (src: PDB 1.10.155): the shared map does not name it
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>& QKnowledgeArray();

    template <class KnowledgeFunctor>
    void ForEachActorKnowledge(KnowledgeFunctor& arFunctor);

    uint8_t unknown000[0x10];
    HighProcessData* pHigh;  // 10
    uint8_t unknown018[0xD0];
};

// src: PDB 1.10.155 (its call operator with the parameter arspKnowledge; the first parameter is unnamed in the PDB),
// after the game's own copy of the call operator (0x14054bad0)
struct ClearDetectionStateFunctor
{
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge>& arspKnowledge)
    {
        arspKnowledge->ClearDetectionState();
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: while the process has its
// high-level data, every actor knowledge is passed to the functor under the knowledge lock (read).
template <>
void AIProcess::ForEachActorKnowledge<ClearDetectionStateFunctor>(ClearDetectionStateFunctor& arFunctor)
{
    if (pHigh)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(QKnowledgeLock());
        QKnowledgeArray().ForEach([&arFunctor](const BSTTuple<unsigned int, NiPointer<ActorKnowledge> >& arTuple)
                                    -> BSContainer::ForEachResult { return arFunctor(arTuple.First, arTuple.Second); });
    }
}
}   // namespace ns_AIProcess_ForEachActorKnowledge_ClearDetectionStateFunctor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14053fc50  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_309542c3 {

struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4015a807(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_4015a807(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_309542c3

// @f4 0x1405402d0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_573b1479 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct TESObjectREFR {
    void** vt;
    uint8_t unk8[0x1a - 8];
    uint8_t cFormType;
    uint8_t unk1b[0xb8 - 0x1b];
    TESObjectCELL* pParentCell;

    void Call588(uint32_t a) {
        typedef void (__fastcall* Fn)(void*, uint32_t);
        reinterpret_cast<Fn>(vt[0x588 / 8])(this, a);
    }
};

struct TESObjectCELL {
    uint8_t unk0[0x70];
    TESObjectREFR** ReferencesA_pBuffer;
    uint64_t unk78;
    uint32_t ReferencesA_iSize;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
    int ForEachReference();
};

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern bool TES_IsCellLoaded(void* a, void* b, uint32_t c);
extern void ModelLoader_QueueReference(void* a, TESObjectREFR* item, uint32_t b, uint32_t c);

int TESObjectCELL::ForEachReference() {
    LockGuard guard(&lock);
    for (int64_t i = static_cast<int32_t>(ReferencesA_iSize) - 1; i >= 0; --i) {
        TESObjectREFR* item = ReferencesA_pBuffer[i];
        if (item) {
            item->Call588(0);
            TESObjectREFR* checked = (item->cFormType == 0x41) ? item : 0;
            if (checked && TES_IsCellLoaded(tes_2, item->pParentCell, 0)) {
                ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, item, IO_TASK_PRIORITY_HIGH, 0);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_573b1479

// @f4 0x1405403c0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_a5f6bec2 {
// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class NiAVObject
{
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void SetFlag(bool value);
};

class TESObjectREFR
{
public:
    virtual void E0();
    virtual void E1();
    virtual void E2();
    virtual void E3();
    virtual void E4();
    virtual void E5();
    virtual void E6();
    virtual void E7();
    virtual void E8();
    virtual void E9();
    virtual void E10();
    virtual void E11();
    virtual void E12();
    virtual void E13();
    virtual void E14();
    virtual void E15();
    virtual void E16();
    virtual void E17();
    virtual void E18();
    virtual void E19();
    virtual void E20();
    virtual void E21();
    virtual void E22();
    virtual void E23();
    virtual void E24();
    virtual void E25();
    virtual void E26();
    virtual void E27();
    virtual void E28();
    virtual void E29();
    virtual void E30();
    virtual void E31();
    virtual void E32();
    virtual void E33();
    virtual void E34();
    virtual void E35();
    virtual void E36();
    virtual void E37();
    virtual void E38();
    virtual void E39();
    virtual void E40();
    virtual void E41();
    virtual void E42();
    virtual void E43();
    virtual void E44();
    virtual void E45();
    virtual void E46();
    virtual void E47();
    virtual void E48();
    virtual void E49();
    virtual void E50();
    virtual void E51();
    virtual void E52();
    virtual void E53();
    virtual void E54();
    virtual void E55();
    virtual void E56();
    virtual void E57();
    virtual void E58();
    virtual void E59();
    virtual void E60();
    virtual void E61();
    virtual void E62();
    virtual void E63();
    virtual void E64();
    virtual void E65();
    virtual void E66();
    virtual void E67();
    virtual void E68();
    virtual void E69();
    virtual void E70();
    virtual void E71();
    virtual void E72();
    virtual void E73();
    virtual void E74();
    virtual void E75();
    virtual void E76();
    virtual void E77();
    virtual void E78();
    virtual void E79();
    virtual void E80();
    virtual void E81();
    virtual void E82();
    virtual void E83();
    virtual void E84();
    virtual void E85();
    virtual void E86();
    virtual void E87();
    virtual void E88();
    virtual void E89();
    virtual void E90();
    virtual void E91();
    virtual void E92();
    virtual void E93();
    virtual void E94();
    virtual void E95();
    virtual void E96();
    virtual void E97();
    virtual void E98();
    virtual void E99();
    virtual void E100();
    virtual void E101();
    virtual void E102();
    virtual void E103();
    virtual void E104();
    virtual void E105();
    virtual void E106();
    virtual void E107();
    virtual void E108();
    virtual void E109();
    virtual void E110();
    virtual void E111();
    virtual void E112();
    virtual void E113();
    virtual void E114();
    virtual void E115();
    virtual void E116();
    virtual void E117();
    virtual void E118();
    virtual void E119();
    virtual void E120();
    virtual void E121();
    virtual void E122();
    virtual void E123();
    virtual void E124();
    virtual void E125();
    virtual void E126();
    virtual void E127();
    virtual void E128();
    virtual void E129();
    virtual void E130();
    virtual void E131();
    virtual void E132();
    virtual void E133();
    virtual void E134();
    virtual void E135();
    virtual void E136();
    virtual void E137();
    virtual void E138();
    virtual void E139();
    virtual NiAVObject* GetSub();

    TESObjectREFR* AsType41() { return cFormType == 0x41 ? this : 0; }

    char pad08[0x1a - 8];
    uint8_t cFormType;               // 0x1a
};

struct TESObjectCELL
{
    char pad00[0x70];
    TESObjectREFR** ReferencesA_pBuffer;     // 0x70
    char pad78[8];
    int32_t ReferencesA_iSize;               // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int TESObjectCELL_ForEachReference_lambda_a5f6bec2(const uint8_t* flag);
};

int TESObjectCELL::TESObjectCELL_ForEachReference_lambda_a5f6bec2(const uint8_t* aFunc)
{
    BSAutoLock guard(&lock);
    for (int i = ReferencesA_iSize - 1; i >= 0; --i)
    {
        TESObjectREFR* e = ReferencesA_pBuffer[i];
        if (e)
        {
            if (e->AsType41() && e->GetSub())
                e->GetSub()->SetFlag(*aFunc == 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_a5f6bec2

// @f4 0x140540e60  game/ai/ProcessLists.h:413
namespace ns_ProcessLists_ForHighProcessArray_ClearDetectionStatesFunctor {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    const T& operator[](unsigned int auiIndex) const { return data[auiIndex]; }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


// An actor's knowledge of another actor, keyed by that actor's handle.
struct KnowledgeEntry
{
    BSPointerHandle<class Actor> hTarget;       // 0x00
    ActorKnowledge* pKnowledge;                 // 0x08
};


// src: PC_PDB_2019 (AIProcess: the high process data at 0x10)
class AIProcess
{
public:
    BSReadWriteLock* QKnowledgeLock();                  // the high process knowledge lock (the map has no name for it)
    const BSTArray<KnowledgeEntry>& QKnowledgeArray();   // the high process knowledge entries (the map has no name for it)

    MiddleLowProcessData* pMiddleLow;          // 0x00
    MiddleHighProcessData* pMiddleHigh;         // 0x08
    HighProcessData* pHigh;    // 0x10
};

// src: PC_PDB_2019 (Actor: the current process at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActorData30[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};


// src: PC_PDB_2019 (ProcessLists: the high process actor handles at 0x40)
class ProcessLists
{
public:
    template <class Functor>
    void ForHighProcessArray(Functor& arFunctor) const;

    char cData00[0x40];
    BSTArray<BSPointerHandle<Actor> > kHighActorHandles;   // 0x40
};

// Calls the functor on every actor in the high process list: clears every high process actor's detection states.
// src: PC_PDB_2019 0x140540e60
template <>
void ProcessLists::ForHighProcessArray<ClearDetectionStatesFunctor>(ClearDetectionStatesFunctor&) const
{
    for (unsigned int i = 0; i < kHighActorHandles.size; ++i)
    {
        BSPointerHandle<Actor> hActor = kHighActorHandles[i];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        if (spActor)
        {
            AIProcess* pProcess = spActor->pCurrentProcess;
            if (pProcess && pProcess->pHigh)
            {
                BSAutoReadLock kLock(pProcess->QKnowledgeLock());
                const BSTArray<KnowledgeEntry>& rEntries = pProcess->QKnowledgeArray();
                BSTArray<KnowledgeEntry>::const_iterator it = rEntries.begin();
                BSTArray<KnowledgeEntry>::const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
                for (BSTArray<KnowledgeEntry>::const_iterator itEnd = rEntries.end(); rit != itEnd; ++rit)
                    (*rit).pKnowledge->ClearDetectionState();
            }
        }
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_ClearDetectionStatesFunctor

// @f4 0x140549340  VC/sstream:598
// The console script code built a string stream from the C++ library's templates. The library's own layout
// is declared here the way the executable uses it.

namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the buffer that every other stream buffer builds on; its default constructor is the C++ library's own
    namespace imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ
    {
        template <class E>
        class streambuf_base
        {
        public:
            virtual ~streambuf_base();

            __declspec(dllimport) streambuf_base();

        protected:
            E* _Gfirst;      // 0x08
            E* _Pfirst;      // 0x10
            E** _IGfirst;    // 0x18
            E** _IPfirst;    // 0x20
            E* _Gnext;       // 0x28
            E* _Pnext;       // 0x30
            E** _IGnext;     // 0x38
            E** _IPnext;     // 0x40
            int _Gcount;     // 0x48
            int _Pcount;     // 0x4c
            int* _IGcount;   // 0x50
            int* _IPcount;   // 0x58
            void* _Plocale;  // 0x60
        };
    }

    // a stream buffer that keeps its characters in a string of its own
    template <class E, class T, class A>
    class basic_stringbuf : public imp_0_basic_streambuf_DU_char_traits_D_std_std_IEAA_XZ::streambuf_base<E>
    {
    public:
        basic_stringbuf(int _Mode)
        {
            _Init(_Getstate(_Mode));
        }

        virtual ~basic_stringbuf();

    private:
        // readable, writable, appending, positioned at the end
        static int _Getstate(int _Mode)
        {
            int _State = 0;
            if (!(_Mode & 0x01))
                _State |= 0x04;
            if (!(_Mode & 0x02))
                _State |= 0x02;
            if (_Mode & 0x08)
                _State |= 0x08;
            if (_Mode & 0x04)
                _State |= 0x10;
            return _State;
        }

        void _Init(int _State)
        {
            _Seekhigh = 0;
            _Mystate = _State;
        }

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58

    protected:
        __declspec(dllimport) basic_ios();
    };

    // the stream buffer as the library's stream pair sees it
    namespace imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z
    {
        struct streambuf;
    }

    template <class E, class T>
    class basic_istream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    template <class E, class T>
    class basic_ostream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        virtual void _Add_vtordisp2();
    };

    // a stream that reads and writes
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z::streambuf* _Strbuf);

        virtual ~basic_iostream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();
    };

    // a stream over a string of its own
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((imp_0_basic_iostream_DU_char_traits_D_std_std_QEAA_PEAV_basic_streambuf_DU_char_traits_D_std_1_Z::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        basic_stringbuf<E, T, A> _Stringbuffer;   // 0x18
    };
}

// src: PC_PDB_2019 0x140549340
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int _Mode);

// @f4 0x140549970  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1930
namespace ns_SetPapyrusVarFunctor_ctor_BSTSmartPointer {
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString& operator=(BSFixedString&&);
    ~BSFixedString();
};
namespace BSScript { class IVirtualMachine { public: void* methods; volatile long references; }; }
struct VMReference {
    BSScript::IVirtualMachine* ptr;
    VMReference(const VMReference& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->references);
    }
};
class SetPapyrusVarFunctor {
    VMReference vm;
    BSFixedString name;
    const char* value;
public:
    SetPapyrusVarFunctor(const VMReference&, char*, const char*);
};
// src: PC_PDB_2019 0x140549970
SetPapyrusVarFunctor::SetPapyrusVarFunctor(const VMReference& apVM, char* apName, const char* apValue)
    : vm(apVM), value(apValue) {
    if (apName) {
        char* suffix = strstr(apName, "_var");
        if (suffix) *suffix = 0;
    }
    name = BSFixedString(apName);
}
}   // namespace ns_SetPapyrusVarFunctor_ctor_BSTSmartPointer

// @f4 0x14054ae10  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BShkbHkxDB {

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* data;
};


namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;
typedef BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<HkxEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

template <class T, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        HkxHandle Handle;
        BSFixedString Name;
        uint32_t NextBusy;
        ~HandleEntry();
    };
};

template <>
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 31;
            pDB->aQueues[ruiPrev & 31].Push(pEntry);
        }
    }
}

// src: PC_PDB_2019 0x14054ae10
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::HandleEntry::~HandleEntry() {
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BShkbHkxDB

// @f4 0x14054afd0  bsscript/BSScriptObjectTypeInfo.h:462
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_PropertyGroupInfo_dtor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14054afd0 (function name)
// src: PDB 1.10.155 (class, base, member and method names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.


namespace BSStringPool
{
struct Entry;
}

// src: PDB 1.10.155 (member, the destructor)
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor and Clear with its parameter);
// both with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};


namespace BSScript
{
// src: PDB 1.10.155 (base, members, the destructor); a private stand-in until include/ has it
class PropertyGroupInfo : public BSIntrusiveRefCounted
{
public:
    ~PropertyGroupInfo();

private:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint8_t unknown018[0x8];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};
}

// The group's names are released by their own destructors: every property name and the array's block, then the
// documentation string and the group's name.
BSScript::PropertyGroupInfo::~PropertyGroupInfo()
{
}
}   // namespace ns_BSScript_PropertyGroupInfo_dtor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14054baf0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:5617
namespace ns_ClearDetectionStatesFunctor_operator_call {

class ReadGuard {
    BSReadWriteLock* lock;
public:
    explicit ReadGuard(BSReadWriteLock* value) : lock(value) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};

struct KnowledgeEntry {
    uint64_t key;                 // 0x0
    ActorKnowledge* knowledge;    // 0x8
};

struct KnowledgeIterator {
    KnowledgeEntry* current;
    KnowledgeIterator() : current(0) {}
    KnowledgeIterator(KnowledgeEntry* entry) : current(entry) {}
    KnowledgeIterator(const KnowledgeIterator& other) : current(other.current) {}
    KnowledgeIterator& operator++() { ++current; return *this; }
};

struct KnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {

    KnowledgeIterator begin() {
        KnowledgeEntry* first = 0;
        if (size)
            first = static_cast<KnowledgeEntry*>(data);
        return KnowledgeIterator(first);
    }
    KnowledgeIterator end() {
        KnowledgeEntry* last = 0;
        if (size)
            last = static_cast<KnowledgeEntry*>(data) + size;
        return KnowledgeIterator(last);
    }
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* middleLowProcessData;
    MiddleHighProcessData* middleHighProcessData;
    HighProcessData* highProcessData;        // 0x10
    BSReadWriteLock* QKnowledgeLock();   // src: PC_PDB_2019 0x140e4ba40
    KnowledgeArray* QKnowledgeArray();   // src: PC_PDB_2019 0x140e4ba60
};


class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char referenceAndActorState[0x2a0];
    unsigned actorFlags;
    float updateTargetTimer;
    float editorLocation[3];
    float editorRotation[3];
    TESForm* editorLocationForm;
    BGSLocation* editorLocationRecord;
    AIProcess* process;
};


template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{ public: BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; } };

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

struct ClearDetectionStatesFunctor {
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
};

// src: PC_PDB_2019 0x14054baf0
bool ClearDetectionStatesFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    Actor* actor = spactor.pObject;
    if (actor) {
        AIProcess* process = actor->process;
        if (process && process->highProcessData) {
            ReadGuard guard(process->QKnowledgeLock());

            KnowledgeArray* arr = process->QKnowledgeArray();
            KnowledgeIterator it = arr->begin();
            KnowledgeIterator end = arr->end();
            for (KnowledgeIterator* cursor = &it; cursor->current != end.current; ++*cursor)
                cursor->current->knowledge->ClearDetectionState();

        }
    }
    return true;
}
}   // namespace ns_ClearDetectionStatesFunctor_operator_call

// @f4 0x14054dfb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BShkbHkxDB_48 {

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};


namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };
}

extern "C" HkxDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

template <>
inline BSResource::RHandleType<HkxEntry, HkxDB>::~RHandleType() {
    HkxEntry* pEntry = this->pEntry;
    if (pEntry) {
        HkxDB* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

template <class DB, int N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::RHandleType<HkxEntry, DB> spHandle;
        BSFixedString strName;
        uint64_t uiData;
    };
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    enum { LOCAL_FLAG = 0x80000000 };

    uint32_t uiCapacity;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (uiCapacity >> 31) != 0; }
    void* GetBuffer() { return IsLocal() ? Data.cBuffer : Data.pHeap; }

    union {
        void* pHeap;
        char cBuffer[SIZE];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

typedef BSQueuedResourceCollection<HkxDB, 2>::HandleEntry HkxHandleEntry;

// src: PC_PDB_2019 0x14054dfb0
template <>
void BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (this->GetBuffer()) {
        const uint32_t uiSize = size;
        HkxHandleEntry* pEntry = static_cast<HkxHandleEntry*>(this->GetBuffer());
        for (uint32_t i = 0; i < uiSize; ++i)
            pEntry[i].~HkxHandleEntry();
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbHkxDB_48

// @f4 0x14054e5b0  bsscript/bsscripttypetraitsint.inl:51
namespace ns_BSScript_TypeTraits_int_CreateVarFromValue {
namespace BSScript {

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

// The type of a script value.  src: PC_PDB_2019
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    TypeInfo(const TypeInfo& arType) : data(arType.data) {}

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetInt(int aiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = (unsigned int)aiValue;
    }

private:
    void Cleanup();

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

template <class T>
struct TypeTraits {
    static Variable CreateVarFromValue(T akValue, IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x14054e5b0
template <>
Variable TypeTraits<int>::CreateVarFromValue(int akValue, IVirtualMachine& arVM)
{
    Variable kVar = Variable(TypeInfo(TypeInfo::kInt));
    kVar.SetInt(akValue);
    return kVar;
}

}  // namespace BSScript
}   // namespace ns_BSScript_TypeTraits_int_CreateVarFromValue

// @f4 0x14054f540  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup {
// src: PC_PDB_2019 0x14054f540
// bool BSTArray<BSFixedString,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)



class BSFixedString
{
public:
	BSFixedString();

	const char* stringData;
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
		BSTArrayAllocatorFunctor<A> functor(this);
		bool reserved = BSTArrayBase_InitialReserve(base, functor, requested, sizeof(T));
		if (reserved && aiInitialSize != 0)
		{
			T* items = reinterpret_cast<T*>(data);
			for (unsigned int i = 0; i < aiInitialSize; ++i)
			{
				new (items + i) T();
			}
			base->size = aiInitialSize;
		}
		return reserved;
	}
};

template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup

// @f4 0x140552ed0  VC/functional:239
extern __declspec(thread) uint32_t etMemContextS;
extern void BSTArray_CopyTo_TESScriptFunctions_Console(uint64_t, uint64_t);

struct ScopedValue {
  ScopedValue() : saved(etMemContextS) { etMemContextS = 0x12; }
  ~ScopedValue() { etMemContextS = saved; }
  uint32_t saved;
};

bool std_Func_impl_Do_call_lambda_3265f8f8(int64_t self, uint64_t _V0)
{
  ScopedValue guard;
  BSTArray_CopyTo_TESScriptFunctions_Console(*(uint64_t *)(self + 8), _V0);
  return 1;
}
