// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <math.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/NiColor.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "types/NiPlane.h"
#include "types/BSCullingProcess.h"
#include "types/BGSTerrainManager.h"
#include "types/TESWaterForm.h"
#include "types/TESWaterReflections.h"
#include "types/TESWaterNormals.h"
#include "types/TESObjectCELL.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "types/BSWaterShaderMaterial.h"
#include "types/BSTempEffect.h"

// @f4 0x1407db7b0  shared/water/TESWater.cpp:2540
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESWaterReflections_ctor {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The base of every reference-counted scene object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    // The count of live objects (ms_uiObjects).  src: modding community (Gamebryo)
    static long NiRefObject_ms_uiObjects;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    NiPointer& operator=(T* object)
    {
        T* old = pObject;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return pointer; }
    T* pointer;
};

// src: PC_PDB_2019 (class name)
class NiTexture : public NiRefObject {
};

// The base of the shader materials.  src: PC_PDB_2019 (class name)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    // The rest of the base material.  src: reasoned
    char unk10[0x28];
};
// The material of a water surface.  src: PC_PDB_2019 (class name, field names)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    // The colours and parameters up to the reflection plane (NiColorA kShallowColor to kNormalsAmplitude).  src: reasoned
    char kShallowColor[0xf0];
    NiPlane kReflectPlane;
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// The engine's resource loaders.  src: PC_PDB_2019 (namespace name)
namespace BSResource {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode { RC_OK = 0 };
}
// The texture loader.  src: PC_PDB_2019 (namespace name)
namespace BSTextureDB {
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    BSResource::ErrorCode Demand(const char* name, NiPointer<NiTexture>& texture, bool a3, bool a4, unsigned int a5,
                                 bool a6, bool a7, bool a8);
}

// Set when the reflections must be rebuilt.  src: reasoned
extern bool TESWaterReflections_bCull3rdPerson;

// src: PC_PDB_2019 (class name)
class BSCubeMapCamera : public NiRefObject {
};
// src: PC_PDB_2019 (class name)
class BSShaderAccumulator : public NiRefObject {
};
// src: PC_PDB_2019 (class name)

// The reflection of the world in one water plane.  src: PC_PDB_2019 (class name, field names)
class TESWaterReflections : public NiRefObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterReflections(const NiPlane& arPlane, BSWaterShaderMaterial* apMaterial, unsigned short ausFlags,
                        const char* apReflectionTexture);
    // One face of the reflection cube, in the order they are drawn.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct CubeMapSide {
        union {
            uint32_t uiSide;
            void* pData;
        };
    };
    // src: reasoned
    bool GetFlag(unsigned int uiBit) const { return (uint8_t)(usFlags >> uiBit) & 1; }
    unsigned short usFlags;
    NiPlane ReflectWaterPlane;
    NiPointer<BSCubeMapCamera> spCubeMapCamera;
    NiPointer<BSShaderAccumulator> spSorter;
    BSCullingProcess* pCullingProcess;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    float fReflectionUpdateTimer;
    unsigned int uiCurrentCubeMapFace;
    CubeMapSide SortedCubeMapSideA[6];
    bool bActiveThisFrame;
};

TESWaterReflections::TESWaterReflections(const NiPlane& arPlane, BSWaterShaderMaterial* apMaterial, unsigned short ausFlags,
                                         const char* apReflectionTexture)
    : usFlags(ausFlags), ReflectWaterPlane(arPlane), pCullingProcess(0), fReflectionUpdateTimer(0.0f), uiCurrentCubeMapFace(0)
{
    spWaterMaterial = apMaterial;
    spWaterMaterial->kReflectPlane = ReflectWaterPlane;
    TESWaterReflections_bCull3rdPerson = false;
    bActiveThisFrame = false;
    if (GetFlag(1)) {
        NiPointer<NiTexture> sptex;
        if (BSTextureDB::Demand(apReflectionTexture, sptex, true, true, 0, false, false, true) == BSResource::RC_OK) {
            spWaterMaterial->spStaticReflectionMap = sptex;
            if (!spWaterMaterial->spStaticReflectionMap) {
                uint32_t uiFlags = usFlags & ~2;
                usFlags = uiFlags;
                if (GetFlag(3))
                    usFlags = uiFlags | 0x400;
                else
                    usFlags = uiFlags | 4;
            }
        }
    }
    if (GetFlag(2)) {
        for (uint32_t i = 0; i < 6; ++i)
            SortedCubeMapSideA[i].uiSide = i;
    } else {
        memset(SortedCubeMapSideA, 0, sizeof(SortedCubeMapSideA));
    }
}
}   // namespace ns_TESWaterReflections_ctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1407dba50  shared/water/TESWater.cpp:2601
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESWaterReflections_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (NiColorA); member-wise assignment as in Gamebryo
struct NiColorA
{
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
    NiColorA& operator=(const NiColorA& kColor)
    {
        r = kColor.r;
        g = kColor.g;
        b = kColor.b;
        a = kColor.a;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};





// src: PC_PDB_2019 (NiPlane)
class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019 (NiTFlags<unsigned __int64, NiAVObject>); Gamebryo's bit helpers
template <class T, class OWNER>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};


