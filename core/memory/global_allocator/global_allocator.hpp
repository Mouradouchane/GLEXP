#pragma once

#ifndef CORE_GLOBAL_MEMORY_ALLOCATOR_HPP
#define CORE_GLOBAL_MEMORY_ALLOCATOR_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/pair/pair.hpp"
#include "core/memory/enums.hpp"
#include "core/memory/handle/handle.hpp"
#include "core/strings/string.hpp"

struct        memory_request;
DLL_API_CLASS memory_handle;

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
		virtual same_pair<memory_handle> allocate_tow(
			memory_request const& request_1, memory_request const& request_2
		) NOEXP;

		virtual u64 allocated_memory() NOEXP; // memory usage of all
		virtual u64 allocated_memory(u8 section_memory_tag) NOEXP;
		virtual u64 peak_memory_usage() NOEXP;

};
// class allocator end


/*
	to_string functions to convert memory tags and units to strings
*/
DLL_API string to_string(memory_tag _tag_) NOEXP;
DLL_API string to_string(subsystem_memory_tag section_tag) NOEXP;
DLL_API string bytes_to_string(u64 bytes_count) NOEXP;


} 
// namespace core end


#endif
