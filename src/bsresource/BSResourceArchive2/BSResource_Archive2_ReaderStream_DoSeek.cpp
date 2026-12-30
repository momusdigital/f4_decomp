#include "f4_common.h"
#include "BSFixedString.h"

namespace BSResource
{
    struct Info;
    class Stream;
}

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* pPtr;   // 0x0
};

namespace BSResource
{
    enum ErrorCode : unsigned int
    {
        kErrorNone = 0,
        kErrorUnsupported = 8
    };

    enum SeekMode
    {
        kSeekBegin = 0,
        kSeekCurrent = 1,
        kSeekEnd = 2
    };

    class Stream
    {
    public:
        virtual ~Stream() = 0;

        virtual ErrorCode DoOpen() = 0;                                                                                       // slot 1  (+0x08)
        virtual void DoClose() = 0;                                                                                           // slot 2  (+0x10)
        virtual unsigned __int64 DoGetKey() const = 0;                                                                        // slot 3  (+0x18)
        virtual ErrorCode DoGetInfo(Info& arInfo) const = 0;                                                                  // slot 4  (+0x20)
        virtual ErrorCode DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arClone) const = 0;              // slot 5  (+0x28)
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiToRead, unsigned __int64& aruiRead) const = 0;           // slot 6  (+0x30)
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiOffset, unsigned __int64 auiToRead, unsigned __int64& aruiRead) const = 0; // slot 7 (+0x38)
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiToWrite, unsigned __int64& aruiWritten) const = 0;// slot 8  (+0x40)
        virtual ErrorCode DoSeek(__int64 aOffset, SeekMode aeWhence, unsigned __int64& arPos) const = 0;                      // slot 9  (+0x48)
        virtual ErrorCode DoSetEndOfStream() = 0;                                                                             // slot 10 (+0x50)
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiOffset, unsigned __int64 auiSize, unsigned int auiFlags) const = 0;// slot 11 (+0x58)

        unsigned int uiTotalSize;   // 0x08
        volatile long _refCount;    // 0x0C
    };

    namespace Archive2
    {
        class ReaderStream : public Stream
        {
        private:
            class StandardContext;
            class PlatformContext;

            virtual ErrorCode DoOpen() override;
            virtual ErrorCode DoSeek(__int64 aOffset, SeekMode aeWhence, unsigned __int64& arPos) const override;
            ErrorCode StandardSeek(unsigned __int64 auiOffset, unsigned __int64& arPos) const;

        public:
            enum
            {
                kCompressed = 0x100,
                kPlatformCompressed = 0x200
            };

            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;   // 0x10
            union                                                                // 0x18
            {
                StandardContext* pStandardCtx;
                PlatformContext* pPlatformCtx;
            };
            const unsigned __int64 StartOffset;                                  // 0x20
            BSFixedString Name;                                                  // 0x28
            mutable unsigned int CurrentRelativeOffset;                          // 0x30
            unsigned int CompressedSize;                                         // 0x34
            unsigned int UncompressedSize;                                       // 0x38
            unsigned int Flags;                                                  // 0x3C
        };
    }
}

// Platform-specific compressed seek (PC stub returning kErrorUnsupported).
BSResource::ErrorCode BSResource_Archive2_ReaderStream_PlatformSeek(const BSResource::Archive2::ReaderStream* apThis, unsigned __int64 auiOffset, unsigned __int64& arPos);

namespace BSResource
{
    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b70840
        ErrorCode ReaderStream::DoSeek(__int64 aOffset, SeekMode aeWhence, unsigned __int64& arPos) const
        {
            ErrorCode err = kErrorNone;
            if (Flags & kCompressed)
            {
                if (aeWhence == kSeekCurrent && aOffset >= 0)
                    err = StandardSeek(static_cast<unsigned __int64>(aOffset), arPos);
                else
                    err = kErrorUnsupported;
            }
            else if (Flags & kPlatformCompressed)
            {
                if (aeWhence == kSeekCurrent && aOffset >= 0)
                    err = BSResource_Archive2_ReaderStream_PlatformSeek(this, static_cast<unsigned __int64>(aOffset), arPos);
                else
                    err = kErrorUnsupported;
            }
            else
            {
                __int64 target = 0;
                __int64 size = UncompressedSize;
                switch (aeWhence)
                {
                case kSeekBegin:
                    target = aOffset;
                    break;
                case kSeekCurrent:
                    target = CurrentRelativeOffset + aOffset;
                    break;
                case kSeekEnd:
                    target = CurrentRelativeOffset + size + aOffset;
                    break;
                }

                if (target < 0)
                    target = 0;
                else if (target > size)
                    target = size;

                arPos = target;
                CurrentRelativeOffset = static_cast<unsigned int>(target);
            }

            return err;
        }
    }
}
