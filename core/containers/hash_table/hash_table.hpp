#pragma once

#ifndef CORE_HASH_TABLE_HPP
#define CORE_HASH_TABLE_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/containers/array/array.hpp"

namespace core {

/*
	hash_table here is just a array with a hash function on the top of it + few functions 
	like insert , get
*/
template<typename type> class hash_table {

private:
	core::array< pair<key64,type> > table;
	hash_key (*hash_function)(key const& _key) = nullptr;

public:
	// constructor's 
	hash_table() NOEXP = default;
	hash_table(key64 (*hashing_function)(type const& data), u32 table_size , u32 resize_value) NOEXP;

	// destructor
	~hash_table() NOEXP;

	// public function's
	type  get(key64 key) NOEXP;
	type  cut(key64 key) NOEXP;
	key64 insert(type const& data) NOEXP;
	bool  remove(key64 key) NOEXP;

	// note: could be O(N)
	bool  search(type const& data) NOEXP;
	key64 search(type const& data) NOEXP;

}; // class hash_table end


} // namespace core end

#endif