// src: PC_PDB_2019 (NiTObjectArray<T>: Gamebryo NiTArray layout)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject layout); only the virtual this function calls is named, the other slots are placeholders
class NiCollisionObject;
class NiAVObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize);   // map: NiAVObject::operator new 0x140042a00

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
    virtual void SetAppCulled(bool bAppCulled);   // slot 45 (+0x168), map 0x141ba3d30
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

    // src: reasoned name (flag 0x800 of m_uFlags; setting it also resets the bound radius, as both sites here show)
    bool GetAlwaysDraw() const { return m_uFlags.GetBit(0x800); }
    void SetAlwaysDraw(bool bAlwaysDraw)
    {
        m_uFlags.SetBit(bAlwaysDraw, 0x800);
        if (bAlwaysDraw)
            m_kWorldBound.m_fRadius = 1.0f;
    }

    char pad_010[0x18];   // NiObjectNET: m_kName, m_spControllers, pExtra
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiCollisionObject* m_spCollisionObject;   // 0x100 (NiPointer<NiCollisionObject>)
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
    unsigned __int64 uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 (NiNode layout); GetAt as in Gamebryo
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const
    {
        return m_kChildren.GetSize() <= i ? 0 : static_cast<NiAVObject*>(m_kChildren.GetAt(i));
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

// src: PC_PDB_2019 (NiCamera layout)
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);   // map 0x141bac520

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;   // 0x160
    float m_fMinNearPlaneDist;   // 0x17c
    float m_fMaxFarNearRatio;   // 0x180
    float m_kPort[4];   // 0x184 (NiRect<float>)
    float m_fLODAdjust;   // 0x194
};

// src: PC_PDB_2019 (BSCubeMapCamera); slot 58 (+0x1d0, 0x14288aeb0) is its first new virtual and has no map name
class BSCubeMapCamera : public NiCamera
{
public:
    BSCubeMapCamera();   // map 0x14288aba0
    void AddCubeMapScene(NiAVObject* pScene);   // map 0x1407e4b50
    virtual void RenderFaces(unsigned int uiFaceMask, bool bSilhouette, bool bSecondPass, bool bSkyOnly);   // slot 58, src: reasoned name

    char pad_1a0[0x30];
    NiColorA kSilhouetteColor;   // 0x1d0
};

// src: PC_PDB_2019 (PlayerCharacter); primary vftable: the three virtuals this function calls, the other slots are placeholders
enum ACTOR_LOS_LOCATION
{
};

class PlayerCharacter
{
public:
    virtual void unresolved_vfunc_0();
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
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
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
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), src: reasoned name
    virtual void unresolved_vfunc_141();
    virtual bool Is3rdPersonVisible() const;   // slot 142 (+0x470), src: reasoned name
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION eLocation) const;   // slot 275 (+0x898), map 0x140eba5f0
};

class BSMultiBoundNode : public NiNode
{
};

// src: PC_PDB_2019 (Sky layout: spRoot at 0x8, SkyColor at 0xa8)
class Sky
{
public:
    void* pad_000;
    NiPointer<BSMultiBoundNode> spRoot;   // 0x08
    char pad_010[0x98];
    NiColor SkyColor[19];   // 0xa8
};

class TESWorldSpace;

// src: PC_PDB_2019 (TES layout: pSky at 0x98)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;   // map 0x1400f7a80

    char pad_000[0x98];
    Sky* pSky;   // 0x98
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool bCreate);   // map 0x140493070
};

// src: reasoned layout (the water object's scene node at 0x20)
class TESWaterObject
{
public:
    char pad_000[0x20];
    NiPointer<NiAVObject> spWaterObject;   // 0x20
};

// src: PC_PDB_2019 (TESWaterSystem layout: WaterObjects at 0x18, pCustomWorldSpace at 0xa0, bWaterVisible at 0xb2)
class TESWaterSystem
{
public:
    // src: reasoned name (shows or culls every water object; inlined at both sites, no kept copy in the map)
    void SetWaterVisible(bool bVisible)
    {
        bWaterVisible = bVisible;
        for (unsigned int i = 0; i < uiWaterObjectCount; ++i)
            ppWaterObjects[i]->spWaterObject->SetAppCulled(!bVisible);
    }

    char pad_000[0x18];
    TESWaterObject** ppWaterObjects;   // 0x18 (BSTArray<NiPointer<TESWaterObject>> WaterObjects)
    unsigned int uiWaterObjectCapacity;   // 0x20
    unsigned int pad_024;
    unsigned int uiWaterObjectCount;   // 0x28
    char pad_02c[0xa0 - 0x2c];
    TESWorldSpace* pCustomWorldSpace;   // 0xa0
    char pad_0a8[10];
    bool bWaterVisible;   // 0xb2
};

// src: reasoned layout (global at 0x146721b70: the light whose color tints the silhouette, at +0x230, color at +0x3c)
struct WaterLight
{
    char pad_000[0x3c];
    NiColor kColor;   // 0x3c
};
struct WaterLightOwner
{
    char pad_000[0x230];
    WaterLight* pLight;   // 0x230
};

namespace BSGraphics
{
class Renderer
{
public:
    void SetClearColor(float fR, float fG, float fB, float fA);   // map 0x141d0b770
    void RestorePreviousClearColor();   // map 0x141d0b800
};
extern Renderer gRenderer;
}

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();   // map 0x141b158f0
};

