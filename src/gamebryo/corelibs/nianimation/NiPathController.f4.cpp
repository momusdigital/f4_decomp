// Functions of gamebryo/corelibs/nianimation/NiPathController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPointer.h"
#include "types/NiPosData.h"
#include "types/NiFloatData.h"

// @f4 0x141c40a60  gamebryo/corelibs/nianimation/NiPathController.cpp:653
namespace ns_NiPathController_CreateObject {
// Gamebryo reference-counted object base.  src: PC_PDB_2019 (class key)
class NiObject : public NiRefObject {
public:
    // Gamebryo objects come from the engine heap; a failed allocation yields null.
    static void* operator new(size_t uiSize) throw() { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pvMem) throw() { MemoryManager::Instance().Deallocate(pvMem, false); }
};


// Animation controller base (0x48 bytes).  src: PC_PDB_2019 (size); its own constructor is out of line.
class NiTimeController : public NiObject {
public:
    NiTimeController();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext_m_pObject;
};


// Gamebryo flag word with bit helpers.  src: Gamebryo naming
template <class T, class Owner>
class NiTFlags {
public:
    NiTFlags() : m_kFlags(0) {}

    void SetFlags(T kFlags) { m_kFlags = kFlags; }
    void SetBit(T kFlag, bool bSet)
    {
        if (bSet)
            m_kFlags |= kFlag;
        else
            m_kFlags &= ~kFlag;
    }

    T m_kFlags;
};

// Moves its target along a path curve.  src: PC_PDB_2019 (layout)
class NiPathController : public NiTimeController {
public:
    enum BankDir
    {
        BANK_NEG = -1,
        BANK_POS = 1
    };

    // m_uFlags
    enum
    {
        CVDATAUPTODATE_MASK = 0x0001,
        CURVETYPELOOP_MASK = 0x0002,
        ALLOWFLIP_MASK = 0x0004,
        BANK_MASK = 0x0008,
        CONSTVELOCITY_MASK = 0x0010,
        FOLLOW_MASK = 0x0020,
        FLIP_MASK = 0x0040
    };

    static NiObject* CreateObject();

    void SetAllowFlip(bool bSet) { m_uFlags.SetBit(ALLOWFLIP_MASK, bSet); }
    void SetConstVelocity(bool bSet) { m_uFlags.SetBit(CONSTVELOCITY_MASK, bSet); }
    void SetFollow(bool bSet) { m_uFlags.SetBit(FOLLOW_MASK, bSet); }
    void SetFlip(bool bSet) { m_uFlags.SetBit(FLIP_MASK, bSet); }
    void SetCycleTypeLoop(bool bLoop) { m_uFlags.SetBit(CURVETYPELOOP_MASK, bLoop); }
    void SetCVDataUpToDate(bool bUpToDate) { m_uFlags.SetBit(CVDATAUPTODATE_MASK, bUpToDate); }

private:
    NiPathController(NiPosData* pPathData = 0, NiFloatData* pPctData = 0) :
        m_spPathData(pPathData),
        m_spPctData(pPctData)
    {
        // Q14: the reset goes through a reference to the flag word, as a direct m_uFlags.SetFlags(0) would let the
        // compiler fold the bit updates below into one store; each of them stays a read-modify-write of the word.
        NiTFlags<unsigned short, NiPathController>& kFlags = m_uFlags;
        kFlags.SetFlags(0);
        m_uiLastPathIdx = 0;
        m_uiLastPctIdx = 0;
        SetAllowFlip(false);
        SetConstVelocity(false);
        SetFollow(false);
        m_fMaxBankAngle = 0.0f;
        m_fSmoothing = 0.0f;
        m_sFollowAxis = 0;
        m_eBankDir = BANK_POS;
        SetFlip(false);
        SetCycleTypeLoop(true);
        m_fMaxCurvature = 0.0f;
        m_pfPartialLength = 0;
        m_fTotalLength = -1.0f;
        SetCVDataUpToDate(true);
    }

public:
    NiTFlags<unsigned short, NiPathController> m_uFlags;   // 0x48
    unsigned int m_uiLastPathIdx;                         // 0x4c
    unsigned int m_uiLastPctIdx;                          // 0x50
    NiPointer<NiPosData> m_spPathData;                    // 0x58
    NiPointer<NiFloatData> m_spPctData;                   // 0x60
    float* m_pfPartialLength;                             // 0x68
    float m_fTotalLength;                                 // 0x70
    float m_fMaxBankAngle;                                // 0x74
    float m_fSmoothing;                                   // 0x78
    short m_sFollowAxis;                                  // 0x7c
    float m_fMaxCurvature;                                // 0x80
    BankDir m_eBankDir;                                   // 0x84
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t uiContext) throw() : uiSaved(etMemContextS) { etMemContextS = uiContext; }
    ~AllocationContextScope() throw() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// Creates a controller, with the thread's allocation context switched to 0x74 while it is allocated.
// src: PC_PDB_2019 0x141c40a60
NiObject* NiPathController::CreateObject()
{
    AllocationContextScope kScope(0x74);
    return new NiPathController;
}
}   // namespace ns_NiPathController_CreateObject
