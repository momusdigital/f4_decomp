// Functions of CryptLibrary/Hasher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>

// @f4 0x1425e7260
namespace ns_CryptLibrary_Hasher_256_ConvertBytesToHexString {
extern "C" const char str_Supplied_hash_string_needs_to_be_twice_a[];
extern "C" void CryptLibrary_CryptLogger_Log(const char* message, ...);

// src: REASONED converts a 32-byte digest to uppercase hexadecimal
bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 32;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}
}   // namespace ns_CryptLibrary_Hasher_256_ConvertBytesToHexString

// @f4 0x1425e72e0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" const char str_Supplied_hash_string_needs_to_be_twice_a[];
extern "C" void CryptLibrary_CryptLogger_Log(const char* message, ...);

// src: REASONED converts a 20-byte digest to uppercase hexadecimal
bool FormatDigestHex(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 20;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}


// @f4 0x1425e7360
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" const char str_Supplied_hash_string_needs_to_be_twice_a[];
extern "C" void CryptLibrary_CryptLogger_Log(const char* message, ...);

// src: REASONED converts a 28-byte digest to uppercase hexadecimal
bool CryptLibrary_Hasher_224_ConvertBytesToHexString(const unsigned char* digest, char* text, size_t capacity)
{
    const size_t digestSize = 28;
    if (capacity < 2 * digestSize + 1) {
        CryptLibrary_CryptLogger_Log(str_Supplied_hash_string_needs_to_be_twice_a);
        return false;
    }

    // Q14: address each output pair from the second digit.
    char* secondDigitBase = text + 1;
    ptrdiff_t written = 0;
    for (size_t remaining = digestSize; remaining != 0; --remaining) {
        unsigned char low = *digest;
        unsigned char high = low;
        low &= 0x0F;
        high >>= 4;
        if (high < 10)
            high += '0';
        else
            high += 'A' - 10;
        secondDigitBase[written - 1] = static_cast<char>(high);

        // Q14: advance the output index within each low-digit branch.
        if (low < 10) {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + '0');
            ++written;
        } else {
            ++written;
            secondDigitBase[written - 1] = static_cast<char>(low + 'A' - 10);
            ++written;
        }
        ++digest;
    }
    text[written] = '\0';
    return true;
}