extern TES* tes;
extern NiPointer<PlayerCharacter> pPlayer;
// Q14: the scene-graph root (no map name) is a NiPointer<NiNode> read through operator->, as in 0x140d3b800
extern NiPointer<NiNode> Main_spWorldRoot;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;   // TESWaterSystem::pinstanceS (PDB data name)
extern WaterLightOwner* BSShaderManager_St;
extern NiAVObject* BGSTerrainManager_spLODLandRoot;
extern NiAVObject* BGSTerrainManager_spLODObjectRoot;
extern NiAVObject* BGSTerrainManager_spTreeNode;
extern bool TESWaterSystem_bReflectLODLand_uValue_str;   // TESWaterSystem::bReflectLODLand value
extern bool TESWaterSystem_bReflectLODObjects_uValue_str;   // TESWaterSystem::bReflectLODObjects value
extern bool TESWaterSystem_bReflectLODTrees_uValue_str;   // TESWaterSystem::bReflectLODTrees value
extern bool TESWaterSystem_bReflectSky_uValue_str;   // TESWaterSystem::bReflectSky value
extern const float real_3f800000;
extern const float real_400ccccd;
extern float TESWaterSystem_fCubeMapRefreshRate_uValue_str;
extern float BSShaderManager_St_fTimerValues_1;
extern float BSPrecisionTimer_fFrequencyMSRecip;

NiCamera* Main_WorldRootCamera();   // src: PC_PDB_2019 Main::MenuRootCamera (no map name)
int SortCubeMapSides(const void* pA, const void* pB);   // qsort comparator of the sides (no map name)

// src: PC_PDB_2019 (TESWaterReflections layout)
class BSShaderAccumulator;
class TESWaterReflections : public NiRefObject
{
public:
    struct CubeMapSide
    {
        unsigned int uiFace;
        float fRenderTime;
    };

    // src: reasoned names (usFlags bit tests)
    bool QFlag(unsigned int uiBit) const { return ((usFlags >> uiBit) & 1) != 0; }
    // Q14: the not-set test written on the inverted shifted flags gives the game's shr / not / test al,1
    bool QFlagClear(unsigned int uiBit) const { return (~(usFlags >> uiBit) & 1) != 0; }

    bool Update();

    unsigned short usFlags;   // 0x10
    NiPlane ReflectWaterPlane;   // 0x14
    NiPointer<BSCubeMapCamera> spCubeMapCamera;   // 0x28
    BSShaderAccumulator* spSorter;   // 0x30
    BSCullingProcess* pCullingProcess;   // 0x38
    BSWaterShaderMaterial* spWaterMaterial;   // 0x40
    float fReflectionUpdateTimer;   // 0x48
    unsigned int uiCurrentCubeMapFace;   // 0x4c
    CubeMapSide SortedCubeMapSideA[6];   // 0x50
    bool bActiveThisFrame;   // 0x80
};

