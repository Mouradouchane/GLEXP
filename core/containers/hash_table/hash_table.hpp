#pragma once

#ifndef CORE_HASH_TABLE_HPP
#define CORE_HASH_TABLE_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/pair/pair.hpp"
#include "core/containers/array/array.hpp"

namespace core {

/*
	hash_table here is just a array with a hash function on the top of it + few functions 
	like insert , get
*/
template<typename type> class hash_table {

private:
	core::array< pair<key64,type> > _table_;
	u64 (*_hash_function_)(type const& data, u64 table_length) = nullptr;

public:
	// constructor's 
	hash_table() NOEXP = default;
	hash_table(
		core::allocator const& allocator_ , memory_tag tag , u32 table_size , u32 resize_value ,
		u64 (*hashing_function)(type const& data , u64 table_length)
	) NOEXP;

	// destructor
	~hash_table() NOEXP = default;

	// public function's
	type  get(key64 key) NOEXP;
	type  cut(key64 key) NOEXP;
	key64 insert(type const& data) NOEXP;
	bool  remove(key64 key) NOEXP;

	// note: could be O(N)
	bool  is_exist(type const& data) NOEXP;
	key64 find(type const& data) NOEXP;

}; // class hash_table end


} // namespace core end

#endif