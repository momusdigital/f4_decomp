// Functions of game/interface/companionapp/PipboyCompanionService in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string>
#include <new>
#include <cstdint>
#include "BSTSingletonSDM.h"
#include "BSTEventSink.h"
#include "types/BSFixedStringCS.h"
#include "types/BSCompanionConnection.h"
#include "types/BSCompanionIListener.h"

// @f4 0x1409fd380  game/interface/companionapp/PipboyCompanionService.cpp:129
namespace ns_PipboyCompanionService_SendDataUpdate {
class BSByteBuffer {
public:
    void Clear();

    uint8_t auiData00[0x18];
    uint8_t* pBuffer;  // +0x18
    uint8_t auiData20[8];
    uint64_t uiSize;   // +0x28
};

class BSBinarySerializer {
public:
    BSBinarySerializer(BSByteBuffer& arBuffer);

    BSByteBuffer* pBuffer;
};

class PipboyDataManager {
public:
    void SerializeChanges(BSBinarySerializer& arSerializer, bool abFullSync);

    uint8_t auiData00[0x15];
    bool bHasChanges;  // +0x15
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;  // the PipboyDataManager singleton

class BSCompanionConnection {
public:
    enum MESSAGE_TYPE : uint8_t {  // values not needed here
    };

    void QueueMessage(const uint8_t* apMessage, uint64_t aSize, MESSAGE_TYPE aType);
};

template <class T>
class BSCompanionService {
public:
    virtual ~BSCompanionService();

    uint32_t uiData08;
    BSSpinLock kConnectionLock;  // +0x0C
    uint32_t uiData14;
    BSCompanionConnection* pConnection;  // +0x18
    uint8_t auiData20[0x170];
    volatile bool bShuttingDown;  // +0x190 (read as a volatile flag)
    uint8_t auiData191[7];
};

class NiTexture;
class PipboyCompanionService : public BSCompanionService<PipboyCompanionService> {
public:
    void SendDataUpdate();

    void* pLocalMapRenderedSink;      // +0x198: BSTEventSink<LocalMapRendered::Event>
    void* pLocalMapPostRenderedSink;  // +0x1A0: BSTEventSink<LocalMapPostRendered::Event>
    volatile bool bFullSyncDone;  // +0x1A8
    volatile long UpdateSentThisFrame;  // +0x1AC
    uint8_t* pCachedMapData;  // +0x1B0
    uint32_t pCachedMapMemorySize;  // +0x1B8
    NiTexture* spLocalMapTexture;  // +0x1C0: NiPointer<NiTexture>
    BSByteBuffer SerializationBuffer;  // +0x1C8
};

// src: PC_PDB_2019 0x1409fd380
void PipboyCompanionService::SendDataUpdate()
{
    if (_InterlockedCompareExchange(&UpdateSentThisFrame, 1, 0) == 0) {
        BSAutoLock<BSSpinLock> kAutoLock(kConnectionLock);
        if (pConnection && !bShuttingDown) {
        PipboyDataManager* pManager = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
        if (!bFullSyncDone || pManager->bHasChanges) {
            BSBinarySerializer serializer(SerializationBuffer);
            pManager->SerializeChanges(serializer, !bFullSyncDone);
            pConnection->QueueMessage(SerializationBuffer.pBuffer, SerializationBuffer.uiSize, static_cast<BSCompanionConnection::MESSAGE_TYPE>(3));
            SerializationBuffer.Clear();
            bFullSyncDone = true;
        }
        }
    }
}
}   // namespace ns_PipboyCompanionService_SendDataUpdate

// @f4 0x1409fda70  game/interface/companionapp/PipboyCompanionService.cpp:206
namespace ns_PipboyCompanionService_CreateCommand {
extern void* AllocateDefaultAlignedBytes(size_t aSize);


extern "C" {
    extern BSFixedStringCS PipboyCompanionService_CommandIdKeySC;
    extern BSFixedStringCS PipboyCompanionService_CommandTypeKeySC;
    extern BSFixedStringCS PipboyCompanionService_CommandArgumentsKeySC;
}

namespace Json {

class Value {
public:
    uint64_t m_storage[5];
    Value& operator[](const char* key);
    unsigned int asUInt() const;
};

} // namespace Json

// src: PC_PDB_2019 0x1409fda70
class PipboyCommand {
public:
    uint64_t m_baseFields[4];