// src: PC_PDB_2019 0x1407dba50
bool TESWaterReflections::Update()
{
    if (QFlagClear(11))
    {
        bool bCubeMap = QFlag(2);
        float fTimer = 0;
        if ((!bCubeMap && QFlag(0)) || (bCubeMap && (fTimer = fReflectionUpdateTimer) >= TESWaterSystem_fCubeMapRefreshRate_uValue_str))
        {
            NiAVObject* pSkyRoot = tes->pSky->spRoot;
            bool bWasAlwaysDraw = pSkyRoot->GetAlwaysDraw();
            float fRadius = pSkyRoot->m_kWorldBound.m_fRadius;
            pSkyRoot->SetAlwaysDraw(true);
            pSkyRoot->m_kWorldBound.m_fRadius = fRadius;
            if (bCubeMap)
            {
                if (pPlayer->Get3D())
                    pPlayer->Get3D()->SetAppCulled(true);
                bool bWaterVisible = BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bWaterVisible;
                BSTSingletonSDMBase_pinstanceS_TESWaterSystem->SetWaterVisible(false);
                if (!spCubeMapCamera)
                {
                    spCubeMapCamera = new BSCubeMapCamera;
                }
                NiPoint3 kPosition;
                if (QFlag(12))
                    kPosition = Main_spWorldRoot->GetAt(0)->m_kLocal.m_Translate;
                else
                    kPosition = pPlayer->CalculateLOSLocation(static_cast<ACTOR_LOS_LOCATION>(1));
                float fFar = Main_WorldRootCamera()->m_kViewFrustum.m_fFar;
                spCubeMapCamera->m_kLocal.m_Translate = kPosition;
                NiFrustum kfrustum = spCubeMapCamera->m_kViewFrustum;
                kfrustum.m_fFar = fFar;
                spCubeMapCamera->SetViewFrustum(kfrustum);
                TESWorldSpace* pWorld = BSTSingletonSDMBase_pinstanceS_TESWaterSystem->pCustomWorldSpace;
                if (!pWorld)
                    pWorld = tes->GetWorldSpace();
                if (QFlag(12))
                    spCubeMapCamera->AddCubeMapScene(tes->pSky->spRoot);
                else if (pWorld)
                {
                    if (pWorld->GetTerrainManager(false))
                    {
                        if (TESWaterSystem_bReflectLODLand_uValue_str)
                            spCubeMapCamera->AddCubeMapScene(BGSTerrainManager_spLODLandRoot);
                        if (TESWaterSystem_bReflectLODObjects_uValue_str)
                            spCubeMapCamera->AddCubeMapScene(BGSTerrainManager_spLODObjectRoot);
                        if (TESWaterSystem_bReflectLODTrees_uValue_str)
                            spCubeMapCamera->AddCubeMapScene(BGSTerrainManager_spTreeNode);
                    }
                    if (TESWaterSystem_bReflectSky_uValue_str)
                        spCubeMapCamera->AddCubeMapScene(pSkyRoot);
                }
                Sky* pSky = tes->pSky;
                NiColorA kClear(powf(pSky->SkyColor[7].r, real_400ccccd), powf(pSky->SkyColor[7].g, real_400ccccd),
                    powf(pSky->SkyColor[7].b, real_400ccccd), 0.0f);
                BSGraphics::gRenderer.SetClearColor(kClear.r, kClear.g, kClear.b, kClear.a);
                if (QFlag(4))
                {
                    const NiColor& kSun = tes->pSky->SkyColor[3];
                    const NiColor& kLight = BSShaderManager_St->pLight->kColor;
                    BSCubeMapCamera* pCamera = spCubeMapCamera;
                    NiColorA kSilhouette(kLight.r * kSun.r, kLight.g * kSun.g, kLight.b * kSun.b, real_3f800000);
                    pCamera->kSilhouetteColor = kSilhouette;
                }
                for (unsigned int i = 0; i < 2; ++i)
                {
                    bool bSecondPass = false;
                    CubeMapSide* pSide;
                    if (!i)
                        pSide = &SortedCubeMapSideA[uiCurrentCubeMapFace];
                    else
                    {
                        bSecondPass = true;
                        pSide = &SortedCubeMapSideA[5 - uiCurrentCubeMapFace];
                    }
                    unsigned int uiMask = 1u << pSide->uiFace;
                    __int64 iStart = BSPrecisionTimer::GetTimer();
                    bool bSkyOnly = !(QFlag(12) || TESWaterSystem_bReflectSky_uValue_str);
                    spCubeMapCamera->RenderFaces(uiMask, QFlag(4), bSecondPass, bSkyOnly);
                    pSide->fRenderTime = static_cast<float>(BSPrecisionTimer::GetTimer() - iStart) * BSPrecisionTimer_fFrequencyMSRecip;
                }
                ++uiCurrentCubeMapFace;
                BSGraphics::gRenderer.RestorePreviousClearColor();
                if (pPlayer->Is3rdPersonVisible() && pPlayer->Get3D())
                    pPlayer->Get3D()->SetAppCulled(false);
                BSTSingletonSDMBase_pinstanceS_TESWaterSystem->SetWaterVisible(bWaterVisible);
                if (uiCurrentCubeMapFace >= 3)
                {
                    usFlags &= ~1;
                    uiCurrentCubeMapFace = 0;
                    fReflectionUpdateTimer = 0;
                    qsort(SortedCubeMapSideA, 6, sizeof(CubeMapSide), SortCubeMapSides);
                }
            }
            bActiveThisFrame = true;
            pSkyRoot = tes->pSky->spRoot;
            pSkyRoot->SetAlwaysDraw(bWasAlwaysDraw);
        }
        else
        {
            if (bCubeMap)
                fReflectionUpdateTimer = BSShaderManager_St_fTimerValues_1 + fTimer;
            bActiveThisFrame = false;
        }
    }
    else
    {
        usFlags &= 0xf7fe;
        bActiveThisFrame = false;
    }
    return bActiveThisFrame;
}
}   // namespace ns_TESWaterReflections_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1407dc130  shared/water/TESWater.cpp:2146
namespace ns_TESWaterDisplacement_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    NiPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    T* object;
};

class BSWaterShaderMaterial
{
public:
    virtual ~BSWaterShaderMaterial();

    long uiRefCount;  // 08
};

template <class T>
class SourcePointer
{
public:
    SourcePointer() : object(0) {}

    SourcePointer& operator=(T* rhs)
    {
        T* old = object;
        if (rhs != old)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->uiRefCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct NiPoint2
{
    NiPoint2(const NiPoint2& other) : x(other.x), y(other.y) {}

    float x;
    float y;
};

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

struct WaterCamera
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint2 position;  // D0
};

extern WaterCamera* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

NiRefObject* TESWaterSystem_CreateDisplacementGeometry(void* manager, NiPoint3* position);

// src: RTTI (TESWaterDisplacement vtable)
class TESWaterDisplacement : public NiRefObject
{
public:
    TESWaterDisplacement(float magnitude, void* owner, BSWaterShaderMaterial* source);
    virtual ~TESWaterDisplacement();

    SourcePointer<BSWaterShaderMaterial> source;  // 10
    void* owner;                               // 18
    float magnitude;                           // 20
    uint32_t uiStencilBit;                            // 24
    bool active;                               // 28
    NiPointer<NiRefObject> object;             // 30
};

TESWaterDisplacement::TESWaterDisplacement(float magnitude, void* owner, BSWaterShaderMaterial* source)
    : owner(owner), magnitude(magnitude), active(false)
{
    this->source = source;
    NiPoint3 pos(0.0f, 0.0f, 0.0f);
    if (pPlayer_2)
    {
        NiPoint2 cameraPosition = pPlayer_2->position;
        pos.x = cameraPosition.x;
        pos.y = cameraPosition.y;
        pos.z = this->magnitude;
    }
    object = TESWaterSystem_CreateDisplacementGeometry(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, &pos);
}
}   // namespace ns_TESWaterDisplacement_ctor

