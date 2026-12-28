#pragma once 

#ifndef CORE_ARRAY_HPP
#define CORE_ARRAY_HPP

#include "core/types.hpp"
#include "core/assert.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"

#define CORE_ARRAY_DEFAULT_RESIZE_VALUE 16

namespace core {

template<typename type> class hash_table;

/*
	core::array : - is a hybird array you can use it as a fixed size array , or dynamic resizable array .
	              - array resize is manual and not automatic .
				  - needs core::dynamic_allocator to allocate memory .
*/
template<typename type> class array {
private:
	inline static const string _typename_ = TYPE_NAME(type);
	
	memory_handle _handle_;

	u64   _size_         = 0;
	u64   _capacity_     = 0;
	u64   _resize_value_ = CORE_ARRAY_DEFAULT_RESIZE_VALUE;
	type* _begin_        = nullptr;
	u64   _count_        = 0;// note: mananged from outside by friend classes like hash_table

public:
	/*
		constructor's
	*/
	array() NOEXP = default;
	array(u32 elements_count, subsystem_memory_tag tag) NOEXP;
	array(u32 elements_count, core::allocator& allocator, memory_tag tag) NOEXP;
	array(core::array<type> const& array_to_copy) NOEXP; // copy
	array(core::array<type> &&     array_to_move) NOEXP; // move

	/*
		destructor
	*/
	~array() NOEXP;

	/*
		operator's
	*/ 
	type& operator[](u32 const& index) NOEXP;


	/*
		note: moving/copying will replace current elements in the array , "this is not insert or append operation"
	*/
	core::array<type>& operator= (core::array<type> const& array_to_copy) NOEXP;
	core::array<type>& operator= (core::array<type> &&     array_to_move) NOEXP; // move ownership

	/*
		array public functions
	*/
	type* begin() NOEXP;
	type* end()   NOEXP;

	u64  capacity() NOEXP; // elements count
	u64  size()     NOEXP; // size of array in bytes
		
	void clear(bool call_destructors) NOEXP;
	bool resize() NOEXP;
	void set_resize_value(u32 elements_count) NOEXP;

	memory_tag tag() NOEXP;

public:

	/*
		static public functions for array
	*/ 

	static void fill(core::array<type>& array_, type const& fill_value) NOEXP;
	static void sort(core::array<type>& array_, bool (*compare_function)(type const& a, type const& b) ) NOEXP;
	static void reallocate(core::array<type>& array_, bool destruct_elements) NOEXP;

	template<typename type> friend class core::hash_table;
}; // class array end

} // namespace core end

#endif