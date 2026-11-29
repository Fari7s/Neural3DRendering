#pragma once
#include <cstdlib>
#include <cstdint>
#include <type_traits>


//FORCE_INLINE
#if defined(_MSC_VER)
    #define NR_FORCE_INLINE __forceinline

#elif defined(__GNUC__) || defined(__clang__)
    #define NR_FORCE_INLINE inline __attribute__((always_inline))

#else
    #define NR_FORCE_INLINE inline

#endif


//NO_DISCARD_INLINE
#if __cplusplus >= 201703L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L)
    #define NR_NO_DISCARD [[nodiscard]]
    #define NR_NO_DISCARD_MSG(msg) [[nodiscard(msg)]] //C++20 string message

#elif defined(_MSC_VER)
    #define NR_NO_DISCARD _Check_return_
    #define NR_NO_DISCARD_MSG(msg) _Check_return_

#elif defined(__GNUC__) || defined(__clang__)
    #define NR_NO_DISCARD __attribute__((warn_unused_result))
    #define NR_NO_DISCARD_MSG(msg) __attribute__((warn_unused_result))

#else
    #define NR_NO_DISCARD
    #define NR_NO_DISCARD_MSG(msg)

#endif


//FAST_BYTE_SWAP
#define NR_FAST_BYTE_SWAP(val) neptune::fast_byteswap(val)

namespace neptune 
{
    //BYTE_SWAP
    template <typename T>
    NR_NO_DISCARD NR_FORCE_INLINE constexpr T fast_byteswap(T val) noexcept 
    {
        static_assert(std::is_integral_v<T> || std::is_enum_v<T>,  "neptune::fast_byteswap requires an integral or enum type.");

        if constexpr (sizeof(T) == 1) return val; //8-bit->1byte->nothing to swap
        else if constexpr (sizeof(T) == 2) 
        {
            #if defined(_MSC_VER)
                return static_cast<T>(_byteswap_ushort(static_cast<uint16_t>(val)));
            
            #elif defined(__GNUC__) || defined(__clang__)
                return static_cast<T>(__builtin_bswap16(static_cast<uint16_t>(val)));
            
            #else
                uint16_t v = static_cast<uint16_t>(val);
                return static_cast<T>((v >> 8) | (v << 8));

            #endif
        } 
        else if constexpr (sizeof(T) == 4) 
        {
            #if defined(_MSC_VER)
                return static_cast<T>(_byteswap_ulong(static_cast<uint32_t>(val)));

            #elif defined(__GNUC__) || defined(__clang__)
                return static_cast<T>(__builtin_bswap32(static_cast<uint32_t>(val)));

            #else
                uint32_t v = static_cast<uint32_t>(val);
                return static_cast<T>(
                    ((v >> 24) & 0x000000FFu) |
                    ((v >> 8)  & 0x0000FF00u) |
                    ((v << 8)  & 0x00FF0000u) |
                    ((v << 24) & 0xFF000000u)
                );

            #endif
        } 
        else if constexpr (sizeof(T) == 8) 
        {
            #if defined(_MSC_VER)
                return static_cast<T>(_byteswap_uint64(static_cast<uint64_t>(val)));

            #elif defined(__GNUC__) || defined(__clang__)
                return static_cast<T>(__builtin_bswap64(static_cast<uint64_t>(val)));

            #else
                uint64_t v = static_cast<uint64_t>(val);
                return static_cast<T>(
                    ((v & 0x00000000000000FFull) << 56) |
                    ((v & 0x000000000000FF00ull) << 40) |
                    ((v & 0x0000000000FF0000ull) << 24) |
                    ((v & 0x00000000FF000000ull) << 8)  |
                    ((v & 0x000000FF00000000ull) >> 8)  |
                    ((v & 0x0000FF0000000000ull) >> 24) |
                    ((v & 0x00FF000000000000ull) >> 40) |
                    ((v & 0xFF00000000000000ull) >> 56)
                );

            #endif
        } 
        else static_assert(sizeof(T) == 0, "Unsupported type size for neptune::fast_byteswap"); 
    }

}; //namespace neptune
