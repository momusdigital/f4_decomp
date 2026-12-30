#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <xapobase.h>
#include "BSFixedString.h"
#include "shared/BSIAudioEffectParameters.h"

inline void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }


// src: PC_PDB_2019 (the effect's XAPO registration properties)
extern XAPO_REGISTRATION_PROPERTIES BSDelayEffect_XAPO_RegPropC;

// src: PC_PDB_2019 RTTI (BSCXAPOWrapper : CXAPOBase; its vtable 0x142e0a208 has four pure slots after the destructor,
// filled in BSDelayEffect_XAPO's vtable by GetKey, GetName, ResetState and DoApplyParams)
class BSCXAPOWrapper : public CXAPOBase
{
public:
    BSCXAPOWrapper(const XAPO_REGISTRATION_PROPERTIES* apRegistrationProperties) : CXAPOBase(apRegistrationProperties) {}
    virtual ~BSCXAPOWrapper() {}

    virtual unsigned int GetKey() const = 0;
    virtual const BSFixedString& GetName() const = 0;
    virtual void ResetState() = 0;

protected:
    virtual void DoApplyParams(const BSIAudioEffectParameters& arParams) = 0;
};

namespace
{
    template <class T, unsigned int N> class BSCXAPOCache;

    // src: PC_PDB_2019 (BSDelayEffect_XAPO : BSCXAPOWrapper, 0x9650 bytes); field names reasoned from Process,
    // LockForProcess, DoApplyParams and ResetState
    class BSDelayEffect_XAPO : public BSCXAPOWrapper
    {
    public:
        BSDelayEffect_XAPO();

        STDMETHOD(LockForProcess) (UINT32 InputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
                                   UINT32 OutputLockedParameterCount, const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);
        STDMETHOD_(void, Process) (UINT32 InputProcessParameterCount, const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
                                   UINT32 OutputProcessParameterCount, XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
                                   BOOL IsEnabled);
        virtual unsigned int GetKey() const;
        virtual const BSFixedString& GetName() const;
        virtual void ResetState();

    protected:
        virtual void DoApplyParams(const BSIAudioEffectParameters& arParams);

        // the cache hands an object out only while its own reference is the only one
        template <class T, unsigned int N> friend class BSCXAPOCache;

        float fDelayBufferA[0x2580];    // 0030
        float* pDelayEnd;               // 9630
        float* pDelayPos;               // 9638
        float fGainA;                   // 9640 (set by DoApplyParams, used by Process)
        float fGainB;                   // 9644 (set by DoApplyParams, used by Process)
        unsigned int uiDelayParam;      // 9648 (set by DoApplyParams, read by LockForProcess)
        unsigned int uiSampleCount;     // 964C (cleared by ResetState)
    };

    // src: PC_PDB_2019 0x141b04020 (inlined here)
    inline BSDelayEffect_XAPO::BSDelayEffect_XAPO() :
        BSCXAPOWrapper(&BSDelayEffect_XAPO_RegPropC),
        pDelayEnd(fDelayBufferA),
        pDelayPos(fDelayBufferA),
        fGainA(0),
        fGainB(0),
        uiDelayParam(0),
        uiSampleCount(0)
    {
        memset(fDelayBufferA, 0, sizeof(fDelayBufferA));
    }

    // src: PC_PDB_2019 (a fixed set of N effect objects owned by the cache)
    template <class T, unsigned int N>
    class BSCXAPOCache
    {
    public:
        T* QFreeObject();

        T ObjectA[N];
    };

    // Hands out a cached effect that nobody else holds (reset for reuse), or a new one when all are in use.
    // src: PC_PDB_2019 0x141b05180
    template <class T, unsigned int N>
    T* BSCXAPOCache<T, N>::QFreeObject()
    {
        T* pFree = nullptr;
        for (unsigned int i = 0; !pFree && i < N; ++i)
        {
            T& kObject = ObjectA[i];
            if (kObject.m_lReferenceCount == 1)
            {
                if (kObject.AddRef() == 2)
                {
                    pFree = &kObject;
                    kObject.ResetState();
                }
                else
                {
                    kObject.Release();
                }
            }
        }
        if (!pFree)
            pFree = new T;
        return pFree;
    }

    template class BSCXAPOCache<BSDelayEffect_XAPO, 8>;
}
