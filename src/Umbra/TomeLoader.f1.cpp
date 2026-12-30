// Functions of Umbra/TomeLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1428a5140
namespace Umbra
{
    // src: PDB 1.10.155
    class Tome;

    // src: reasoned from the stream and allocator interfaces
    class InputStream
    {
    public:
        virtual ~InputStream();
        virtual uint32_t read(void* buffer, uint32_t bytes) = 0;
    };

    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t bytes, const char* info) = 0;
        virtual void deallocate(void* memory) = 0;
    };

    // src: PDB 1.10.155
    class TomeLoader
    {
    public:
        static const Tome* load(InputStream& stream, Allocator* allocator);
    };

    uint32_t* fixupTome(uint32_t* tome, size_t size, void* allocator);

    // src: reasoned from the serialized prefix and byte order checks
    struct TomeHeader
    {
        enum ByteOrder { Native, Swapped, Invalid };

        uint32_t magicVersion;
        uint32_t checksum;
        uint32_t size;

        static ByteOrder byteOrder(uint32_t word);
    };

    inline uint32_t swapBytes(uint32_t word)
    {
        return (word >> 24) | ((word >> 8) & 0xff00) |
               ((word << 8) & 0xff0000) | (word << 24);
    }

    inline bool hasNativeMagic(uint32_t word)
    {
        return (word >> 16) == 0xd600;
    }

    inline TomeHeader::ByteOrder TomeHeader::byteOrder(uint32_t word)
    {
        if (hasNativeMagic(word))
            return Native;
        if (hasNativeMagic(swapBytes(word)))
            return Swapped;
        return Invalid;
    }

    inline unsigned char* allocateTome(size_t size, Allocator* allocator)
    {
        const size_t alignment = 16;
        const size_t overhead = alignment + sizeof(uint32_t);
        const size_t allocationSize = size + overhead;
        void* memory = allocator ? allocator->allocate(allocationSize, nullptr) : malloc(allocationSize);
        if (!memory)
            return nullptr;

        // Store the distance back to the original allocation before the aligned buffer.
        const uintptr_t base = reinterpret_cast<uintptr_t>(memory);
        const uintptr_t aligned = (base + overhead) & ~(alignment - 1);
        unsigned char* data = reinterpret_cast<unsigned char*>(aligned);
        const uint32_t offset = static_cast<uint32_t>(aligned - base);
        memcpy(data - sizeof(offset), &offset, sizeof(offset));
        return data;
    }

    inline void freeTomeBuffer(unsigned char* data)
    {
        uint32_t offset;
        memcpy(&offset, data - sizeof(offset), sizeof(offset));
        free(data - offset);
    }

    // src: PDB 1.10.155
    const Tome* TomeLoader::load(InputStream& stream, Allocator* allocator)
    {
        // Q14: the result slot is kept next to the header so the frame has the
        // original's layout (header at the higher address, beside the cookie).
        struct TomeLoad
        {
            const Tome* result;
            TomeHeader header;
        } load;

        TomeHeader& header = load.header;
        if (stream.read(&header, sizeof(header)) != sizeof(header))
            return nullptr;

        uint32_t tomeSize = header.size;
        TomeHeader::ByteOrder order = TomeHeader::byteOrder(header.magicVersion);
        if (order == TomeHeader::Swapped)
        {
            tomeSize = swapBytes(tomeSize);
            // Q14: both branches do the same swap. The compiler merges them only after
            // register allocation, which gives the original's choice of registers.
            uint32_t magicVersion;
            if (header.checksum == 0)
                magicVersion = swapBytes(header.magicVersion);
            else
                magicVersion = swapBytes(header.magicVersion);
            order = TomeHeader::byteOrder(magicVersion);
        }
        if (order == TomeHeader::Invalid)
            return nullptr;

        unsigned char* data = allocateTome(tomeSize, allocator);
        if (!data)
            return nullptr;

        // The fixup step expects the entire buffer in the stream's byte order.
        memcpy(data, &header, sizeof(header));

        const uint32_t remaining = tomeSize - static_cast<uint32_t>(sizeof(header));
        if (stream.read(data + sizeof(header), remaining) != remaining)
        {
            freeTomeBuffer(data);
            return nullptr;
        }

        uint32_t* const tome = reinterpret_cast<uint32_t*>(data);
        uint32_t* const fixedTome = fixupTome(tome, tomeSize, allocator);
        if (fixedTome != tome)
            freeTomeBuffer(data);

        load.result = reinterpret_cast<const Tome*>(fixedTome);
        return load.result;
    }
}
