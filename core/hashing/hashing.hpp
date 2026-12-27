#pragma once
#ifndef CORE_HASHING_HPP
#define CORE_HASHING_HPP

#include "core/macros.hpp"
#include "core/types.hpp"

namespace core {

	// our default hash function , so simple
	template<typename type> key32 hash32(type const& data , u32 range) NOEXP;
	template<typename type> key64 hash64(type const& data , u64 range) NOEXP;

	// good for hash tables indexes
	template<typename type> key64 city_hash(type const& data, u64 range) NOEXP;

	// todo: general purpose hasher good for procedural generation seeds, and spatial hashing.
	template<typename type> key64 murmur_hash_3(type const& data) NOEXP;

	// todo: get "FNV-1a" hashing function , good for hashing string to integers
	key64 fnv_1a(string const& text) NOEXP;
	
	// todo: get "CRC32 & CRC64" good for assets paths ids
	key64 crc64(string const& text) NOEXP;
	key32 crc32(string const& text) NOEXP;

	// todo if needed: good for asset pipeline cooking/caching
	key64 xx_hash(string const& text) NOEXP;
	
} // namespace core end
#endif