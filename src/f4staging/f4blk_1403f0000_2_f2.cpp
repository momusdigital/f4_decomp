// src/f4staging/f4blk_1403f0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>

// @f4 0x1403f2c70
namespace f4m_1403f2c70 {
// Moves a reference's animation sequence to a given time: activates the named sequence alone, clamps the time
// to its key range, resets the Havok simulation and updates the 3D once at that time.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiCamera;

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData {
public:
    float fTime;          // src: modding community
    NiCamera* pCamera;    // src: modding community
    uint32_t uiFlags;     // src: reasoned name
    uint32_t unk14;
    uint32_t unk18;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject : public NiObject {
public:
    // src: PC_PDB_2019 0x141ba3be0
    void Update(NiUpdateData& arData);
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject {
public:
    // src: PC_PDB_2019 0x141d81150
    static void ResetSim(NiAVObject* apObject, bool __formal);
};

// src: PC_PDB_2019 (NiControllerSequence)
class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE = 0
    };

    // src: PC_PDB_2019 0x141c157b0
    virtual bool Deactivate(float fEaseOutTime, bool bTransition);

    // src: PC_PDB_2019 0x141c15670
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq,
        bool bTransition);

    const BSFixedString& GetName() const { return m_kName; }
    AnimState GetState() const { return m_eState; }

    BSFixedString m_kName;              // 0x10
    uint32_t m_uiArraySize;             // 0x18
    uint32_t m_uiArrayGrowBy;           // 0x1c
    void* m_pkInterpArray;              // 0x20
    void* m_pkIDTagArray;               // 0x28
    float m_fSeqWeight;                 // 0x30
    void* m_spTextKeys;                 // 0x38
    uint32_t m_eCycleType;              // 0x40
    float m_fFrequency;                 // 0x44
    float m_fBeginKeyTime;              // 0x48
    float m_fEndKeyTime;                // 0x4c
    float m_fLastTime;                  // 0x50
    float m_fWeightedLastTime;          // 0x54
    float m_fLastScaledTime;            // 0x58
    NiControllerManager* m_pkOwner;     // 0x60
    AnimState m_eState;                 // 0x68
    float m_fOffset;                    // 0x6c
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiControllerSequence> >); the element is the pointer the NiPointer holds
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// src: PC_PDB_2019 (NiTPrimitiveSet<NiControllerSequence *>)
template <class T>
class NiTPrimitiveSet {
public:
    unsigned int GetSize() const { return m_uiUsed; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x00
    unsigned int m_uiAlloced;   // 0x08
    unsigned int m_uiUsed;      // 0x0c
};

// src: PC_PDB_2019 (NiTimeController)
class NiTimeController : public NiObject {
public:
    enum {
        ACTIVE_MASK = 0x0008
    };

    void SetActive(bool bActive)
    {
        if (bActive) {
            m_usFlags |= ACTIVE_MASK;
        } else {
            m_usFlags &= ~ACTIVE_MASK;
        }
    }

    unsigned short m_usFlags;   // 0x10
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: PC_PDB_2019 (NiControllerManager)
class NiControllerManager : public NiTimeController {
public:
    // src: PC_PDB_2019 0x14042a760
    void DeactivateAll(float fEaseOutTime)
    {
        for (unsigned int ui = 0; ui < m_kActiveSequences.GetSize(); ui++) {
            m_kActiveSequences.GetAt(ui)->Deactivate(fEaseOutTime, false);
        }
    }

    NiTObjectArray<NiControllerSequence*> m_kSequenceArray;     // 0x48
    NiTPrimitiveSet<NiControllerSequence*> m_kActiveSequences;  // 0x60
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA {
    uint64_t unk00;
    NiAVObject* data3D;   // 0x08  src: modding community
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
};

class TESObjectREFR;

// The reference whose 3D is being loaded on this thread, and that 3D (TESObjectREFR::pBackgroundLoadingRef and
// TESObjectREFR::pBackgroundLoading3D in the PDB, thread-local; the symbol map names neither).
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;
extern __declspec(thread) NiAVObject* DAT_146a8c718;

// src: RTTI (TESObjectREFR: TESForm, BSHandleRefObject, ...); only the first two bases are modelled
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: PC_PDB_2019 0x140405e50
    virtual NiAVObject* Get3D() const
    {
        NiAVObject* p3D = 0;
        if (this == DAT_146a8c720) {
            p3D = DAT_146a8c718;
        } else if (pLoadedData) {
            p3D = pLoadedData->data3D;
        }
        return p3D;
    }