// @f4 0x1407dc430  shared/water/TESWater.cpp:740
namespace ns_TESWaterNormals_ctor {
// The base of every reference-counted scene object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    long refCount;
    // The count of live objects (ms_uiObjects).  src: modding community (Gamebryo)
    static long NiRefObject_ms_uiObjects;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return pointer; }
    T* pointer;
};

// src: PC_PDB_2019 (class name)
class NiTexture : public NiRefObject {
};

// The base of the shader materials.  src: PC_PDB_2019 (class name)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    // The rest of the base material.  src: reasoned
    char unk10[0x28];
};
// The material of a water surface.  src: PC_PDB_2019 (class name, field names)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    // The colours and parameters up to the reflection plane (NiColorA kShallowColor to kNormalsAmplitude).  src: reasoned
    char kShallowColor[0xf0];
    // The reflection plane (an NiPlane).  src: reasoned
    float kReflectPlane[4];
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The texture loader.  src: PC_PDB_2019 (namespace name)
namespace BSTextureDB {
    // src: PC_PDB_2019 (struct name)
    struct DBTraits;
}
// The engine's resource loaders.  src: PC_PDB_2019 (namespace name)
namespace BSResource {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode { RC_OK = 0 };
    // src: PC_PDB_2019 (class name)
    template <class Traits>
    class EntryDB;
    // src: PC_PDB_2019 (struct name)
    template <class Traits, class DB>
    struct EntryDBTraits {
        // src: PC_PDB_2019 (struct name)
        struct CArgs;
    };
    // src: PC_PDB_2019 (class name)
    template <class T, class Args>
    class Entry;
    // A handle to a resource that may still be loading.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class E, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        E* pEntry;
    };
}
namespace BSTextureDB {
    // src: PC_PDB_2019 (type names)
    typedef BSResource::EntryDB<DBTraits> DBType;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs>, DBType> HandleType;
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    BSResource::ErrorCode Request(const char* name, HandleType& handle, bool a3, bool a4, unsigned int a5, unsigned int a6,
                                  bool a7, bool a8, bool a9);
}

// src: PC_PDB_2019 (class name)
// TESWaterForm::GetNoiseTextureName  // src: PC_PDB_2019
const char* TESWaterForm_GetNoiseTextureName(TESWaterForm* form, unsigned int index);

// Whether the water noise textures are used.  src: reasoned
extern bool TESWaterSystem_bUsePerWorldSpaceWaterNoise_uValue_str;

// The noise textures of a water form.  src: PC_PDB_2019 (class name, field names)
class TESWaterNormals : public NiRefObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial);
    unsigned char ucFlags;
    TESWaterForm* pWaterType;
    float fNoiseScale;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    BSTextureDB::HandleType hNormalMap01;
    BSTextureDB::HandleType hNormalMap02;
    BSTextureDB::HandleType hNormalMap03;
};

TESWaterNormals::TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial)
{
    MemoryContextScope context(0x22);
    ucFlags = 0;
    pWaterType = apType;
    fNoiseScale = 0.0f;
    spWaterMaterial = apMaterial;
    if (TESWaterSystem_bUsePerWorldSpaceWaterNoise_uValue_str) {
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 0), hNormalMap01, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 1), hNormalMap02, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(TESWaterForm_GetNoiseTextureName(apType, 2), hNormalMap03, false, false, 0, 0, false, false, true);
    }
}
}   // namespace ns_TESWaterNormals_ctor

// @f4 0x1407dcca0  shared/water/TESWater.cpp:193
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESWaterSystem_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1407dcca0

class BGSWaterAudio;
class BSTriShape;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESObjectCELL;
class TESWaterDisplacement;
class TESWaterForm;
class TESWaterNormals;
class TESWaterObject;
class TESWaterReflections;
class TESWorldSpace;
class WadingWaterData;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    explicit BSFixedString(const char* apString);

    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BSStringPool::Entry* pData;
};


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject);

    template <class U>
    NiPointer& operator=(U* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};





template <class TStorage, class TParent>
struct NiTFlags {
    TStorage Flags;
};

class NiObject : public NiRefObject {
public:
    virtual void NiObjSlot02();
    virtual void NiObjSlot03();
    virtual void NiObjSlot04();
    virtual void NiObjSlot05();
    virtual void NiObjSlot06();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void AvSlot08();
    virtual void AvSlot09();
    virtual void AvSlot10();
    virtual void AvSlot11();
    virtual void AvSlot12();
    virtual void AvSlot13();
    virtual void AvSlot14();
    virtual void AvSlot15();
    virtual void AvSlot16();
    virtual void AvSlot17();
    virtual void AvSlot18();
    virtual void AvSlot19();
    virtual void AvSlot20();
    virtual void AvSlot21();
    virtual void AvSlot22();
    virtual void AvSlot23();
    virtual void AvSlot24();
    virtual void AvSlot25();
    virtual void AvSlot26();
    virtual void AvSlot27();
    virtual void AvSlot28();
    virtual void AvSlot29();
    virtual void AvSlot30();
    virtual void AvSlot31();
    virtual void AvSlot32();
    virtual void AvSlot33();
    virtual void AvSlot34();
    virtual void AvSlot35();
    virtual void AvSlot36();
    virtual void AvSlot37();
    virtual void AvSlot38();
    virtual void AvSlot39();
    virtual void AvSlot40();
    virtual void AvSlot41();
    virtual void AvSlot42();
    virtual void AvSlot43();
    virtual void AvSlot44();
    virtual void AvSlot45();
    virtual void AvSlot46();
    virtual void AvSlot47();
    virtual void AvSlot48();
    virtual void AvSlot49();
    virtual void AvSlot50();
    virtual void AvSlot51();
    virtual void AvSlot52();
    virtual void AvSlot53();
    virtual void AvSlot54();
    virtual void AvSlot55();
    virtual void AvSlot56();
    virtual void AvSlot57();

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSTriShape : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned int auiNumChildren);
    virtual void AttachChild(NiAVObject* apkChild, bool abFirstAvail);

    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 16, true);
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

