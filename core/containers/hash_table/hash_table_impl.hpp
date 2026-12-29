#pragma once

#ifndef CORE_HASH_TABLE_IMPL_HPP
#define CORE_HASH_TABLE_IMPL_HPP

#include "core/logger/logger.hpp"
#include "hash_table.hpp"

namespace core {

/*
	 constructor's
*/
template<typename type>
hash_table<type>::hash_table(
	core::allocator const& allocator_ , memory_tag tag_ , u32 table_size , u32 resize_value ,
	u64 (*hashing_function)(type const& data , u64 table_length)
) NOEXP : _hash_function_(hashing_function) {

	new (&_table_) core::array< pair<key64,type> >(table_size, allocator_ , tag_);
}

/*
	hash table functions
*/
template<typename type> type hash_table<type>::get(key64 key) NOEXP {
	if (key < _table_._capacity_) {
		return _table_[(u64)key64].second;
	}
	else return _table_.end().second;
}

template<typename type> type hash_table<type>::cut(key64 key) NOEXP {
	if (key < _table_._capacity_) {

		type temp = _table_[(u64)key64].second;

		_table_[(u64)key64].first = (key64)-1;
		_table_._count_ -= 1;

		return temp.second;
	}
	else return _table_.end().second;
}

template<typename type> key64 hash_table<type>::insert(type const& data) NOEXP {

	if (_table_._count_ >= _table_._capacity_) {
		if(!_table_.resize()) return _table_.end().first;
	}

	// hash data
	u64 index = _hash_function_(data , _table_._capacity_);

	for (u64 i = index; i < _table_._capacity_; i += 1) {
		if (_table_[i].first == ((key64)-1) ) {

			_table_[i].first  = (key64)i;
			_table_[i].second = data;

			_table_._count_ += 1;

			return (key64)i;
		}
	}
	
	for (u64 i = 0; i < index; i += 1) {
		if (_table_[i].first == ((key64)-1) ) {

			_table_[i].first  = (key64)i;
			_table_[i].second = data;

			_table_._count_ += 1;

			return (key64)i;
		}
	}

	return (key64)-1;
}

template<typename type> bool hash_table<type>::remove(key64 key) NOEXP {
	if (key < _table_._capacity_) {
		_table_[i].first  = (key64)-1;
		_table_._count_  -= 1;

		return true;
	}
	else return false;
}

template<typename type> bool hash_table<type>::is_exist(type const& data) NOEXP {
	for (u64 i = 0; i < _table_._capacity_; i++) {
		if(_table_[i].second == data) return true;
	}

	return false;
}

template<typename type> key64 hash_table<type>::find(type const& data) NOEXP {
	for (u64 i = 0; i < _table_._capacity_; i++) {
		if(_table_[i].second == data) return (key64)i;
	}

	return (key64)-1;
}

} // namespace core end

#ifdef DEBUG
	core::hash_table<int> ___iht___;
#endif

#endif