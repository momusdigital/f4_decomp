#include "f4_common.h"
#include <type_traits>

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210ecb0
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;

    protected:
        const void* pVTable;

    private:
        mutable int32_t RefCount;
    };

    // src: PC_PDB_2019 0x142073990
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p)
        {
            if (pObject)
                pObject->AddRef();
        }
        Ptr(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PC_PDB_2019 0x142073990
    template <class T>
    class WeakPtr
    {
    public:
        operator Ptr<T>() const;

        void* pProxy;
        void* pObject;
    };

    namespace Render
    {
        // src: PC_PDB_2019 ProcessFocusKeyInfo::Prev_aRect
        template <class T>
        class Rect
        {
        public:
            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }

            T x1;
            T y1;
            T x2;
            T y2;
        };
    }

    namespace GFx
    {
        // src: PC_PDB_2019 QueueSetFocusTo signature
        enum FocusMovedType
        {
            GFx_FocusMovedByKeyboard = 2
        };

        // src: PC_PDB_2019 DisplayObjectBase::GetType
        enum CharacterDefType
        {
            CharacterDefTextField = 4
        };

        class InteractiveObject;

        // src: reasoned name for the display object's virtual dispatch layout
        struct InteractiveObjectDispatch
        {
            std::aligned_storage<81 * sizeof(void*), __alignof(void*)>::type InheritedMethods;
            CharacterDefType (*GetType)(const InteractiveObject*);
        };

        // src: PC_PDB_2019 0x142073990
        class InteractiveObject : public RefCountNTSImpl
        {
        public:
            CharacterDefType GetType() const
            {
                return static_cast<const InteractiveObjectDispatch*>(pVTable)->GetType(this);
            }

        };

        // src: reasoned name for an owning reference to the previous focus
        class FocusReference : public Ptr<InteractiveObject>
        {
        public:
            explicit FocusReference(InteractiveObject* object) : Ptr<InteractiveObject>(object)
            {
                if (object)
                    object->Release();
            }

            ~FocusReference()
            {
                if (pObject)
                    pObject->Release();
            }
        };

        // src: reasoned names for the focus group's keyboard traversal state
        struct FocusGroupDescr
        {
            void* pHeap;
            InteractiveObject** TabableData;
            size_t TabableSize;
            size_t TabableCapacity;
            void* pModalClip;
            WeakPtr<InteractiveObject> LastFocused;
            unsigned long LastFocusedKeyCode;
            __declspec(align(16)) Render::Rect<float> LastFocusedRect;
            bool FocusRectShown;
            unsigned char TabableArrayStatus;

            enum { TabableArrayValid = 1 };
        };

        // src: PC_PDB_2019 0x1420ffd90
        struct ProcessFocusKeyInfo
        {
            FocusGroupDescr* pFocusGroup;
            Ptr<InteractiveObject> CurFocused;
            int CurFocusIdx;
            __declspec(align(16)) Render::Rect<float> Prev_aRect;
            unsigned long PrevKeyCode;
            unsigned long KeyCode;
            unsigned char KeyboardIndex;
            unsigned char KeysState;
            bool ManualFocus;
            bool InclFocusEnabled;
            bool Initialized;
        };

        // src: PC_PDB_2019 Movie base layout
        class Movie
        {
            std::aligned_storage<32, 8>::type BaseState;
        };

        // src: PC_PDB_2019 0x1420ffd90
        class MovieImpl : public Movie
        {
        public:
            bool QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* pold,
                unsigned int controllerIdx, FocusMovedType fmt, ProcessFocusKeyInfo* pfocusInfo);
            void FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo);

        protected:
            // src: PC_PDB_2019 0x1420a6160
            FocusGroupDescr& GetFocusGroup(unsigned int controllerIndex)
            {
                return FocusGroups[FocusGroupIndexes[controllerIndex]];
            }

        private:
            // Members with opaque types retain the size and alignment of their recorded layout.
            void* pLoadQueueHead;
            unsigned long LastLoadQueueEntryCnt;
            void* AdvanceStats;
            void* pObjectInterface;
            void* pHeap;
            void* pMainMovieDef;
            InteractiveObject* pMainMovie;
            std::aligned_storage<24, 8>::type MovieLevels;
            std::aligned_storage<16, 8>::type RootMovieDefNodes;
            void* pStateBag;
            void* pRenderRoot;
            void* hDisplayRoot;
            void* pTopMostRoot;
            std::aligned_storage<52, 4>::type mViewport;
            float PixelScale;
            float ViewScaleX;
            float ViewScaleY;
            float ViewOffsetX;
            float ViewOffsetY;
            int ViewScaleMode;
            int ViewAlignment;
            Render::Rect<float> VisibleFrameRect;
            Render::Rect<float> SafeRect;
            std::aligned_storage<32, 8>::type ViewportMatrix;
            std::aligned_storage<240, 8>::type ScreenToWorld;
            void* pCachedLog;
            void* pUserEventHandler;
            void* pFSCommandHandler;
            void* pExtIntfHandler;
            void* pFontManagerStates;
            void* pXMLObjectManager;
            uint64_t TimeElapsed;
            float TimeRemainder;
            float FrameTime;
            unsigned int ForceFrameCatchUp;
            std::aligned_storage<8032, 8>::type InputEventsQueue;
            uint32_t BackgroundColor;
            std::aligned_storage<80, 8>::type mMouseState;
            unsigned int MouseCursorCount;
            unsigned int ControllerCount;
            void* UserData;
            std::aligned_storage<1672, 8>::type KeyboardStates;
            void* pRetValHolder;
            unsigned long InstanceNameCount;
            std::aligned_storage<48, 8>::type CurrentDragStates;
            void* StickyVariables;
            std::aligned_storage<24, 8>::type TopmostLevelCharacters;
            uint64_t StartTickMs;
            uint64_t PauseTickMs;
            std::aligned_storage<24, 8>::type IntervalTimers;
            int LastIntervalTimerId;
            void* FocusRectContainerNode;
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        // src: PC_PDB_2019 0x1420ffd90
        void MovieImpl::FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo)
        {
            FocusGroupDescr& focusGroup = GetFocusGroup(pfocusInfo->KeyboardIndex);
            if (!pfocusInfo->Initialized || !(focusGroup.TabableArrayStatus & FocusGroupDescr::TabableArrayValid))
                return;

            const int idx = pfocusInfo->CurFocusIdx;
            if (idx < 0 || idx >= static_cast<int>(focusGroup.TabableSize))
                return;

            InteractiveObject* pnewFocus = focusGroup.TabableData[idx];

            // Q14: Copy the resolved weak reference into a scoped owner.
            Ptr<InteractiveObject> resolved = focusGroup.LastFocused.operator Ptr<InteractiveObject>();
            FocusReference plastFocused(resolved);

            if (plastFocused != pnewFocus)
            {
                focusGroup.LastFocusedKeyCode = pfocusInfo->PrevKeyCode;
                focusGroup.LastFocusedRect = pfocusInfo->Prev_aRect;
                QueueSetFocusTo(pnewFocus, 0, pfocusInfo->KeyboardIndex, GFx_FocusMovedByKeyboard, pfocusInfo);
            }
            if (pnewFocus && pnewFocus->GetType() == CharacterDefTextField)
            {
                if (focusGroup.FocusRectShown)
                    FocusRectChanged = true;
                focusGroup.FocusRectShown = false;
            }
            else
            {
                if (!focusGroup.FocusRectShown)
                    FocusRectChanged = true;
                focusGroup.FocusRectShown = true;
            }

        }
    }
}
