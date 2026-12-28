#pragma once
#ifndef CORE_HASHING_CPP
#define CORE_HASHING_CPP

#include "core/pair/pair.hpp"
#include "hashing.hpp"

/*
    internal private functions
*/
static u64 unaligned_load64(const char* p) NOEXP;
static u32 unaligned_load32(const char* p) NOEXP;

static u64 rotate64(u64 val, int shift) NOEXP;
static constexpr u64 rotl64_murmur(u64 x, u8 r) NOEXP;
static u64 shift_mix(u64 val) NOEXP;

static u64 hash_len_16(u64 u, u64 v) NOEXP ;
static u64 hash_len_16(u64 u, u64 v, u64 mul) NOEXP ;
static u64 hash_len_0_to_16(const char* s, u64 len) NOEXP ;
static u64 hash_len_17_to_32(const char* s, u64 len) NOEXP;
static u64 hash_len_33_to_64(const char* s, u64 len) NOEXP;

static pair<u64, u64> weak_hash_len_32_with_seeds(const char* s, u64 a, u64 b) NOEXP;
static pair<u64, u64> weak_hash_len_32_with_seeds(u64 w, u64 x, u64 y, u64 z, u64 a, u64 b ) NOEXP;
static constexpr u64 fmix64(u64 k) NOEXP;

constexpr u64 k0 = 0xc3a5c85c97cb3127ULL;
constexpr u64 k1 = 0xb492b66fbe98f273ULL;
constexpr u64 k2 = 0x9ae16a3b2f90404fULL;


/*
    city hash function
*/
DLL_API key64 core::city_hash(void* data, u64 size) NOEXP {
	if (data == nullptr || size == 0) {
        return k2;
    }

    const auto* s = static_cast<const char*>(data);
    u64 len = size;

    if (len <= 32) {
        if (len <= 16) {
            return hash_len_0_to_16(s, len);
        }
        return hash_len_17_to_32(s, len);
    }
    if (len <= 64) {
        return hash_len_33_to_64(s, len);
    }

    u64 x = unaligned_load64(s + len - 40);
    u64 y = unaligned_load64(s + len - 16) + unaligned_load64(s + len - 56);
    u64 z = hash_len_16(
        unaligned_load64(s + len - 48) + len,
        unaligned_load64(s + len - 24)
    );

    pair<u64, u64> v = weak_hash_len_32_with_seeds(s + len - 64, len, z);
    pair<u64, u64> w = weak_hash_len_32_with_seeds(s + len - 32, y + k1, x);
    x = x * k1 + unaligned_load64(s);

    len = (len - 1) & ~static_cast<u64>(63);
    do {
        x = rotate64(x + y + v.first + unaligned_load64(s + 8), 37) * k1;
        y = rotate64(y + v.second + unaligned_load64(s + 48), 42) * k1;
        x ^= w.second;
        y += v.first + unaligned_load64(s + 40);
        z = rotate64(z + w.first, 33) * k1;
        v = weak_hash_len_32_with_seeds(s, v.second * k1, x + w.first);
        w = weak_hash_len_32_with_seeds(s + 32, z + w.second, y + unaligned_load64(s + 16));
        std::swap(z, x);
        s += 64;
        len -= 64;
    } while (len != 0);

    return (key64)hash_len_16(
        hash_len_16(v.first, w.first) + shift_mix(y) * k1 + z,
        hash_len_16(v.second, w.second) + x
    );

} // city_hash function end