    static void* operator new(size_t aSize) {
        return AllocateDefaultAlignedBytes(aSize);
    }

    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arArgs);
};

class UseItemCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    UseItemCommand(unsigned int aId);
};

class DropItemCommand : public PipboyCommand {
public:
    uint64_t m_extra[5];
    DropItemCommand(unsigned int aId);
};

class SetQuickkeyCommand : public PipboyCommand {
public:
    uint64_t m_extra[5];
    SetQuickkeyCommand(unsigned int aId);
};

class ToggleComponentFavoriteCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    ToggleComponentFavoriteCommand(unsigned int aId);
};

class SortInventoryCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    SortInventoryCommand(unsigned int aId);
};

class ToggleQuestActiveStatusCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    ToggleQuestActiveStatusCommand(unsigned int aId);
};

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    uint64_t m_extra[2];
    SetCustomMapMarkerCommand(unsigned int aId);
};

class RemoveCustomMapMarkerCommand : public PipboyCommand {
public:
    RemoveCustomMapMarkerCommand(unsigned int aId);
};

class CheckFastTravelCommand : public PipboyCommand {
public:
    CheckFastTravelCommand(unsigned int aId);
};

class FastTravelCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    FastTravelCommand(unsigned int aId);
};

class ToggleRadioStationCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    ToggleRadioStationCommand(int aId);
};

class LocalMapSnapshotCommand : public PipboyCommand {
public:
    LocalMapSnapshotCommand(unsigned int aId);
};

class ClearIdleCommand : public PipboyCommand {
public:
    ClearIdleCommand(unsigned int aId);
};

class CheckHardcoreFastTravelCommand : public PipboyCommand {
public:
    uint64_t m_extra[1];
    CheckHardcoreFastTravelCommand(unsigned int aId);
};

// src: PC_PDB_2019 0x1409fda70
class PipboyCompanionService {
public:
    static PipboyCommand* CreateCommand(Json::Value& arCommandData);
};

// src: PC_PDB_2019 0x1409fda70
PipboyCommand* PipboyCompanionService::CreateCommand(Json::Value& arCommandData) {
    unsigned int uiId = arCommandData[PipboyCompanionService_CommandIdKeySC.QString()].asUInt();
    int iType = static_cast<int>(arCommandData[PipboyCompanionService_CommandTypeKeySC.QString()].asUInt());
    Json::Value& rArgs = arCommandData[PipboyCompanionService_CommandArgumentsKeySC.QString()];

    PipboyCommand* pCommand = nullptr;
    switch (iType) {
    case 5:
        pCommand = new ToggleQuestActiveStatusCommand(uiId);
        break;
    case 6:
        pCommand = new SetCustomMapMarkerCommand(uiId);
        break;
    case 7:
        pCommand = new RemoveCustomMapMarkerCommand(uiId);
        break;
    case 8:
        pCommand = new CheckFastTravelCommand(uiId);
        break;
    case 9:
        pCommand = new FastTravelCommand(uiId);
        break;
    case 12:
        pCommand = new ToggleRadioStationCommand(static_cast<int>(uiId));
        break;
    case 0:
        pCommand = new UseItemCommand(uiId);
        break;
    case 1:
        pCommand = new DropItemCommand(uiId);
        break;
    case 2:
        pCommand = new SetQuickkeyCommand(uiId);
        break;
    case 4:
        pCommand = new SortInventoryCommand(uiId);
        break;
    case 3:
        pCommand = new ToggleComponentFavoriteCommand(uiId);
        break;
    case 13:
        pCommand = new LocalMapSnapshotCommand(uiId);
        break;
    case 14:
        pCommand = new ClearIdleCommand(uiId);
        break;
    case 15:
        pCommand = new CheckHardcoreFastTravelCommand(uiId);
        break;
    default:
        break;
    }

    if (pCommand) {
        pCommand->Init(rArgs);
    }
    return pCommand;
}
}   // namespace ns_PipboyCompanionService_CreateCommand

