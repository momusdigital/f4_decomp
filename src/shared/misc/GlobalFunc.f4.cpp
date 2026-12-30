// Functions of shared/misc/GlobalFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiTextKey.h"

// @f4 0x1401cec80  shared/misc/GlobalFunc.cpp:358
namespace ns_RemoveEditorMarkers {
class NiRTTI;
class NiTimeController;
class NiAVObject;
class NiNode;
class NiObjectNET;


template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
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
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
};

class NiIntegerExtraData : public NiExtraData
{
public:
    unsigned int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    // Name of this inline accessor is a guess.
    bool IsFlagSet(unsigned int auiBit) const { return ((m_iValue >> auiBit) & 1) != 0; }
    static BSXFlags* Find(NiObjectNET* apObject);
};

class NiObjectNET : public NiObject
{
public:
    NiTimeController* GetController(const NiRTTI* apType) const;
};

class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};


class NiTimeController : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
};

// The controller found by its RTTI below (the RTTI object is the one NiControllerManager::GetRTTI returns).
class NiControllerManager : public NiTimeController
{
public:
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    NiPointer<NiObject> spUnknownC0;   // meaning unknown; handed to the visitor
};

namespace
{
struct EditorMarkerRemover
{
    NiPointer<NiObject> spUnknown;   // meaning unknown; taken from the controller manager
    NiPointer<NiNode> spRoot;

    EditorMarkerRemover(NiNode* apRoot) : spRoot(apRoot) {}
};
}

extern const NiRTTI NiControllerManager_ms_RTTI;
extern bool bLoadMarkers_uValue_str;

int BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover(NiNode* apRoot, EditorMarkerRemover& arVisitor);

// src: PC_PDB_2019 0x1401cec80
bool RemoveEditorMarkers(NiNode* apNode)
{
    bool bRemoved = false;
    BSXFlags* pFlags = BSXFlags::Find(apNode);
    if (pFlags && pFlags->IsFlagSet(5))   // bit 5 (0x20): editor marker
    {
        EditorMarkerRemover removeVisitor(apNode);
        NiControllerManager* pManager =
            static_cast<NiControllerManager*>(apNode->GetController(&NiControllerManager_ms_RTTI));
        if (pManager)
            removeVisitor.spUnknown = pManager->spUnknownC0.m_pObject;
        BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover(removeVisitor.spRoot, removeVisitor);
        if (!bLoadMarkers_uValue_str)
            pFlags->m_iValue &= ~0x20u;
        bRemoved = true;
    }
    return bRemoved;
}
}   // namespace ns_RemoveEditorMarkers

// @f4 0x1401cf3f0  shared/misc/GlobalFunc.cpp:1151
namespace ns_AddAlphaProperties {
// src: FNV recursive scene-child traversal reference. FO4 virtual slots, property creation/flagging and node child storage recovered independently.
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Ctor_NiAlphaProperty_ctor{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short flags,field2a;unsigned field2c;Ctor_NiAlphaProperty_ctor();};struct NiAVObject;struct Node{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;NiAVObject** children;unsigned short capacity,count;};struct Geometry{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;Ctor_NiAlphaProperty_ctor* property;};struct NiAVObject{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual Node* AsNode();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual Geometry* AsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual void IsLight();virtual void IsBhkNiCollisionObject();virtual void IsBhkBlendCollisionObject();virtual void IsBhkRigidBody();virtual void IsBhkLimitedHingeConstraint();virtual void IsbhkNPCollisionObject();virtual void CreateClone();virtual void LoadBinary();virtual void LinkObject();virtual void RegisterStreamables();virtual void SaveBinary();virtual void IsEqual();virtual void ProcessClone();virtual void PostLinkObject();virtual void StreamCanSkip();virtual void GetStreamableRTTI();virtual void GetBlockAllocationSize();virtual void GetGroup();virtual void SetGroup();virtual void IsNiControllerManager();virtual void UpdateControllers();virtual void PerformOp();virtual void SetProperty(Ctor_NiAlphaProperty_ctor*);};
void AddAlphaProperties(NiAVObject* apObject){if(!apObject)return;Geometry* geometry=apObject->AsGeometry();if(geometry){if(geometry->property)return;if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Ctor_NiAlphaProperty_ctor),0,false);Ctor_NiAlphaProperty_ctor* property=memory?new(memory)Ctor_NiAlphaProperty_ctor:0;property->flags|=1;apObject->SetProperty(property);return;}Node* node=apObject->AsNode();if(node){for(unsigned i=0;i<node->count;++i)AddAlphaProperties(node->children[i]);}}
}   // namespace ns_AddAlphaProperties