/*
    murmur hash3 function
*/
DLL_API key64 murmur_hash_3(void* data, u64 size, u64 seed = 0) NOEXP {
    if (data == nullptr || size == 0) {
        return fmix64(seed);
    }

    const auto* bytes = static_cast<const u8*>(data);
    const u64 nblocks = size / 16;

    u64 h1 = seed;
    u64 h2 = seed;

    constexpr u64 c1 = 0x87c37b91114253d5ULL;
    constexpr u64 c2 = 0x4cf5ad432745937fULL;

    // Body: process 16-byte chunks safely via memcpy
    for (u64 i = 0; i < nblocks; ++i) {
        u64 k1 = 0;
        u64 k2 = 0;
        std::memcpy(&k1, bytes + (i * 16), sizeof(u64));
        std::memcpy(&k2, bytes + (i * 16) + 8, sizeof(u64));

        k1 *= c1;
        k1 = rotl64_murmur(k1, 31);
        k1 *= c2;
        h1 ^= k1;

        h1 = rotl64_murmur(h1, 27);
        h1 += h2;
        h1 = h1 * 5 + 0x52dce729ULL;

        k2 *= c2;
        k2 = rotl64_murmur(k2, 33);
        k2 *= c1;
        h2 ^= k2;

        h2 = rotl64_murmur(h2, 31);
        h2 += h1;
        h2 = h2 * 5 + 0x38495ab5ULL;
    }

    // Tail: process remaining 1..15 bytes
    const u8* tail = bytes + (nblocks * 16);
    u64 k1 = 0;
    u64 k2 = 0;

    switch (size & 15) {
        case 15: k2 ^= static_cast<u64>(tail[14]) << 48; [[fallthrough]];
        case 14: k2 ^= static_cast<u64>(tail[13]) << 40; [[fallthrough]];
        case 13: k2 ^= static_cast<u64>(tail[12]) << 32; [[fallthrough]];
        case 12: k2 ^= static_cast<u64>(tail[11]) << 24; [[fallthrough]];
        case 11: k2 ^= static_cast<u64>(tail[10]) << 16; [[fallthrough]];
        case 10: k2 ^= static_cast<u64>(tail[9])  << 8;  [[fallthrough]];
        case  9: k2 ^= static_cast<u64>(tail[8])  << 0;
                 k2 *= c2;
                 k2 = rotl64_murmur(k2, 33);
                 k2 *= c1;
                 h2 ^= k2;
                 [[fallthrough]];

        case 8:  k1 ^= static_cast<u64>(tail[7]) << 56; [[fallthrough]];
        case 7:  k1 ^= static_cast<u64>(tail[6]) << 48; [[fallthrough]];
        case 6:  k1 ^= static_cast<u64>(tail[5]) << 40; [[fallthrough]];
        case 5:  k1 ^= static_cast<u64>(tail[4]) << 32; [[fallthrough]];
        case 4:  k1 ^= static_cast<u64>(tail[3]) << 24; [[fallthrough]];
        case 3:  k1 ^= static_cast<u64>(tail[2]) << 16; [[fallthrough]];
        case 2:  k1 ^= static_cast<u64>(tail[1]) << 8;  [[fallthrough]];
        case 1:  k1 ^= static_cast<u64>(tail[0]) << 0;
                 k1 *= c1;
                 k1 = rotl64_murmur(k1, 31);
                 k1 *= c2;
                 h1 ^= k1;
                 break;
        default:
            break;
    }

    // Finalization
    h1 ^= size;
    h2 ^= size;

    h1 += h2;
    h2 += h1;

    h1 = fmix64(h1);
    h2 = fmix64(h2);

    h1 += h2;

    return h1;
}


/*
    internal functions for city_hash
*/

