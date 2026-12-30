#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"

#include <intrin.h>
#include <math.h>

#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiRefObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// A filler virtual named by its slot number: the slots the function does not use, so the called slots sit at the game's positions.
#define VSLOT(n) virtual void VirtualSlot##n();

// Private copies of the transform types: the game's copies assign float by float, as its kept
// copies show, where a trivial copy of the aligned rows would move sixteen bytes at a time.
// src: PDB 1.10.155 (the four-float row and its copy through Set)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.m_pt[0], arRhs.m_pt[1], arRhs.m_pt[2], arRhs.m_pt[3]);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }
    float m_pt[4];
};

// src: PDB 1.10.155 (the rotation: three rows)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (the transform: rotation, translation, scale; the copy and the default)
class NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }
    NiTransform operator*(const NiTransform& arOther) const;
    void InvertNonUniform(NiTransform& arDest) const;

    NiTransform& operator=(const NiTransform& __that)
    {
        m_Rotate = __that.m_Rotate;
        m_Translate = __that.m_Translate;
        m_fScale = __that.m_fScale;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCloningProcess;

// src: PDB 1.10.155 (the base object and its Clone)
class NiObject : public NiRefObject
{
public:
    NiObject* Clone(NiCloningProcess& arProcess);
};

// src: PDB 1.10.155 (the extra data base: the name member)
class NiExtraData : public NiRefObject
{
public:
    BSFixedString m_kName;
};

// src: PDB 1.10.155 (the named object: the copy type enumeration and AddExtraData)
class NiObjectNET : public NiObject
{
public:
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };

    bool AddExtraData(NiExtraData* apExtraData);

    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (the scene object: its local and world transforms)
class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x120 - 0xb0];
};

// src: PDB 1.10.155 (the node)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (the smart pointer: the constructors, the destructor, the assignment and the conversions)
template <class TPtrObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPtrObject* apObject) : m_pObject(0) { *this = apObject; }
    ~NiPointer()
    {
        TPtrObject* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(TPtrObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TPtrObject* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    TPtrObject* operator->() const { return m_pObject; }
    operator TPtrObject*() const { return m_pObject; }

    TPtrObject* m_pObject;
};


// src: PDB 1.10.155 (the scatter table traits arguments of the cloning maps: empty)
template <class TMapKey>
struct BSTScatterTableDefaultHashPolicy
{
};



// src: PDB 1.10.155 (the scatter table traits arguments of the cloning maps: empty)
template <class TMapKey, class TMapValue, class TMapStorage, class TMapHashPolicy, class TMapAllocator, int TiTableSize>
struct BSTScatterTableTraits
{
};

// src: PDB 1.10.155 (the scatter table base: its fields are gaps named by their offset)
template <class TMapTraits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

    template <class TMapKey, class TMapValue, class TMapTableType>
    friend class BSTHashMap;

public:
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject*, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;

// src: PDB 1.10.155 (the hash map: the table subobject)
template <class TMapKey, class TMapValue, class TMapTableType>
class BSTHashMap
{
public:
    uint64_t unknown000;
    BSTScatterTableBase<TMapTableType> scatterTable;
};

extern const NiPoint3 NiPoint3_UNIT_ALL;   // NiPoint3::UNIT_ALL
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern NiObjectNET::CopyType NiObjectNET_ms_eCopyType;   // NiObjectNET::ms_eCopyType
extern char NiObjectNET_ms_cAppendCharacter;   // NiObjectNET::ms_cAppendCharacter

// src: PDB 1.10.155 (the cloning process: the two maps, the copy type, the append character, the scale and the constructor)
class NiCloningProcess
{
public:
    NiCloningProcess(unsigned int uiHashSize)
    {
        m_kCloneMap.scatterTable.unknown004 = 0;
        m_kCloneMap.scatterTable.unknown008 = 0;
        m_kCloneMap.scatterTable.unknown00c = 0;
        m_kCloneMap.scatterTable.unknown010 = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
        m_kCloneMap.scatterTable.unknown020 = 0;
        m_kProcessMap.scatterTable.unknown004 = 0;
        m_kProcessMap.scatterTable.unknown008 = 0;
        m_kProcessMap.scatterTable.unknown00c = 0;
        m_kProcessMap.scatterTable.unknown010 = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
        m_kProcessMap.scatterTable.unknown020 = 0;
        m_eCopyType = NiObjectNET_ms_eCopyType;
        m_cAppendChar = NiObjectNET_ms_cAppendCharacter;
        Scale = NiPoint3_UNIT_ALL;
    }

    BSTHashMap<NiObject*, NiObject*, CloneMapTraits> m_kCloneMap;
    BSTHashMap<NiObject*, bool, ProcessMapTraits> m_kProcessMap;
    NiObjectNET::CopyType m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

// src: PDB 1.10.155 (the cloning process of the game: the constructor with a scale)
class BSCloningProcess : public NiCloningProcess
{
public:
    BSCloningProcess(float afScale) : NiCloningProcess(0)
    {
        Scale.z = afScale;
        Scale.y = afScale;
        Scale.x = afScale;
    }
};

// src: PDB 1.10.155 (the model component: its virtual slots and the model name member)
class TESModel
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6)
    virtual const char* GetModel() const;

    BSFixedString cModel;
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_TORSO = 0
    };
}

// src: PDB 1.10.155 (the body part data record: the explosion special debris scale at its offset)
struct PART_DATA
{
    uint8_t unknown000[0x90];
    float fExplosionSpecialDebrisScale;
};

