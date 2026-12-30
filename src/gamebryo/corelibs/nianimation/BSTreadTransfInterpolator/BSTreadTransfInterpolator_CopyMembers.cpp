#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"

// src: PC_PDB_2019 0x140042ee0: the engine's global array allocation over its memory manager.
inline void* operator new[](unsigned __int64 apSize)
{
    return MemoryManager::Instance().Allocate(apSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0: the engine's global array release over its memory manager.
inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global scalar release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiCloningProcess;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, the member, the destructor, the assignment and its parameter; a private stand-in of the
// flag-only kit header)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);

    BSStringPool::Entry* pData;
};


// src: PDB 1.10.155 (class, members)
class NiQuatTransform
{
public:
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTreadTransfInterpolator;
class BSTriShape;
class NiAVObjectPalette;
class NiBoolInterpolator;
class NiCloningProcess;
class NiControllerManager;
class NiFloatData;
class NiGeometry;
class NiInterpolator;
class NiKeyBasedInterpolator;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
// src: PDB 1.10.155 (class, members, the nested enumerations and their enumerators)
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY = 0,
        POSKEY = 1,
        ROTKEY = 2,
        COLORKEY = 3,
        TEXTKEY = 4,
        BOOLKEY = 5,
        NUMKEYCONTENTS = 6
    };
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float m_fTime;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 59 (overload groups in descending slot order), parameter names, static members, the size, 0x18, gaps named by their offset)
class NiInterpolator : public NiObject
{
protected:
    NiInterpolator();

public:
    virtual ~NiInterpolator();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    virtual bool IsBoolValueSupported() const;
    virtual bool IsFloatValueSupported() const;
    virtual bool IsQuaternionValueSupported() const;
    virtual bool IsPoint3ValueSupported() const;
    virtual bool IsColorAValueSupported() const;
    virtual bool IsTransformValueSupported() const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);
    virtual bool ResolveDependencies(NiAVObjectPalette* pkPalette);
    virtual bool SetUpDependencies();
    virtual bool AlwaysUpdate() const;
    virtual NiBoolInterpolator* IsNiBoolInterpolator();
    virtual void GetActiveTimeRangeImpl(float&, float&) const = 0;

    static const NiRTTI ms_RTTI;
    static const unsigned char INVALID_BOOL;
    static const float INVALID_FLOAT;
    static const NiQuaternion INVALID_QUATERNION;
    static const NiPoint3 INVALID_POINT3;
    static const NiColorA INVALID_COLORA;

    float m_fLastTime;
    unsigned char unknown014[0x4];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 60 to 66 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x18)
class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();

public:
    // NiKeyBasedInterpolator::CopyMembers (src: PDB 1.10.155): the shared map names this address LinkObject, so the
    // call goes through the placeholder name.
    void CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning);

    virtual ~NiKeyBasedInterpolator();
    virtual unsigned short GetKeyChannelCount() const = 0;
    virtual unsigned int GetKeyCount(unsigned short) const = 0;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short) const = 0;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short) const = 0;
    virtual NiAnimationKey* GetKeyArray(unsigned short) const = 0;
    virtual unsigned char GetKeyStride(unsigned short) const = 0;
    virtual bool GetChannelPosed(unsigned short) const = 0;
private:
    virtual void GetActiveTimeRangeImpl(float& arBegin, float& arEnd) const;

public:
    static const NiRTTI ms_RTTI;
};

class NiFloatKey;

// src: PDB 1.10.155 (base, members, the size, 0x28)
class NiFloatData : public NiObject
{
public:
    unsigned int m_uiNumKeys;
    uint8_t unknown014[0x4];
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    uint8_t unknown025[0x3];
};


// src: PC_PDB_2019 0x141c49f30 (function name); src: PDB 1.10.155 (class, the nested struct, members,
// parameter names, bases and layouts)
// src: PDB 1.10.155 (base, the destructor, the constructors, the overrides declared, parameter names, the members used, at their offsets, static members, the size, 0x38)
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator
{
public:
    struct LinkInfo
    {
        LinkInfo();

        NiQuatTransform Start;
        NiQuatTransform End;
        BSFixedString Name;
    };

    void CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning);

    BSTreadTransfInterpolator(unsigned int auiNumLinks, BSTreadTransfInterpolator::LinkInfo* apLinks, NiFloatData* apLerpData);
    BSTreadTransfInterpolator();

    virtual ~BSTreadTransfInterpolator();
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey* GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;

    static const NiRTTI ms_RTTI;

    BSTreadTransfInterpolator::LinkInfo* Links;
    unsigned int uiNumLinks;
    float fCurrLerp;
    float fDiffLerp;
    unsigned int uiLastLerpIdx;
    NiPointer<NiFloatData> spLerpData;
};

void BSTreadTransfInterpolator::CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    if (pkDest->Links)
        delete[] pkDest->Links;
    pkDest->uiNumLinks = uiNumLinks;
    pkDest->Links = new LinkInfo[uiNumLinks];
    for (unsigned int uiLink = 0; uiLink < uiNumLinks; ++uiLink)
    {
        pkDest->Links[uiLink].Name = Links[uiLink].Name;
        pkDest->Links[uiLink].Start = Links[uiLink].Start;
        pkDest->Links[uiLink].End = Links[uiLink].End;
    }
    pkDest->spLerpData = spLerpData;
    pkDest->fCurrLerp = fCurrLerp;
    pkDest->fDiffLerp = fDiffLerp;
}
