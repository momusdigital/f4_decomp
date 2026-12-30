#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "Scaleform_GFx_Value.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "types/SFRendererInitializedEvent.h"

extern bool bFileUncacheOnMenuOpen_uValue_str;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : uiUnknown00(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = uiUnknown00; }

    MEM_CONTEXT uiUnknown00;  // meaning unknown
};

namespace BSSystemFileStreamer
{
    void UncacheAll(bool abUncache);
}


template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    operator const T*() const { return pString ? pString : ""; }

private:
    T cUnknown00[N];  // fixed-length filename storage
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr<C>& operator=(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
    }

    namespace GFx
    {
        class ActionControl;
        class Value::ObjectInterface
        {
        public:
            void ObjectRelease(Value*, void*);
        };

        struct MemoryParams
        {
            MemoryParams()
                : uiUnknown00(0), uiUnknown08(0x10), uiUnknown10(0x2000), uiUnknown18(0x2000), uiUnknown20(~0ull), uiUnknown28(0), uiUnknown30(0), uiUnknown38(0),
                  fUnknown40(0.25f), uiUnknown44(~0u), uiUnknown48(~0u), uiUnknown4C(~0u),
                  uiUnknown50(~0u), uiUnknown54(~0u), uiUnknown58(~0u)
            {
            }

            unsigned int uiUnknown00;  // meaning unknown
            unsigned __int64 uiUnknown08;  // meaning unknown
            unsigned __int64 uiUnknown10;  // meaning unknown
            unsigned __int64 uiUnknown18;  // meaning unknown
            unsigned __int64 uiUnknown20;  // meaning unknown
            unsigned __int64 uiUnknown28;  // meaning unknown
            unsigned __int64 uiUnknown30;  // meaning unknown
            unsigned __int64 uiUnknown38;  // meaning unknown
            float fUnknown40;  // meaning unknown
            unsigned int uiUnknown44;  // meaning unknown
            unsigned int uiUnknown48;  // meaning unknown
            unsigned int uiUnknown4C;  // meaning unknown
            unsigned int uiUnknown50;  // meaning unknown
            unsigned int uiUnknown54;  // meaning unknown
            unsigned int uiUnknown58;  // meaning unknown
        };

        class Movie : public RefCountVImpl
        {
        public:
            enum ScaleModeType
            {
            };

            void Release();

            virtual void UnknownVirtual08();
            virtual void UnknownVirtual10();
            virtual void UnknownVirtual18();
            virtual void UnknownVirtual20();
            virtual void UnknownVirtual28();
            virtual void UnknownVirtual30();
            virtual void UnknownVirtual38();
            virtual void UnknownVirtual40();
            virtual void UnknownVirtual48();
            virtual void UnknownVirtual50();
            virtual void UnknownVirtual58();
            virtual void UnknownVirtual60();
            virtual void UnknownVirtual68();
            virtual void SetViewScaleMode(ScaleModeType aeMode);
            virtual void UnknownVirtual78();
            virtual void UnknownVirtual80();
            virtual void UnknownVirtual88();
            virtual void UnknownVirtual90();
            virtual void UnknownVirtual98();
            virtual void UnknownVirtualA0();
            virtual void UnknownVirtualA8();
            virtual void UnknownVirtualB0();
            virtual void UnknownVirtualB8();
            virtual void UnknownVirtualC0();
            virtual void UnknownVirtualC8();
            virtual void UnknownVirtualD0();
            virtual void UnknownVirtualD8();
            virtual void UnknownVirtualE0();
            virtual void UnknownVirtualE8();
            virtual void UnknownVirtualF0();
            virtual void UnknownVirtualF8();
            virtual void UnknownVirtual100();
            virtual void UnknownVirtual108(float afAlpha);
        };

        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        public:
            virtual void UnknownVirtual08();
            virtual void UnknownVirtual10();
            virtual void UnknownVirtual18();
            virtual void UnknownVirtual20();
            virtual void UnknownVirtual28();
            virtual void UnknownVirtual30();
            virtual void UnknownVirtual38();
            virtual void UnknownVirtual40();
            virtual void UnknownVirtual48();
            virtual void UnknownVirtual50();
            virtual void UnknownVirtual58();
            virtual void UnknownVirtual60();
            virtual void UnknownVirtual68();
            virtual void UnknownVirtual70();
            virtual void UnknownVirtual78();
            virtual void UnknownVirtual80();
            virtual void UnknownVirtual88();
            virtual void UnknownVirtual90();
            virtual void UnknownVirtual98();
            virtual void UnknownVirtualA0();
            virtual void UnknownVirtualA8();
            virtual void UnknownVirtualB0();
            virtual void UnknownVirtualB8();
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* pActionControl, Render::ThreadCommandQueue* pQueue);
        };

        class Loader
        {
        public:
            MovieDef* CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena);
        };
    }
}