// @f4 0x1409fe280  bscompanion/bscompanionservice.inl:42
namespace ns_BSCompanionService_PipboyCompanionService_ctor {
class PipboyCompanionService;
extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
// src: modding community, multiple-empty-base singleton hierarchy
 template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){BSTSingletonSDMBase_pinstanceS_PipboyCompanionService=static_cast<T*>(this);}
};namespace OnCompanionDisconnected {struct Event;}
class BSCompanionIListener {public:static BSCompanionIListener* Create();};
unsigned char* InitializeBSCompanionThread(unsigned char*);
class BSThread {
public:const void* vtable;unsigned char threadState[72];
};
class BSCompanionThread:public BSThread {
public:void* pThreadFuncCb;void* pThreadFuncArg;
    BSCompanionThread(){InitializeBSCompanionThread(reinterpret_cast<unsigned char*>(this));}
};
class BSSemaphore {
public:HANDLE handle;BSSemaphore(long initial=0,long maximum=1):handle(CreateSemaphoreA(0,initial,maximum,0)){}
};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
template<class T>class BSCompanionService:public BSTSingletonSDM<T,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<OnCompanionDisconnected::Event> {
public:
    virtual ~BSCompanionService();
    InitializedSpinLock ConnectionLock;BSCompanionConnection* pConnection;std::string Settings;
    BSCompanionIListener* pListener;BSCompanionThread ServiceThread;bool bShouldRun;
    BSCompanionThread ReceiveThread;BSSemaphore ReceiveStartSemaphore,ReceiveEndSemaphore;
    BSCompanionThread SendThread;BSSemaphore SendStartSemaphore,SendEndSemaphore;volatile bool bShouldCleanConnection;
    BSCompanionService();
};
class PipboyCompanionService:public BSCompanionService<PipboyCompanionService> {};
// src: PC_PDB_2019 0x1409fe280
template<>BSCompanionService<PipboyCompanionService>::BSCompanionService():ConnectionLock(),pConnection(0),pListener(BSCompanionIListener::Create()),bShouldRun(false){}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ctor