// @f4 0x1401cf6d0  shared/misc/GlobalFunc.cpp:487
namespace ns_FindTimeForNoteKey {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);

class BSFixedString
{
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* QString() const;
    const char* data;
};


struct NiTextKeyExtraData
{
    char pad[0x18];
    unsigned int count;
    NiTextKey* keys;
};

class NiControllerSequence
{
public:
    char pad[0x38];
    NiTextKeyExtraData* textKeys;
};


class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& name);
};

// src: PC_PDB_2019 0x1401cf6d0
float FindTimeForNoteKey(NiAVObject* pObject, const char* pcSequenceName, const char* pcKeyName)
{
    if (!pObject)
        return 0.0f;
    NiControllerManager* manager = NiControllerManager::GetNiControllerManager(pObject);
    if (manager) {
        NiControllerSequence* sequence = manager->GetSequenceByName(BSFixedString(pcSequenceName));
        if (sequence) {
            NiTextKeyExtraData* keys = sequence->textKeys;
            unsigned int count = keys->count;
            NiTextKey* array = keys->keys;
            size_t len = strlen(pcKeyName);
            if (len) {
                for (unsigned int i = 0; i < count; ++i) {
                    const char* text = array[i].m_kText.QString();
                    if (text && _strnicmp(text, pcKeyName, len) == 0)
                        return array[i].m_fTime;
                }
            }
        }
    }
    return 0.0f;
}
}   // namespace ns_FindTimeForNoteKey

// @f4 0x1401cf850  shared/misc/GlobalFunc.cpp:1492
namespace ns_ReadJSONFile {
namespace Json
{
    class Value;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject) { apObject->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kError = 1   // name is a guess: returned when the stream is not readable
    };

    class Location;

    // src: PC_PDB_2019 (vtable slots and fields as used by the resource code)
    class Stream
    {
    public:
        virtual ~Stream();                                                              // 0x00
        virtual ErrorCode DoOpen() = 0;                                                 // 0x08
        virtual void DoClose() = 0;                                                     // 0x10
        virtual uint64_t DoGetKey() const;                                              // 0x18
        virtual ErrorCode DoGetInfo(void* apInfo);                                      // 0x20
        virtual void DoClone(void* apClone) const;                                      // 0x28
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) = 0; // 0x30

        // src: reasoned (the flag and reference-count updates the engine inlines)
        ErrorCode Open()
        {
            uint32_t uiOld;
            do
            {
                uiOld = uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)(uiOld | 0xE), (long)uiOld) != uiOld);
            return DoOpen();
        }

        void Close()
        {
            uint32_t uiOld;
            do
            {
                uiOld = uiFlags;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)(uiOld & 0xFFFFFFF1), (long)uiOld) != uiOld);
            DoClose();
        }

        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
        {
            if (uiFlags & 1)
                return kError;
            return DoRead(apBuffer, auiBytes, auiRead);
        }

        void DecRef()
        {
            uint32_t uiFlagsNow = uiFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do
            {
                uiOld = uiFlagsNow;
                uiNew = uiOld - 0x1000;
                uiFlagsNow = (uint32_t)_InterlockedCompareExchange((long*)&uiFlags, (long)uiNew, (long)uiOld);
            } while (uiFlagsNow != uiOld);
            if ((uiNew & 0xFFFFF000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // 0x08
        uint32_t uiFlags;       // 0x0C
    };

    ErrorCode GetOrCreateStream(const char* apName, BSTSmartPointer<Stream>& arspStream, bool abWritable, Location* apLocation);
}

// src: PC_PDB_2019 (constructor, DoGetSize and DoRead signatures)
class BSSystemFile
{
public:
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_NONE = 0
    };

    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abSync, uint64_t auiBufferSize, bool abUnknown);
    ~BSSystemFile();

    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: reasoned (public wrappers keep the last error in the low bits of uiFlags)
    ErrorCode GetSize(uint64_t& auiSize)
    {
        ErrorCode eResult = DoGetSize(auiSize);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

    ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead)
    {
        ErrorCode eResult = DoRead(apBuffer, auiBytes, auiRead);
        uiFlags = (uiFlags & 0x80000000) | eResult;
        return eResult;
    }