bool Scaleform_GFx_Movie_GetVariable(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apPath);

class IMenu
{
public:
    void DoAdvanceMovie(float afTimeDelta);
    void SetMenuCodeObject(Scaleform::GFx::Movie& arMovie, const char* apMenuObjPath);
    void RefreshPlatform();
    void OnSetSafeRect();
};


class BSScaleformManager : public BSTEventSink<SFRendererInitializedEvent>,
                           public BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& aspMovie, char const* apMenuName, char const* apMenuObjPath,
                   Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);

protected:
    bool GetMovieFilename(const char* apMenuName, BSStaticStringT<260>& arFilename);
    void InitMovieViewport(Scaleform::GFx::Movie& arMovie, float afX, float afY);

public:
    Scaleform::GFx::Loader* pLoader;
};

// src: PC_PDB_2019 0x142110ad0
bool BSScaleformManager::LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& aspMovie, char const* apMenuName,
                                   char const* apMenuObjPath, Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha)
{
    bool bResult = false;
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x44), false, 0, 0);
    Scaleform::Ptr<Scaleform::GFx::MovieDef> spMovieDef;
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    BSStaticStringT<260> strMovieName;

    if (bFileUncacheOnMenuOpen_uValue_str)
        BSSystemFileStreamer::UncacheAll(true);

    if (GetMovieFilename(apMenuName, strMovieName))
    {
        const char* pFileName = strMovieName;
        // Q14: A signed pointer-sized comparison preserves the filename null check.
        if (reinterpret_cast<intptr_t>(pFileName) != 0 && *pFileName)
        {
            Scaleform::GFx::MovieDef* pMovieDef = pLoader->CreateMovie(pFileName, 0x82, 0);
            if (pMovieDef)
            {
                spMovieDef = Scaleform::Ptr<Scaleform::GFx::MovieDef>(*pMovieDef);
                Scaleform::GFx::Movie* pMovie =
                    spMovieDef->CreateInstance(Scaleform::GFx::MemoryParams(), true, 0, 0);
                if (spMovie.pObject)
                    spMovie.pObject->Release();
                spMovie.pObject = pMovie;
                if (spMovie)
                {
                    aspMovie = spMovie;
                    bResult = true;
                    spMovie->SetViewScaleMode(aeScaleMode);

                    Scaleform::GFx::Value kValue;
                    kValue.pObjectInterface = 0;
                    kValue.Type = Scaleform::GFx::Value::VT_Undefined;
                    float alpha;
                    if (Scaleform_GFx_Movie_GetVariable(spMovie, &kValue, "BackgroundAlpha"))
                    {
                        alpha = (float)kValue.mValue.NValue;
                        if (!(alpha >= 1.0f))
                        {
                            if (!(alpha > 0.0f))
                                alpha = 0.0f;
                        }
                        else
                        {
                            alpha = 1.0f;
                        }
                    }
                    else
                    {
                        alpha = afBackgroundAlpha;
                    }
                    spMovie->UnknownVirtual108(alpha);

                    arMenu.DoAdvanceMovie(0.0f);
                    if (apMenuObjPath && *apMenuObjPath)
                        arMenu.SetMenuCodeObject(*spMovie, apMenuObjPath);
                    arMenu.RefreshPlatform();
                    InitMovieViewport(*spMovie, 1.0f, 1.0f);
                    arMenu.OnSetSafeRect();
                    // Q14: the named flag keeps the release test after OnSetSafeRect.
                    const bool bManaged = (kValue.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
                    if (bManaged)
                        kValue.pObjectInterface->ObjectRelease(&kValue, kValue.mValue.pData);
                }
            }
        }
    }
    return bResult;
}