// @f4 0x1409fea70  bscompanion/bscompanionservice.inl:20
namespace ns_BSCompanionService_PipboyCompanionService_InitSDM {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class PipboyCompanionService;

template <class T>
class BSCompanionService {
public:
    static void InitSDM();
    void Initialize();
};

class PipboyCompanionService : public BSCompanionService<PipboyCompanionService> {
public:
    PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern char BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer[];

// src: PC_PDB_2019 0x1409fea70
template <>
void BSCompanionService<PipboyCompanionService>::InitSDM() {
    MemoryContextScope scope(0);
    if (!BSTSingletonSDMBase_pinstanceS_PipboyCompanionService)
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = new (BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer) PipboyCompanionService();
    BSTSingletonSDMBase_pinstanceS_PipboyCompanionService->Initialize();
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_InitSDM

// @f4 0x1409feca0  bscompanion/bscompanionservice.inl:205
namespace ns_BSCompanionService_PipboyCompanionService_ProcessConnection {
extern "C" {
__declspec(dllimport) unsigned long WaitForSingleObject(void* aHandle, unsigned long aTimeout);
__declspec(dllimport) long ReleaseSemaphore(void* aHandle, long aReleaseCount, long* aPreviousCount);
}

extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const char* apName) throw(); // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSCompanionConnection;

extern "C" void BSCompanionConnection_SyncSendMessage(BSCompanionConnection* apConnection, const unsigned char* apData, size_t auiSize, char aResult) throw();

struct BSCompanionConnection // src: PDB 1.10.155
{
    void** vtable; // 0x00
};

struct GameString {
    union {
        char buffer[0x10];
        const char* ptr;
    } data;
    size_t length;   // 0x10
    size_t capacity; // 0x18

    const char* c_str() const
    {
        return capacity >= 0x10 ? data.ptr : data.buffer;
    }
};

struct CompanionService // src: PDB 1.10.155
{
    void** vtable;                        // 0x00
    char pad08[4];                        // 0x08
    BSSpinLock ConnectionLock;            // 0x0c
    char pad14[4];                        // 0x14
    BSCompanionConnection* pConnection;   // 0x18
    GameString Settings;                  // 0x20
    char pad40[0xD0];                     // 0x40
    void* ReceiveStartSemaphore;          // 0x110
    void* ReceiveEndSemaphore;            // 0x118
    char pad120[0x60];                    // 0x120
    void* SendStartSemaphore;             // 0x180
    void* SendEndSemaphore;               // 0x188
    volatile bool bShouldCleanConnection; // 0x190
};

// Holds the connection lock for the duration of a scope.
struct ConnectionLockGuard
{
    BSSpinLock* pLock;

    ConnectionLockGuard(CompanionService* apService) throw() : pLock(&apService->ConnectionLock)
    {
        BSSpinLock_Lock(pLock, nullptr);
    }

    ~ConnectionLockGuard() throw()
    {
        if (pLock != nullptr) {
            uint32_t uiLockCount = pLock->lockCount;
            uint32_t uiRemaining = uiLockCount - 1;
            if (uiRemaining == 0) {
                pLock->owningThread = uiRemaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&pLock->lockCount, uiRemaining, uiLockCount);
            } else {
                _InterlockedDecrement((long*)&pLock->lockCount);
            }
        }
    }
};

// BSCompanionService<PipboyCompanionService>::ProcessConnection  // src: PDB 1.10.155
char BSCompanionService_PipboyCompanionService_ProcessConnection(CompanionService* thisPtr, BSCompanionConnection* apConnection)
{
    if (thisPtr->bShouldCleanConnection) {
        WaitForSingleObject(thisPtr->ReceiveEndSemaphore, 0xFFFFFFFF);
        WaitForSingleObject(thisPtr->SendEndSemaphore, 0xFFFFFFFF);

        ConnectionLockGuard connectionGuard(thisPtr);

        BSCompanionConnection* oldConnection = thisPtr->pConnection;
        if (oldConnection != nullptr)
            ((void (**)(BSCompanionConnection*, int))oldConnection->vtable)[0](oldConnection, 1);

        thisPtr->pConnection = nullptr;
        thisPtr->bShouldCleanConnection = false;
    }

    if (thisPtr->pConnection != nullptr) {
        BSCompanionConnection_SyncSendMessage(apConnection, nullptr, 0, ::BSCompanionConnection::CONNECTION_REFUSED);
        return 0;
    }

    {
        ConnectionLockGuard connectionGuard(thisPtr);

        const GameString* pSettings = &thisPtr->Settings;
        thisPtr->pConnection = apConnection;
        BSCompanionConnection_SyncSendMessage(apConnection, (const unsigned char*)pSettings->c_str(), thisPtr->Settings.length, 1);
    }

    ((void (**)(CompanionService*))thisPtr->vtable)[2](thisPtr);
    BSCompanionConnection* connection = thisPtr->pConnection;
    ((void (**)(BSCompanionConnection*, CompanionService*))connection->vtable)[3](connection, thisPtr);

    ReleaseSemaphore(thisPtr->ReceiveStartSemaphore, 1, nullptr);
    ReleaseSemaphore(thisPtr->SendStartSemaphore, 1, nullptr);

    ((void (**)(CompanionService*))thisPtr->vtable)[4](thisPtr);
    return 1;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ProcessConnection

// @f4 0x1409fefc0  bscompanion/bscompanionservice.inl:66
namespace ns_BSCompanionService_PipboyCompanionService_Shutdown {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

class BSCompanionThread {
public:
    uint64_t m_data[12];
    void Close();
};



class Target {
public:
    uint64_t m_unk00;
    uint32_t m_unk08;
    BSSpinLock m_lock;
    uint32_t m_unk14;
    BSCompanionConnection* m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    BSCompanionIListener* m_unk40;
    BSCompanionThread m_thread48;
    bool m_unkA8;
    BSCompanionThread m_threadB0;
    void* m_sem110;
    uint64_t m_unk118;
    BSCompanionThread m_thread120;
    void* m_sem180;

    void Shutdown();
};

void Target::Shutdown() {
    m_unkA8 = false;
    {
        LockGuard guard(&m_lock);
        if (m_unk18 && m_unk18->IsConnected()) {
            m_unk18->Disconnect();
        }
    }
    ReleaseSemaphore(m_sem110, 1, 0);
    ReleaseSemaphore(m_sem180, 1, 0);
    m_threadB0.Close();
    m_thread120.Close();
    m_thread48.Close();
    if (m_unk40) {
        delete m_unk40;
    }
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_Shutdown
