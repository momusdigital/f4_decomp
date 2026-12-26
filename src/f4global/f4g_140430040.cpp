#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <float.h>

// src: PC_PDB_2019 0x140430040

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern const char DAT_142c4bb83[];
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c4b1f0;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class FixedLengthMemoryManagementPol {
};

template <class T, int N, class Policy>
class BSStringT {
public:
    __forceinline BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0)
    {
        size_t uiLength = strlen(apString);
        size_t uiSize = uiLength + 1;
        if (uiSize) {
            pString = aBuffer;
            sMaxLen = N;
            if (uiSize > N)
                uiSize = N;
        }
        if (uiSize <= uiLength)
            uiLength = uiSize - 1;
        if (pString) {
            if (sMaxLen >= 1) {
                size_t uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (uint16_t)(uiLength <= 0xFFFF ? uiLength : 0xFFFF);

            } else {
                sLen = 0;
            }
        }
    }

    bool Set(const T* apString, size_t auiMaxLength);

    uint32_t GetLength() const { return sLen == 0xFFFF ? (uint32_t)strlen(pString) : sLen; }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T aBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

bool operator==(const BSFixedString& arLeft, const char* apRight);

extern BSFixedString DAT_1458d3500;
extern BSFixedString DAT_1458d3508;

class BGSLoadGameBuffer {
public:
    char* LoadStringA(char* apBuffer);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class IAnimationStreamReadBase_FUN_140f8f910 {
public:
    ~IAnimationStreamReadBase_FUN_140f8f910();

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);
};

class IAnimationStreamRead : public IAnimationStreamReadBase_FUN_140f8f910 {
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* apBuffer) : pBuffer(apBuffer) {}

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);

    BGSLoadFormBuffer* pBuffer;
};

class NiObjectNET {
public:
    virtual ~NiObjectNET();
};

struct NiUpdateData {
    NiUpdateData(float afTime, uint32_t auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiUpdateMask(0), uiRenderObjects(0) {}

    float fTime;
    void* pCamera;
    uint32_t uiFlags;
    uint32_t uiUpdateMask;
    uint32_t uiRenderObjects;
};

class NiAVObject : public NiObjectNET {
public:
    void FUN_141ba3c40(NiUpdateData& arData);
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile long iLock;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    char pad08[0x20 - 0x08];
    float fValue;
    bool bFlag;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    char pad00[0x18];
};

class ExtraDataList {
public:
    void SetLastFinishedSequence(const char* apSequence);

    long iRefCount;
    uint32_t uiPad04;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;
};

class TESForm {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* GetCurrent3D() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad1B;
    uint32_t uiPad1C;
};

class TESBoundObject : public TESForm {
};

class BGSOpenCloseForm {
public:
    static bool IsOpenCloseForm(TESForm* apForm);
};

namespace BSPrecomputedVisibility {
namespace DoorStateData {
void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
}
}

class BipedAnim;
struct LoadBipedObjectsFunctor {
    LoadBipedObjectsFunctor(IAnimationStreamRead& arStream) : pStream(&arStream) {}

    IAnimationStreamRead* pStream;
};

class BipedAnim {
public:
    ~BipedAnim();