template <>
inline NiPointer<NiNode>& NiPointer<NiNode>::operator=(NiNode* apObject) {
    NiNode* pOld = m_pObject;
    if (pOld != apObject) {
        if (apObject) {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
        if (pOld) {
            pOld->DecRefCount();
        }
    }
    return *this;
}

template <unsigned int UI_BITS, unsigned int UI_TAG_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};


void* NiMalloc(size_t auiSize);

template <class T>
class NiTPointerAllocator {};

template <class TKey, class TVal>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase {
public:
    explicit NiTMapBase(unsigned int auiHashSize)
        : m_uiHashSize(auiHashSize)
        , m_uiCount(0) {
        m_ppkHash = static_cast<NiTMapItem<TKey, TVal>**>(NiMalloc(m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*)));
        memset(m_ppkHash, 0, m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*));
    }

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKey aKey) const;
    virtual bool IsKeysEqual(TKey aKey1, TKey aKey2) const;
    virtual void SetValue(NiTMapItem<TKey, TVal>* apkItem, TKey aKey, TVal aVal);
    virtual void ClearValue(NiTMapItem<TKey, TVal>* apkItem);
    virtual NiTMapItem<TKey, TVal>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<TKey, TVal>* apkItem) = 0;

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHash;
    unsigned int m_uiCount;
};

template <class TKey, class TVal>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal> {
public:
    explicit NiTPointerMap(unsigned int auiHashSize)
        : NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal>(auiHashSize) {}

    virtual ~NiTPointerMap();
    virtual NiTMapItem<TKey, TVal>* NewItem();
    virtual void DeleteItem(NiTMapItem<TKey, TVal>* apkItem);
};

template <class T>
class NiTPointerListSingleThread {
public:
    NiTPointerListSingleThread() {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }

    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };
}

enum ENUM_LOD_MULT {
    kLODMultNone = 0
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiNode>& arModel, const DBTraits::ArgsType& arArgs);
}

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
}

class BGSAutoWater {
public:
    static BSTriShape* CreateQuad(float afWidth, float afHeight, unsigned int auiSubdivs, bool abNormals, bool abUVs);
};

class BGSWaterAudio {
public:
    BGSWaterAudio();
};

class GridCellArray;
class GridDistantArray;
namespace BSResource {
    namespace Archive2 {
        struct StreamOpenedEvent;
    }
}
struct PositionPlayerEvent;


class TES
    : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
    , public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
};

int BSsprintf(char* apDest, size_t auiSize, const char* apFormat, ...);

class TESWaterSystem;

extern "C" {
    extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
    extern NiPoint2 NiPoint2_ZERO;
    extern bool BSWaterShaderProperty_bEnabled;
    extern unsigned int TESWaterSystem_uMaxExteriorWaterReflections_uValue_str;
    extern unsigned int TESWaterSystem_uMaxInteriorWaterReflections_uValue_str;
    extern float TESWaterSystem_fWadingWaterQuadSize_uValue_str;
    extern TES* tes_2;
    extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
    extern BGSWaterAudio* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
    extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer[256];
}

template <class T>
struct BSTSingletonSDMBase {
    BSTSingletonSDMBase() {
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = static_cast<T*>(this);
    }
    unsigned char ucSingletonTag;
};

