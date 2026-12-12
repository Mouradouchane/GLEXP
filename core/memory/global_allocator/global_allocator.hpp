#pragma once

#ifndef CORE_GLOBAL_MEMORY_ALLOCATOR_HPP
#define CORE_GLOBAL_MEMORY_ALLOCATOR_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/pair/pair.hpp"
#include "core/memory/enums.hpp"
#include "core/strings/string.hpp"
#include "core/memory/handle/handle.hpp"

struct        memory_request;
DLL_API_CLASS memory_handle;


namespace global_allocator {	

	DLL_API u64 allocated_memory() NOEXP; // memory usage of all
	DLL_API u64 allocated_memory(subsystem_memory_tag section_memory_tag) NOEXP;
	DLL_API u64 peak_memory_usage() NOEXP;

} 
// namespace global_allocator end


namespace core {

/*
	allocator is a global allocator , also act as interface/base allocator for other allocators .
*/
DLL_API_CLASS allocator {
private:
	void init() NOEXP;

public:
	 allocator() NOEXP { this->init(); } 
	~allocator() NOEXP = default;

	virtual memory_handle allocate(memory_request const& request) NOEXP;

	virtual void deallocate(memory_handle& handle) NOEXP;
		
	// note: this function preforme tow allocation in one call but !
	//       both allocations not garunted to be next each other in memory :)
	//       because of paging , multi-threading , etc... .
	virtual same_pair<memory_handle> allocate_tow( memory_request_2 const& tow_requests ) NOEXP;
	virtual allocator_type type() NOEXP { return allocator_type::global; };

};
// class allocator end

/*
	to_string functions to convert memory tags and units to strings
*/
DLL_API string to_string(memory_tag tag_) NOEXP;
DLL_API string to_string(subsystem_memory_tag section_tag) NOEXP;
DLL_API string bytes_to_string(u64 bytes_count) NOEXP;


} 
// namespace core end


#endif
