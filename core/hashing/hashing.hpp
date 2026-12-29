#pragma once
#ifndef CORE_HASHING_HPP
#define CORE_HASHING_HPP

#include "core/macros.hpp"
#include "core/types.hpp"

namespace core {

	// note: this function hash data to get index for insert 
	INLINE u64 hash(void* data, u64 table_length) NOEXP {
		return key64((u64)data % table_length);
	}

	template<typename type> INLINE u64 hash_t(type const& data, u64 table_length) NOEXP {
		return key64((u64)data % table_length);
	}

	// good for hashing assets id's and generates hash's that is good for table_tables.
	// note: use it with core::hash() to get index in hash_table.
	DLL_API key64 city_hash(void* data, u64 size) NOEXP;

	// todo: general purpose hasher good for procedural generation seeds, and spatial hashing.
	DLL_API key64 murmur_hash_3(void* data, u64 size , u64 seed = 0) NOEXP;
	
	template<typename type>  
	INLINE key64 murmur_hash_3t(type const& data, u64 seed = 0) NOEXP {
		return murmur_hash_3(&data, sizeof(type), seed);
	}

	// todo: get "FNV-1a" hashing function , good for hashing string to integers
	DLL_API key64 fnv_1a(string const& text) NOEXP;
	
	// todo: get "CRC32 & CRC64" good for assets paths ids
	DLL_API key64 crc64(string const& text) NOEXP;
	DLL_API key32 crc32(string const& text) NOEXP;

	// todo if needed: good for asset pipeline cooking/caching
	DLL_API key64 xx_hash(void* data , u64 size , u64 seed = 0) NOEXP;
	
} // namespace core end

#endif