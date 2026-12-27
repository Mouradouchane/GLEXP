#pragma once

#ifndef CORE_HASH_TABLE_IMPL_HPP
#define CORE_HASH_TABLE_IMPL_HPP

#include "core/logger/logger.hpp"
#include "hash_map.hpp"

/*
	 constructor
*/
/*
template<typename key, typename value> hash_map<key,value>::hash_map(
	u32 (*hashing_function)(key const& _key), 
	u16 map_size,
	u16 row_size
) {
	CRASH_IF((map_size == 0) || (row_size == 0) , "hash_map: 0 count hash_map not allowed !")

	this->hash_function = hashing_function;
	this->size__ = map_size;
	this->_row = row_size;

	this->map = std::vector<table, custom_allocator<table>>(this->size__);

	for (table& _table : this->map) {
		_table = table(this->_row);
	}

}

// todo: implement desturctor
template<typename key, typename value> hash_map<key, value>::~hash_map() {

}
*/

/*
	hash_map function's
*/
/*
// todo: implement insert
template<typename key, typename value> bool hash_map<key,value>::insert(
	key const& _key , value const& _value
) {
	hash_key hash = this->hash_function(_key);
	ASSERT_EXP(hash >= this->size__, "hash::insert : hash function result out of range !");

	// check for duplication --> no allowed 
	if (this->search(_key)) return false;


	return true;
}
*/

#endif