private:
    ErrorCode DoGetSize(uint64_t& auiSize) const;
    ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;

    unsigned int uiFlags;   // 0x00: last error, high bit = unbuffered/overlapped mode
    void* hFile;            // 0x08
};

struct lambda_fd467079604679cd9eea2070834c9966   // src: PC_PDB_2019 0x1401cf850 (fndoParse)
{
    bool& bresult;
    Json::Value& arkData;

    void operator()(const char* apBuffer, uint64_t auiLength);
};

// src: PC_PDB_2019 0x1401cf850
bool ReadJSONFile(const char* apFilename, Json::Value& arkData)
{
    uint64_t uiread = 0;
    bool bresult = false;
    lambda_fd467079604679cd9eea2070834c9966 fndoParse = { bresult, arkData };
    BSTSmartPointer<BSResource::Stream> spstream;
    if (BSResource::GetOrCreateStream(apFilename, spstream, false, 0) == BSResource::kNone && spstream.pPtr)
    {
        if (spstream.pPtr->Open() == BSResource::kNone)
        {
            if (spstream.pPtr->uiTotalSize)
            {
                MemoryManager::AutoScrapBuffer kbuf(spstream.pPtr->uiTotalSize + 1, 8);
                spstream.pPtr->Read(kbuf.pPtr, spstream.pPtr->uiTotalSize, uiread);
                if (uiread == spstream.pPtr->uiTotalSize)
                    fndoParse((const char*)kbuf.pPtr, uiread);
            }
            spstream.pPtr->Close();
        }
    }

    if (!bresult)
    {
        BSSystemFile inFile(apFilename, BSSystemFile::AM_READ, BSSystemFile::OM_NONE, false, 0, false);
        uint64_t uilength;
        if (inFile.GetSize(uilength) == BSSystemFile::EC_NONE && uilength)
        {
            MemoryManager::AutoScrapBuffer kbuf(uilength + 1, 8);
            if (inFile.Read(kbuf.pPtr, uilength, uiread) == BSSystemFile::EC_NONE && uiread == uilength)
                fndoParse((const char*)kbuf.pPtr, uiread);
        }
    }
    return bresult;
}
}   // namespace ns_ReadJSONFile

// @f4 0x1401d1480  VC/deque:1221
namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_dtor {
// src: PC_PDB_2019 0x1401d1480 (std::deque<Json::Reader::ErrorInfo>::~deque, Shared/Misc/GlobalFunc.cpp)
// The game's STL calls msvcp110's _Container_base12 members through the DLL import, so the reduced std::deque
// below stands in for <deque>.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

namespace Json
{
    class Reader
    {
    public:
        class ErrorInfo;
    };
}

namespace std
{
    struct _Container_proxy;

    // src: STL <xutility> (VS2012), the msvcp110 export
    struct _Container_base12
    {
        __declspec(dllimport) ~_Container_base12();
        __declspec(dllimport) void _Orphan_all();

        _Container_proxy* _Myproxy;
    };

    // src: STL <xmemory0> (VS2012), reduced; the game's global operator delete goes to the MemoryManager
    template <class T>
    class allocator
    {
    public:
        template <class U>
        struct rebind
        {
            typedef allocator<U> other;
        };

        allocator() {}
        template <class U>
        allocator(const allocator<U>&) {}

        void deallocate(T* p, size_t) { MemoryManager::GetSingleton().Deallocate(p, false); }
        void destroy(T*) {}
    };

    // src: STL <deque> (VS2012), reduced
    template <class T, class Alloc>
    class _Deque_alloc : public _Container_base12
    {
    public:
        ~_Deque_alloc() { _Free_proxy(); }

        void _Free_proxy()
        {
            typename Alloc::template rebind<_Container_proxy>::other _Alproxy;
            this->_Orphan_all();
            _Alproxy.destroy(this->_Myproxy);
            _Alproxy.deallocate(this->_Myproxy, 1);
            this->_Myproxy = 0;
        }

        T** _Map;
        size_t _Mapsize;
        size_t _Myoff;
        size_t _Mysize;
    };

    template <class T, class Alloc>
    class deque : public _Deque_alloc<T, Alloc>
    {
    public:
        ~deque() { _Tidy(); }

    protected:
        void _Tidy();
    };

    template deque<Json::Reader::ErrorInfo, allocator<Json::Reader::ErrorInfo> >::~deque();
}
}   // namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_dtor