struct BSSpinLockInit : public BSSpinLock {
    BSSpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

class TESWaterSystem : public BSTSingletonSDMBase<TESWaterSystem> {
public:
    TESWaterSystem();

    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    NiPointer<NiNode> spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    unsigned int uiNumExteriorReflectionsAllowed;
    unsigned int uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    unsigned int iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*> WadingWaterMap;
    NiTPointerListSingleThread<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > ActorsInWaterList;
    bool bSkipNextUpdate;
    TESObjectCELL* pLastWaterCell;
    BSSpinLockInit WaterLock;
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// src: PC_PDB_2019 0x1407dcca0
TESWaterSystem::TESWaterSystem()
    : iAccumulationCount(0)
    , fLastDisplaceOffset(NiPoint2_ZERO)
    , pCurrentWaterType(0)
    , pCustomWorldSpace(0)
    , bWaterEnabled(false)
    , iLODWaterObjects(0)
    , bUnderWater(false)
    , bPartiallyUnderWater(false)
    , bWaterVisible(false)
    , iLastFrameCounter(0)
    , fCameraWaterHeight(0.0f)
    , WadingWaterMap(37) {
    fBlendTimer = 0.0f;
    BSWaterShaderProperty_bEnabled = false;
    bClearDisplacementSimulation = true;

    if (!spWaterRoot) {
        spWaterRoot = new NiNode(0);
        tes_2->pObjRoot->AttachChild(spWaterRoot, true);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(spWaterRoot);
    }

    pTag = new BSFixedString("WATER");
    uiNumExteriorReflectionsAllowed = TESWaterSystem_uMaxExteriorWaterReflections_uValue_str;
    uiNumInteriorReflectionsAllowed = TESWaterSystem_uMaxInteriorWaterReflections_uValue_str;
    fTimeSinceLastRipplePlaced = 10.0f;
    pLastWaterCell = 0;
    bSkipNextUpdate = false;
    bDisplayWaterSoundPlacement = false;
    bForceWaterSettings = false;
    bForceWaterUpdate = true;
    iMaxActorDisplacement = 8;
    iActiveWaterGroups = 0;

    char pfilename[260];
    NiPointer<NiNode> spmodel;
    BSsprintf(pfilename, sizeof(pfilename), "%s\\Water\\Water2048.NIF", "Meshes");

    BSModelDB::DBTraits::ArgsType kArgs;
    kArgs.eLODFadeMult = kLODMultNone;
    kArgs.uiLoadLevel = 0;
    kArgs.bPrepareAfterLoad = true;
    kArgs.bFaceGenModel = false;
    kArgs.bUseErrorMarker = true;
    kArgs.bPerformProcess = true;
    kArgs.bCreateFadeNode = false;
    kArgs.bLoadTextures = true;
    BSModelDB::Demand(pfilename, spmodel, kArgs);

    if (spmodel && spmodel->m_kChildren.m_usESize != 0) {
        NiAVObject* pChild = spmodel->m_kChildren.m_pBase[0];
        if (pChild && pChild->IsNode()) {
            NiNode* pChildNode = static_cast<NiNode*>(pChild);
            if (pChildNode->m_kChildren.m_usESize != 0) {
                spDefaultDisplacementWaterObject = pChildNode->m_kChildren.m_pBase[0].m_pObject;
            }
        }
    }

    if (!spDefaultDisplacementWaterObject) {
        float fSize = TESWaterSystem_fWadingWaterQuadSize_uValue_str;
        spDefaultDisplacementWaterObject = BGSAutoWater::CreateQuad(fSize, fSize, 1, true, false);
    }

    if (!BSTSingletonSDMBase_pinstanceS_BGSWaterAudio) {
        BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = new (BSTSingletonSDMOpStaticBuffer_BGSWaterAudio_QBuffer_cBuffer) BGSWaterAudio();
    }
}
}   // namespace ns_TESWaterSystem_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407df1d0  shared/water/TESWater.cpp:1558
namespace ns_TESWaterSystem_RemoveWater {
class TESWaterObject;
class TESWaterDisplacement;
class TESWorldSpace;
class BSMultiBoundAABB;

template<class T>class NiPointer
{
public:
 NiPointer():m_pObject(0){}
 NiPointer(T* object):m_pObject(object){if(object)object->IncRefCount();}
 NiPointer(const NiPointer& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 template<class U>NiPointer(const NiPointer<U>& other):m_pObject(other.m_pObject){if(m_pObject)m_pObject->IncRefCount();}
 ~NiPointer(){T* object=m_pObject;if(object)object->DecRefCount();}
 void reset(){T* old=m_pObject;if(old){m_pObject=0;old->DecRefCount();}}
 T* m_pObject;
};

template<class T,class Allocator=BSTArrayHeapAllocator>class BSTArray:public Allocator,public BSTArrayBase
{
public:
 T& operator[](unsigned int index){return static_cast<T*>(this->data)[index];}
 const T& operator[](unsigned int index)const{return this->data[index];}
 void DestructItems(unsigned int index,unsigned int count)
 {
  for(unsigned int i=0;i<count;++i)(*this)[index+i].~T();
 }
 void RemoveFast(unsigned int index,unsigned int count)
 {
  unsigned int numToMove=count;
  const unsigned int remaining=this->size-index-count;
  if(remaining<numToMove)numToMove=remaining;
  this->DestructItems(index,count);
  this->MoveItems(this->data,index,this->size-numToMove,numToMove,sizeof(T));
  this->size-=count;
 }
};
template<>void BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator>::RemoveFast(unsigned int,unsigned int);

class TESWaterDisplacement:public NiRefObject
{
public:
 BSWaterShaderMaterial* spWaterMaterial;
 TESWaterForm* pWaterType;
 float fHeight;
 unsigned int uiStencilBit;
 unsigned char ucFlags;
 NiPointer<NiAVObject> spDisplacementGeometry;
};
class TESWaterObject:public NiRefObject
{
public:
 NiPlane kWaterPlane;
 NiPointer<NiAVObject> spWaterObject,spWaterRipplesObject;
 TESWaterForm* pWaterType;
 NiPointer<TESWaterReflections> spWaterReflections;
 NiPointer<TESWaterNormals> spWaterNormals;
 NiPointer<TESWaterDisplacement> spWaterDisplacement;
 BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundShapeA;
 unsigned char ucFlags;
};
class NiObjectGarbage
{
public:static bool Add(const NiPointer<NiRefObject>&);
};

class TESWaterSystem:public BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
{
public:
 BSFixedString* pTag;
 int iAccumulationCount,iGlobalGetWaterGeometryCount;
 BSTArray<NiPointer<TESWaterObject> > WaterObjects;
 BSTArray<NiPointer<TESWaterReflections> > WaterReflections;
 BSTArray<NiPointer<TESWaterNormals> > WaterNormals;
 BSTArray<NiPointer<TESWaterDisplacement> > WaterDisplacements;
 float fBlendTimer;
 NiPoint2 fLastDisplaceOffset;
 NiPointer<NiNode> spWaterRoot;
 TESWaterForm* pCurrentWaterType;
 unsigned int uiNumExteriorReflectionsAllowed,uiNumInteriorReflectionsAllowed;
 TESWorldSpace* pCustomWorldSpace;
 bool bWaterEnabled;
 int iLODWaterObjects;
 bool bUnderWater,bPartiallyUnderWater,bWaterVisible;
 unsigned int iLastFrameCounter;
 float fCameraWaterHeight;
 bool bForceWaterUpdate,bDisplayWaterSoundPlacement,bForceWaterSettings,bWaterRipplesEnabled,bClearDisplacementSimulation;
 int iMaxActorDisplacement,iActiveWaterGroups;
 float fTimeSinceLastRipplePlaced;
 unsigned __int64 unk0d0,unk0d8,unk0e0,unk0e8;
 unsigned __int64 unk0f0,unk0f8,unk100;
 bool bSkipNextUpdate;
 TESObjectCELL* pLastWaterCell;
 BSSpinLock WaterLock;
 NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
 bool RemoveWater(NiAVObject* apWaterObj);
};
extern bool TESWaterSystem_bUseWater_uValue_str;

// src: PC_PDB_2019 0x1407df1d0
bool TESWaterSystem::RemoveWater(NiAVObject* apWaterObj)
{
 if(bWaterEnabled && TESWaterSystem_bUseWater_uValue_str)
 {
 BSAutoLock<BSSpinLock> guard(WaterLock);
 for(unsigned int index=0;index<WaterObjects.size;++index)
 {
  TESWaterObject* water=WaterObjects[index].m_pObject;
  if(water->spWaterObject.m_pObject!=apWaterObj)continue;
  if(!(water->ucFlags&4))
  {
   for(unsigned int i=0;i<WaterDisplacements.size;++i)
   {
    if(water->spWaterDisplacement.m_pObject==WaterDisplacements[i].m_pObject)
    {
     water->spWaterDisplacement.reset();
     if(WaterDisplacements[i].m_pObject->m_uiRefCount==1)
     {
      WaterDisplacements[i].m_pObject->spDisplacementGeometry.m_pObject->SetAppCulled(true);
      NiObjectGarbage::Add(WaterDisplacements[i].m_pObject);
      WaterDisplacements.RemoveFast(i,1);
     }
    }
   }
  }
  if(!(water->ucFlags&2))
  {
   for(unsigned int i=0;i<WaterReflections.size;++i)
   {
    if(water->spWaterReflections.m_pObject==WaterReflections[i].m_pObject)
    {
     water->spWaterReflections.reset();
     if(WaterReflections[i].m_pObject->m_uiRefCount==1)
     {
      NiObjectGarbage::Add(WaterReflections[i].m_pObject);
      WaterReflections.RemoveFast(i,1);
     }
     break;
    }
   }
  }
  for(unsigned int i=0;i<WaterNormals.size;++i)
  {
   if(water->spWaterNormals.m_pObject==WaterNormals[i].m_pObject)
   {
    water->spWaterNormals.reset();
    if(WaterNormals[i].m_pObject->m_uiRefCount==1)
    {
     NiObjectGarbage::Add(WaterNormals[i].m_pObject);
     WaterNormals.RemoveFast(i,1);
    }
    break;
   }
  }
  if(water->spWaterRipplesObject.m_pObject)spWaterRoot.m_pObject->DetachChild(water->spWaterRipplesObject.m_pObject);
  water->spWaterRipplesObject.reset();
  NiObjectGarbage::Add(WaterObjects[index].m_pObject);
  WaterObjects.RemoveFast(index,1);
  return true;
 }
 }
 return false;
}
static_assert(sizeof(BSTArray<NiPointer<TESWaterObject> >)==24,"Water array size");
static_assert(sizeof(TESWaterObject)==112,"Water object size");
static_assert(sizeof(TESWaterDisplacement)==56,"Displacement record size");
static_assert(sizeof(TESWaterSystem)==296,"Water system size");
static_assert(offsetof(TESWaterSystem,WaterLock)==280,"Water lock offset");
}   // namespace ns_TESWaterSystem_RemoveWater

// @f4 0x1407e30b0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSMultiBoundAABB {
// src: PC_PDB_2019 0x1407e30b0
#define BSTARRAY_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)



typedef NiPointer<BSTempEffect> TempEffectPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TempEffectPointer, BSTArrayHeapAllocator>::AppendTo<TempEffectPointer, BSTArrayHeapAllocator>(
    BSTArray<TempEffectPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSMultiBoundAABB
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142a69560  shared/water/TESWater.cpp:178
namespace ns_init_sSurfaceTexture {
// src: PC_PDB_2019 0x142a69560: sSurfaceTexture. One definition, two functions: its dynamic initializer 0x142a69560 and its atexit
// destructor 0x142bc0080.
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
}   // namespace ns_init_sSurfaceTexture

// @f4 0x142bc0040
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);

// @f4 0x142bc0080
namespace ns_atexit_sSurfaceTexture {
// src: PC_PDB_2019 0x142a69560: sSurfaceTexture. One definition, two functions: its dynamic initializer 0x142a69560 and its atexit
// destructor 0x142bc0080.
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
}   // namespace ns_atexit_sSurfaceTexture
