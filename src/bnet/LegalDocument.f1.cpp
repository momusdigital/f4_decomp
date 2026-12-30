// Functions of bnet/LegalDocument in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426baf50
// Heap allocation hook of the battle.net client code.
extern void* (__cdecl* bnet_impl_Memory_s_allocator)(unsigned __int64);
extern char bnet_LegalDocumentContent_s_fixedPool;

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    enum BNetError : unsigned __int64;

    // Owning pointer: the object plus the function that frees it.
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;                    // 0x00
        void (*pDeleter)(void*);       // 0x08

        UniquePtr() : pObject(0), pDeleter(0) {}

        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }

        UniquePtr& operator=(UniquePtr&& arOther)
        {
            void (*pOldDeleter)(void*) = pDeleter;
            pDeleter = arOther.pDeleter;
            arOther.pDeleter = pOldDeleter;
            T* pOldObject = pObject;
            pObject = arOther.pObject;
            arOther.pObject = pOldObject;
            if (arOther.pDeleter)
                arOther.pDeleter(arOther.pObject);
            arOther.pObject = 0;
            return *this;
        }
    };

    // Text with a 512 character inline buffer.
    struct FixedString
    {
        char* pText;                   // 0x000
        unsigned __int64 uiLength;     // 0x008
        char acBuffer[512];            // 0x010

        FixedString() : uiLength(0) { acBuffer[0] = 0; }
    };

    class HttpResponseInfo
    {
    public:
        void* pRequest;                // 0x00
        __int64 iStatusCode;           // 0x08
        FixedString kHeaders;          // 0x10
        FixedString kBody;             // 0x220

        HttpResponseInfo() : pRequest(0), iStatusCode(-1) {}
    };

    class FileChunk;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}
        virtual void Call() = 0;
        virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    };

    template <class T, class I>
    class Callback : public BaseCallback
    {
    public:
        unsigned __int64 uiOperationId;   // 0x08
        bool bHasData;                    // 0x10
        T kData;                          // 0x18
        I kInfo;                          // 0x28

        Callback() : uiOperationId(~0ULL), bHasData(false) {}
        virtual ~Callback() {}
        virtual UniquePtr<Callback> MakePtr() = 0;
        virtual UniquePtr<Callback> Clone() const = 0;
    };

    template <class C, class O>
    class CallbackBind : public C
    {
    public:
        typedef void (O::*Handler)(unsigned __int64, UniquePtr<FileChunk>&&, BNetError, const HttpResponseInfo&);

        O* pOwner;                     // 0x458
        Handler pHandler;              // 0x460

        CallbackBind(O* apOwner, Handler apHandler) : pOwner(apOwner), pHandler(apHandler) {}
        virtual void Call();
        virtual UniquePtr<BaseCallback> BaseClone() const;
        virtual UniquePtr<C> MakePtr();
        virtual UniquePtr<C> Clone() const;
    };

    typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;
    typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
}

// Growing byte buffer that receives the downloaded text.
struct Buffer
{
    void* pAllocator;                  // 0x00
    char* pData;                       // 0x08
    char* pEnd;                        // 0x10
    char* pCapacity;                   // 0x18
    bool bUnknown20;                   // 0x20, meaning unknown

    Buffer() : pAllocator(&bnet_LegalDocumentContent_s_fixedPool), pData(0), pEnd(0), pCapacity(0), bUnknown20(false) {}
};

// Download request for one file (the constructor at 0x14261f320).
namespace bnet_FileDownloader_ctor_2
{
    class LocalC
    {
    public:
        char acUnknown000[0x128];          // request state, not used here
        unsigned __int64 uiOperationId;    // 0x128

        LocalC(const char* apUrl, char* apBuffer, unsigned int auiLimit, const bnet::BaseCallback& arCallback,
                    void* const& arUnknown, void* apContext);
    };
}

class ContextSource
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void* GetContext();
};

struct Client
{
    void* pUnknown00;                  // meaning unknown
    ContextSource kSource;   // 0x08
};

extern Client* bnet_g_bnet;

bnet::UniquePtr<Buffer> bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent(Buffer* apBuffer);
void bnet_impl_PooledBuffer_resize(Buffer* apBuffer, unsigned int auiSize);

namespace bnet
{
    template <class T, unsigned N>
    struct FixedStorage
    {
        T* first;                      // 0x00
        T* last;                       // 0x08
        T* limit;                      // 0x10
        unsigned __int64 length;       // 0x18
        T local[N];                    // 0x20, used until the text grows
    };

    class LegalDocument
    {
    public:
        // src: PDB 1.10.155 ?CreateDownloader@LegalDocument@bnet@@AEAAPEAVFileDownloader@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z // src: PC_PDB_2019 0x1426baf50
        bnet_FileDownloader_ctor_2::LocalC* CreateDownloader(const VoidCallback& arCallback);

    private:
        void OnChunkDownloaded(unsigned __int64 aOperationId, UniquePtr<FileChunk>&& aspChunk, BNetError aeError,
                           const HttpResponseInfo& arInfo);

        void* pUnknown000;                         // 0x000
        FixedStorage<char, 0xd0> kUrl;             // 0x008
        UniquePtr<Buffer> kContent;      // 0x0f8
        unsigned __int64 uiUnknown108;             // 0x108
        UniquePtr<VoidCallback> kCallback;         // 0x110
        unsigned __int64 uiUnknown120;             // 0x120
    };
}

bnet_FileDownloader_ctor_2::LocalC* bnet::LegalDocument::CreateDownloader(const VoidCallback& arCallback)
{
    kCallback = arCallback.Clone();
    uiUnknown120 = 0;
    kContent = bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent(new (bnet_impl_Memory_s_allocator(sizeof(Buffer))) Buffer());
    bnet_impl_PooledBuffer_resize(kContent.pObject, 0xc801);

    char* pBuffer = kContent.pObject->pData;
    const char* pUrl = kUrl.limit == kUrl.first ? kUrl.local : kUrl.first;
    bnet_FileDownloader_ctor_2::LocalC* pRequest;
    {
        ContextSource& rSource = bnet_g_bnet->kSource;
        CallbackBind<FileChunkCallback, LegalDocument> kBind(this, &LegalDocument::OnChunkDownloaded);
        void* pUnknown = 0;
        void* pContext = rSource.GetContext();
        pRequest = new (bnet_impl_Memory_s_allocator(0x408)) bnet_FileDownloader_ctor_2::LocalC(pUrl, pBuffer, 0xc800, kBind, pUnknown, pContext);
    }
    kCallback.pObject->uiOperationId = pRequest->uiOperationId;
    return pRequest;
}
