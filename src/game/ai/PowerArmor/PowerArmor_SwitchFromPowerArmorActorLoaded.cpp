#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "ActorValue.h"
#include "BSTSingletonImplicit.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"

class ActorValueInfo;
class AIProcess;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  src: modding community (MemoryContextTracker)
struct MemoryContextTracker
{
    explicit MemoryContextTracker(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextTracker() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            arHandle.iBits = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

// src: PC_PDB_2019 (PROCESS_TYPE)
enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_NONE = 4
};

// src: PC_PDB_2019 (BaseExtraList)

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool GetPowerArmorHandle(ObjectRefHandle& arPowerArmorFurnitureHandle) const;
    void SetPowerArmorState(char acState);
    void SetPowerArmorCollisionGroup(unsigned int auiGroup);
    void AddBadPositionExtra();

    void* pVtable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // AIProcess::GetOccupiedFurniture.
    ObjectRefHandle GetOccupiedFurniture() const;
};

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    static unsigned int SetReferenceCollisionGroupToCamera(TESObjectREFR& arRef);
};



// The actor's virtual slots past TESForm's.  src: PC_PDB_2019 (Actor vtable)
class ActorVirtuals : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);   // slot 205 (+0x668)
};

PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);
void Actor_DisableCollision(const Actor* apActor);
void Actor_DeleteModifiers(Actor* apActor, const ActorValueInfo& arInfo);
void RedoUndoLimbCrippledEffects(Actor& arActor, bool abRedo);

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern float fAPRestoredOnPowerArmorExit_uValue_str;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern ActorValueInfo* pModLimbConditionActorValuesA[6];

namespace PowerArmor
{
class EventHandler
{
public:
    void RemoveListener();
};
}

extern PowerArmor::EventHandler PowerArmor_EventHandlerInstance;

namespace PowerArmor
{

void FinalizePowerArmorExit(Actor& arActor);
void ApplyDamageToBatteryItem(TESObjectREFR& arArmorFurniture, float afBatteryHealth);

// src: PC_PDB_2019 0x1409ceb40
void SwitchFromPowerArmorActorLoaded(Actor& arWearer, PROCESS_TYPE aProcessTypeOverride)
{
    ObjectRefHandle hArmorFurniture;
    hArmorFurniture.iBits = BSUntypedPointerHandle_21_5_hNull;
    if (!arWearer.spExtraList.pPtr->GetPowerArmorHandle(hArmorFurniture))
        return;

    MemoryContextTracker kTracker(0x65);
    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
    PROCESS_TYPE eprocessType = aProcessTypeOverride;
    if (eprocessType == PROCESS_TYPE_NONE)
        eprocessType = Actor_GetProcessLevel(&arWearer);
    if (sparmorFurniture)
    {
        arWearer.spExtraList.pPtr->SetPowerArmorState(6);
        if (arWearer.pCurrentProcess && arWearer.pCurrentProcess->GetOccupiedFurniture().iBits == BSUntypedPointerHandle_21_5_hNull && eprocessType == PROCESS_TYPE_HIGH)
        {
            Actor_DisableCollision(&arWearer);
            NiPointer<Actor> spcameraTarget;
            static_cast<PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera)->GetCameraTarget(spcameraTarget);
            if (spcameraTarget == &arWearer)
            {
                ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
                pExtraList->SetPowerArmorCollisionGroup(PlayerCamera::SetReferenceCollisionGroupToCamera(*sparmorFurniture));
            }
            static_cast<ActorVirtuals&>(arWearer).PutActorInChairBedQuick(sparmorFurniture, 0);
        }
        PowerArmor_EventHandlerInstance.RemoveListener();

        const ActorValueInfo& rbattery = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
        float fbattery = arWearer.GetActorValue(rbattery);
        if (fbattery > 0.0f)
        {
            fbattery /= PowerArmor_fNewBatteryCapacity_uValue_str;
            if (!(fbattery >= 1.0f))
                ApplyDamageToBatteryItem(*sparmorFurniture, fbattery);
        }
        else
        {
            const float fRestore = fAPRestoredOnPowerArmorExit_uValue_str;
            const ActorValueInfo& rActionPoints = *BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS;
            arWearer.RestoreActorValue(rActionPoints, fRestore);
        }

        for (uint32_t i = 0; i < 6; ++i)
            Actor_DeleteModifiers(&arWearer, *pModLimbConditionActorValuesA[i]);
        const ActorValueInfo& rbatteryValue = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
        arWearer.SetActorValue(rbatteryValue, 0.0f);
        Actor_DeleteModifiers(&arWearer, *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY);

        if (eprocessType > PROCESS_TYPE_HIGH)
        {
            arWearer.spExtraList.pPtr->AddBadPositionExtra();
            FinalizePowerArmorExit(arWearer);
        }

        {
            ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
            BSAutoWriteLock kLock(&pExtraList->kExtraRWLock);
            pExtraList->kExtraData.RemoveExtra(0xcd);
        }
        {
            ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
            BSAutoWriteLock kLock(&pExtraList->kExtraRWLock);
            pExtraList->kExtraData.RemoveExtra(0xce);
        }

        RedoUndoLimbCrippledEffects(arWearer, true);
    }
}
}