    bool SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    void* pParentCell;              // 0xb8
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    LOADED_REF_DATA* pLoadedData;   // 0xf0

};

// src: PC_PDB_2019 0x1403f2c70
bool TESObjectREFR::SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition)
{
    // The game inlines the 3D lookup here, so the call names the class.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    if (!apManager || !p3D) {
        return false;
    }

    unsigned int uiSize = apManager->m_kSequenceArray.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++) {
        NiControllerSequence* pSequence = apManager->m_kSequenceArray.GetAt(ui);
        if (pSequence && !strcmp(pSequence->GetName().QString(), apSequence)) {
            apManager->DeactivateAll(0.0f);
            apManager->SetActive(true);
            if (pSequence->GetState() == NiControllerSequence::INACTIVE) {
                pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            }

            // Clamp the time to the sequence's key range; before the start the offset is left unknown.
            float fOffset = afPosition;
            if (afPosition < pSequence->m_fBeginKeyTime) {
                fOffset = -FLT_MAX;
                afPosition = pSequence->m_fBeginKeyTime;
            } else if (afPosition > pSequence->m_fEndKeyTime) {
                fOffset = pSequence->m_fEndKeyTime;
                afPosition = pSequence->m_fEndKeyTime;
            }
            pSequence->m_fOffset = fOffset;

            bhkNPCollisionObject::ResetSim(p3D, true);
            NiUpdateData UpdateData = { afPosition, 0, 1, 0, 0 };
            p3D->Update(UpdateData);
            pSequence->Deactivate(0.0f, false);
            apManager->SetActive(false);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1403f2c70

// @f4 0x1403f2e80
namespace f4m_1403f2e80 {
extern float DAT_1458d08b4; // the default scale

// src: reasoned (an entry with a name at 0x10 and a count at 0x68)
struct Entry_1403f2e80
{
    uint8_t  unk00[0x10];
    uint8_t  name[0x58]; // 0x10
    uint32_t count;      // 0x68
};

// src: reasoned
struct Form_1403f2e80
{
    bool HasEntries() const { uint8_t f = flags >> 3; return f & 1; }

    uint8_t           unk00[0x10];
    volatile uint8_t  flags;      // 0x10
    uint8_t           unk11[0x3F];
    Entry_1403f2e80** entries;    // 0x50
    uint8_t           unk58[2];
    uint16_t          numEntries; // 0x5A
};

const char* FUN_141b41fe0(void* name);
uint32_t    FUN_140d09c10(void* writer);
void        FUN_140d09b30(void* writer, const char* name, void* unk);
void        FUN_140415660(Entry_1403f2e80* entry, void* writer, float scale);
void        FUN_140d09d80(void* writer, uint32_t count, uint32_t start);

// Writes every used entry of the form (scaled; -1 means the default scale), then closes the list with the count.
void FUN_1403f2e80(Form_1403f2e80* form, void* writer, float scale)
{
    if (scale == -1.0f)
        scale = DAT_1458d08b4;
    uint32_t written = 0;
    uint32_t start = FUN_140d09c10(writer);
    if (form && form->HasEntries())
    {
        for (uint32_t i = 0; i < form->numEntries; ++i)
        {
            Entry_1403f2e80* entry = form->entries[i];
            if (entry && entry->count)
            {
                FUN_140d09b30(writer, FUN_141b41fe0(entry->name), NULL);
                FUN_140415660(entry, writer, scale);
                ++written;
            }
        }
    }
    FUN_140d09d80(writer, written, start);
}
}   // namespace f4m_1403f2e80