static u64 unaligned_load64(const char* p) NOEXP {
    u64 result = 0;
    std::memcpy(&result, p, sizeof(result));
    return result;
}
static u32 unaligned_load32(const char* p) NOEXP {
    u32 result = 0;
    std::memcpy(&result, p, sizeof(result));
    return result;
}
static u64 rotate64(u64 val, int shift) NOEXP {
    return shift == 0 ? val : ((val >> shift) | (val << (64 - shift)));
}
static constexpr u64 rotl64_murmur(u64 x, u8 r) NOEXP {
    return (x << r) | (x >> (64 - r));
}
static u64 shift_mix(u64 val) NOEXP {
    return val ^ (val >> 47);
}
static u64 hash_len_16(u64 u, u64 v) NOEXP {
    constexpr u64 mul = 0x9ddfea08eb382d69ULL;
    u64 a = (u ^ v) * mul;
    a ^= (a >> 47);
    u64 b = (v ^ a) * mul;
    b ^= (b >> 47);
    b *= mul;
    return b;
}
static u64 hash_len_16(u64 u, u64 v, u64 mul) NOEXP {
    u64 a = (u ^ v) * mul;
    a ^= (a >> 47);
    u64 b = (v ^ a) * mul;
    b ^= (b >> 47);
    b *= mul;
    return b;
}
static u64 hash_len_0_to_16(const char* s, u64 len) NOEXP {
    if (len >= 8) {
        u64 mul = k2 + len * 2;
        u64 a = unaligned_load64(s) + k2;
        u64 b = unaligned_load64(s + len - 8);
        u64 c = rotate64(b, 37) * mul + a;
        u64 d = (rotate64(a, 25) + b) * mul;
        return hash_len_16(c, d, mul);
    }
    if (len >= 4) {
        u64 mul = k2 + len * 2;
        u64 a = unaligned_load32(s);
        return hash_len_16(len + (a << 3), unaligned_load32(s + len - 4), mul);
    }
    if (len > 0) {
        u8 a = static_cast<u8>(s[0]);
        u8 b = static_cast<u8>(s[len >> 1]);
        u8 c = static_cast<u8>(s[len - 1]);
        u32 y = static_cast<u32>(a) + (static_cast<u32>(b) << 8);
        u32 z = static_cast<u32>(len) + (static_cast<u32>(c) << 2);
        return shift_mix(y * k2 ^ z * k0) * k2;
    }
    return k2;
}
static u64 hash_len_17_to_32(const char* s, u64 len) NOEXP {
    u64 mul = k2 + len * 2;
    u64 a = unaligned_load64(s) * k1;
    u64 b = unaligned_load64(s + 8);
    u64 c = unaligned_load64(s + len - 8) * mul;
    u64 d = unaligned_load64(s + len - 16) * k2;
    return hash_len_16(
        rotate64(a + b, 43) + rotate64(c, 30) + d,
        a + rotate64(b + k2, 18) + c,
        mul
    );
}
static u64 hash_len_33_to_64(const char* s, u64 len) NOEXP {
    u64 mul = k2 + len * 2;
    u64 a = unaligned_load64(s) * k2;
    u64 b = unaligned_load64(s + 8);
    u64 c = unaligned_load64(s + len - 24);
    u64 d = unaligned_load64(s + len - 32);
    u64 e = unaligned_load64(s + 16) * k2;
    u64 f = unaligned_load64(s + 24) * 9;
    u64 g = unaligned_load64(s + len - 8);
    u64 h = unaligned_load64(s + len - 16) * mul;

    u64 u = rotate64(a + g, 43) + (rotate64(b, 30) + c) * 9;
    u64 v = ((a + g) ^ d) + f + 1;
    u64 w = ((u + v) * mul) + h;
    u64 x = rotate64(e + f, 42) + c;
    u64 y = (((v + w) * mul) + g) * mul;
    u64 z = e + f + c;

    a = ((x + z) * mul + y) + b;
    b = shift_mix((z + a) * mul + d + h) * mul;
    return b + x;
}
static pair<u64, u64> weak_hash_len_32_with_seeds(u64 w, u64 x, u64 y, u64 z, u64 a, u64 b) NOEXP {
    a += w;
    b = rotate64(b + a + z, 21);
    u64 c = a;
    a += x;
    a += y;
    b += rotate64(a, 44);
    return { a + z, b + c };
}
static pair<u64, u64> weak_hash_len_32_with_seeds(const char* s, u64 a, u64 b) NOEXP {
    return weak_hash_len_32_with_seeds(
        unaligned_load64(s),
        unaligned_load64(s + 8),
        unaligned_load64(s + 16),
        unaligned_load64(s + 24),
        a,
        b
    );
}
static constexpr u64 fmix64(u64 k) NOEXP {
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdULL;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ULL;
    k ^= k >> 33;
    return k;
}


#endif