// src: PDB 1.10.155 (the body part: the explosion special debris model and the data record)
class BGSBodyPart
{
public:
    uint8_t unknown000[0x50];
    TESModel ExplosionSpecialDebris;
    uint8_t unknown060[0x80 - 0x60];
    PART_DATA Data;
};

// src: PDB 1.10.155 (the body part data: GetBodyPart and the part array)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex) const;

    uint8_t unknown000[0x58];
    BGSBodyPart* pPartArray[26];
};

// src: PDB 1.10.155 (the race: GetBodyPartData)
class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class TESObjectREFR;

extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;   // BGSBodyPartData::pPlayerBodyPartData
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;   // BGSBodyPartData::pDefaultBodyPartData

class TBO_InstanceData;
class BGSMaterialSwap;

// src: PDB 1.10.155 (the extra data list: the instance data and the material swap)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BGSMaterialSwap* GetMaterialSwap() const;
};

// src: PDB 1.10.155 (the reference: its virtual slots, the extra data list and the player reference)
class TESObjectREFR
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138)
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

    uint8_t unknown008[0x100 - 0x8];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint8_t unknown108[0x110 - 0x108];

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
};

// src: PDB 1.10.155 (the actor: its virtual slots, GetVisualsRace and the function itself)
class Actor : public TESObjectREFR
{
public:
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144)
    virtual TESRace* GetVisualsRace() const;

    void SpawnExplosionSpecialDebris3D(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, NiPointer<NiNode>& arOutNodePtr);
};

// src: PDB 1.10.155 (the dismemberment limb extra data: its constructor and members)
class BSDismembermentLimbExtraData : public NiExtraData
{
public:
    enum GEOMETRY_TYPE
    {
        GEOMETRY_TYPE_LIMB = 0
    };

    BSDismembermentLimbExtraData(int aiLimbIndex, GEOMETRY_TYPE aeGeometryType);

    int iValue;
    GEOMETRY_TYPE eGeometryType;
};

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

namespace BSTextureDB
{
    class QueuedHandles;
}

// src: PDB 1.10.155 (the model material swap: SwapMaterials)
class BGSModelMaterialSwap
{
public:
    static void SwapMaterials(NiAVObject* apObject, const BGSModelMaterialSwap* apModelMaterialSwap, const BGSMaterialSwap* apMaterialSwap, const TBO_InstanceData* apInstanceData, BSTextureDB::QueuedHandles* apQueuedHandles);
};

namespace BSModelDB
{
    enum ENUM_LOD_MULT
    {
        LOD_MULT_NONE = 0
    };

    // src: PDB 1.10.155 (the model database traits: the arguments type)
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType()
            {
                eLODFadeMult = LOD_MULT_NONE;
                uiLoadLevel = 0;
                bPrepareAfterLoad = true;
                bFaceGenModel = false;
                bUseErrorMarker = true;
                bPerformProcess = true;
                bCreateFadeNode = false;
                bLoadTextures = true;
            }
            ~ArgsType() {}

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

    BSResource::ErrorCode Demand(const char* apModelPath, NiPointer<NiNode>& arOutNodePtr, const DBTraits::ArgsType& arArgs);
}

// src: PC_PDB_2019 0x140d9d0d0
void Actor::SpawnExplosionSpecialDebris3D(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, NiPointer<NiNode>& arOutNodePtr)
{
    NiNode* pCloneNode = 0;
    BGSBodyPartData* pBodyPartData = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR::pPlayerRefr)
        pBodyPartData = BGSBodyPartData_pPlayerBodyPartData;
    TESRace* pRace = GetVisualsRace();
    if (!pBodyPartData)
    {
        if (pRace)
            pBodyPartData = pRace->GetBodyPartData();
        if (!pBodyPartData)
            pBodyPartData = BGSBodyPartData_pDefaultBodyPartData;
    }
    if (pBodyPartData && apOldLimb)
    {
        BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(aeLimbIndex);
        if (pBodyPart && pBodyPart->ExplosionSpecialDebris.cModel.QLength())
        {
            NiPointer<NiNode> sp3d;
            if (BSModelDB::Demand(pBodyPart->ExplosionSpecialDebris.GetModel(), sp3d, BSModelDB::DBTraits::ArgsType()) == BSResource::EC_NONE && sp3d)
            {
                BSCloningProcess cloneProcess(1.0f);
                pCloneNode = static_cast<NiNode*>(sp3d->Clone(cloneProcess));
                NiTransform rotMult;
                rotMult.m_fScale = 1.0f;
                Get3D()->m_kWorld.InvertNonUniform(rotMult);
                NiTransform rot;
                rot = rotMult * apOldLimb->m_kWorld;
                pCloneNode->m_kLocal.m_Translate = rot.m_Translate;
                pCloneNode->m_kLocal.m_Rotate = rot.m_Rotate;
                pCloneNode->m_kLocal.m_fScale = fabsf(pBodyPart->Data.fExplosionSpecialDebrisScale);
                pCloneNode->AddExtraData(new BSDismembermentLimbExtraData(aeLimbIndex, BSDismembermentLimbExtraData::GEOMETRY_TYPE_LIMB));
                BGSModelMaterialSwap::SwapMaterials(pCloneNode, 0, spExtraList.pPtr->GetMaterialSwap(), spExtraList.pPtr->GetInstanceData(), 0);
            }
        }
    }
    arOutNodePtr = pCloneNode;
}