    void FUN_140432bf0(LoadBipedObjectsFunctor& arFunctor);

    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;
};

class BipedPointer {
public:
    BipedPointer(const BipedPointer& arPointer) : pBiped(arPointer.pBiped)
    {
        if (pBiped)
            _InterlockedIncrement(&pBiped->iRefCount);
    }
    ~BipedPointer()
    {
        BipedAnim* pOld = pBiped;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    BipedAnim* operator->() const { return pBiped; }
    operator BipedAnim*() const { return pBiped; }

    BipedAnim* pBiped;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
};

class BSTEventSink_FUN_A {
public:
    virtual ~BSTEventSink_FUN_A();
};
class BSTEventSink_FUN_B {
public:
    virtual ~BSTEventSink_FUN_B();
};
class BSTEventSink_FUN_C {
public:
    virtual ~BSTEventSink_FUN_C();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct ActorValueEventSource {
    char pad00[0x58];
};

class TESObjectCELL;
class TESObjectREFR;

class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
};

struct OBJ_REFR {
    float afAngle[4];
    float afLocation[4];
    TESBoundObject* pObjectReference;
    uint64_t uiPad28;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint16_t usFlags;
    bool GetQueued() const { return (usFlags >> 10) & 1; }
    bool GetAdded() const { return (usFlags >> 9) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink_FUN_A, public BSTEventSink_FUN_B, public BSTEventSink_FUN_C, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public ActorValueEventSource {
public:
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual const BipedPointer& GetBiped(bool abFirstPerson) const;

    virtual NiAVObject* Get3D() const;

    static bool LoadControllerManager(NiControllerManager* apManager, BGSLoadFormBuffer* apBuffer, float afTime);
    bool SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition);
    bool LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer);

    bool IsAnimationQueued() const { return pLoadedData ? pLoadedData->GetQueued() : false; }
    bool IsAnimationAdded() const { return pLoadedData ? pLoadedData->GetAdded() : false; }
    void ClearAnimationAdded()
    {
        if (pLoadedData)
            pLoadedData->usFlags &= ~0x200;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

bool TESObjectREFR::LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        if (!LoadAnimationGraphManager(loadStream)) {
            NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager(TESObjectREFR::Get3D());
            char acBuffer[260];
            apLoadGameBuffer->LoadStringA(acBuffer);
            BSStringT<char, 260, FixedLengthMemoryManagementPol> strlastFinishedSequence(acBuffer);
            if (strlastFinishedSequence.GetLength()) {
                spExtraList->SetLastFinishedSequence(strlastFinishedSequence.c_str());
                float fposition;
                if (BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference)) {
                    if (DAT_1458d3500 == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(DAT_1458d3508.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
                        fposition = DAT_142c4b1f4;
                    } else if (DAT_1458d3508 == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(DAT_1458d3500.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
                        fposition = DAT_142c4b1f4;
                    } else {
                        fposition = DAT_142c48d68;
                    }
                } else {
                    fposition = DAT_142c48d68;
                }
                SetSequencePosition(pmanager, strlastFinishedSequence.c_str(), fposition);
            }
            if (LoadControllerManager(pmanager, apLoadGameBuffer, DAT_142c4b1f0))
                TESObjectCELL::QueueAnimatedRefOperation(this, true);
        }
        if (IsAnimationQueued()) {
            ExtraDataList* pList = spExtraList;
            BSExtraData* pdataA;
            {
                BSAutoReadLock lock(&pList->kLock);
                pdataA = pList->kExtraData.GetExtraData(0x10);
            }
            if (pdataA) {
                pdataA->fValue = 1.0f;
                pdataA->bFlag = false;
                if (IsAnimationAdded()) {
                    TESObjectCELL::QueueAnimatedRefOperation(this, true);
                    ClearAnimationAdded();
                }
            }
        }
        LoadBipedObjectsFunctor loadObjectsFunctor(loadStream);
        BipedPointer spbiped3rd(GetBiped(false));
        bool bshouldload3rd = true;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldload3rd);
        if (bshouldload3rd && spbiped3rd)
            spbiped3rd->FUN_140432bf0(loadObjectsFunctor);
        bool bshouldLoad1st = false;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldLoad1st);
        BipedPointer spbiped1st(GetBiped(true));
        if (bshouldLoad1st && spbiped1st && spbiped1st != spbiped3rd)
            spbiped1st->FUN_140432bf0(loadObjectsFunctor);
        NiAVObject* p3D = GetCurrent3D();
        if (p3D) {
            NiUpdateData updateData(0.0f, 3);
            p3D->FUN_141ba3c40(updateData);
        }
    }
    return true;
}
