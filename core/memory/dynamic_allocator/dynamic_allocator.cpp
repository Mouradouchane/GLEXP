#if 1
#pragma once 

#ifndef CORE_DYNAMIC_MEMORY_ALLOCATOR_CPP
#define CORE_DYNAMIC_MEMORY_ALLOCATOR_CPP

#include "core/logger/logger.hpp"
#include "core/locks/scope_lock/scope_lock.hpp"

#include "dynamic_allocator.hpp"
#include "core/containers/array/array_impl.hpp"

#ifdef DEBUG
    static auto _core_dynamic_alloc_logger_ = CORE_GET_LOGGER(MEMORY_ALLOCATOR_LOGGER);
#else 
    static auto _core_dynamic_alloc_logger_ = nullptr;
#endif

#define _LOGGER_  _core_dynamic_alloc_logger_

namespace core {

/*
	constructor's
*/

dynamic_allocator::dynamic_allocator(
    string const& name, const u64 blocks_size, const u8 blocks_count, const u16 max_allocations_per_block , const subsystem_memory_tag tag
) NOEXP : core::allocator() {

    
    // set variables
    _name_ = name;
    _tag_  = tag;
    _blocks_count_  = blocks_count ? blocks_count : 1;
    _block_size_    = blocks_size;
    _memory_budget_ = _block_size_ * _blocks_count_;

    // check memory budget
    if (_memory_budget_ < min_budget_allowed || _memory_budget_ > max_budget_allowed) {
        CORE_ERROR(
            0,"failed to create dynamic_allocator {} because memory budget {} is not allowed ! allowed range min={} , max={}",
            name, BYTE_TO_STRING(_memory_budget_), BYTE_TO_STRING(min_budget_allowed), BYTE_TO_STRING(max_budget_allowed)
        );
        return;
    }

    // create and init memory_blocks
    new (&_blocks_) core::array<memory_block>(_blocks_count_ , _tag_);

    for (u8 i = 0; i < _blocks_.capacity(); i++ ) {
        new (&_blocks_[i]) memory_block(_block_size_, max_allocations_per_block, _tag_);
    }

}  

dynamic_allocator::dynamic_allocator(
    string const& name, core::array<block_description> blocks_description, const subsystem_memory_tag tag
) NOEXP : core::allocator() {

    // set variables
    _name_ = name;
    _tag_  = tag;
    _blocks_count_  = blocks_description.capacity() ? blocks_description.capacity() : 1;

    // check blocks count
    if (blocks_description.capacity() > max_memory_blocks_allowed) {
        CORE_ERROR(
            0, "failed to create dynamic_allocator {} because {} blocks is not allowed , max=255",
            name, blocks_description.capacity()
        );
        return;
    }

    /*
        setup memory_blocks
    */
    new (&_blocks_) core::array<memory_block>(_blocks_count_, _tag_);
    u8 i = 0;
    bool rollback = false;

    for (  ; i < _blocks_.capacity(); i++) {
        block_description desc = blocks_description[i];

        // check block size
        if (desc.size < min_budget_allowed || desc.size > max_budget_allowed) {
            CORE_FATAL(
                0, "failed to create memory_block for dynamic_allocator {} because block with size {} is not allowed ! allowed range min={} , max={}",
                name, desc.size, min_budget_allowed, max_budget_allowed
            );

            rollback = true;
            break;
        }

        // construct block
        new (&_blocks_[i]) memory_block(desc.size , desc.max_allocations_per_block, desc.tag);

        // update variables
        _memory_budget_ += desc.size;

        // check memory budget
        if (_memory_budget_ > max_budget_allowed) {
            CORE_FATAL(
                0, "dynamic_allocator {} is out of budget {} ! allowed range min={} , max={}",
                name, _memory_budget_, min_budget_allowed, max_budget_allowed
            );

            rollback = true;
            break;
        }

    }

    if (rollback) {
        CORE_WARN(
            0, "dynamic_allocator {} giving back 'memory_blocks' because it failed to create some of them properly !", name
        );

        for (; i >= 0; i--) {
            _blocks_[i].~memory_block();
        }
    }

}

/*
	destructor
*/

dynamic_allocator::~dynamic_allocator() NOEXP {

    _blocks_count_  = 0;
    _memory_budget_ = 0;

    CORE_DEBUG(
        0, "dynamic_allocator {} with budget {} used for {} destructed !" ,
        _name_ , _memory_budget_ , core::to_string(_tag_)
    );
}

/*
    public functions
*/

memory_handle dynamic_allocator::allocate(memory_request const& request) NOEXP {
    
    if (request.block_index < _blocks_count_) {
        memory_handle handle;
        u8 index = request.block_index;
        
        do {
            // try allocate
            _blocks_[index].allocate(request, handle);

            // on success
            if(handle._response_ == allocator_response::success) {
                // update allocator variables
                #ifdef DEBUG
                    _sections_[(u8)request.tag] += request.size;
                #endif
                _allocated_memory_.fetch_add(request.size, MEMORY_ORDER_ACQUIRE);
                
                // update handle 
                handle._block_index_ = index;
                handle._allocator_   = this;

                return handle;
            }

            index = (index < _blocks_count_) ? index + 1 : 0;
        
        } while(request.try_other_memory_blocks);

    }

    return memory_handle{};
}

memory_handle dynamic_allocator::allocate(
    u64 size, memory_tag tag, u8 block_index, bool wait_for_block, bool try_other_memory_blocks
) NOEXP {

    return this->allocate(
        memory_request{ 
            .size = size,
            .alignement = 0,
            .tag  = (u8)tag,
            .block_index = block_index,
            .wait_for_memory_block = wait_for_block
        }
    );

}

memory_handle dynamic_allocator::allocate(
    u64 size, u64 alignement, memory_tag tag, u8 block_index, 
    bool wait_for_block, bool try_other_memory_blocks
) NOEXP {

    return this->allocate(
        memory_request{
            .size = size,
            .alignement = alignement,
            .tag = (u8)tag,
            .block_index = block_index,
            .wait_for_memory_block = wait_for_block
        }
    );

}

same_pair<memory_handle> dynamic_allocator::allocate_tow( memory_request_2 const& tow_requests ) NOEXP {
    
    same_pair<memory_handle> pair;

    if (tow_requests.block_index < _blocks_count_) {
        u8 index = tow_requests.block_index;
        
        do {
            // try allocate
           _blocks_[index].allocate_tow(tow_requests, pair);

            // on success
            if(pair.first._response_ == allocator_response::success) {
                // update allocator variables
                #ifdef DEBUG
                    _sections_[tow_requests.tag_1] += tow_requests.size_1;
                    _sections_[tow_requests.tag_2] += tow_requests.size_2;
                #endif
                _allocated_memory_.fetch_add(tow_requests.size_1 + tow_requests.size_2, MEMORY_ORDER_ACQUIRE);
                
                // update handle's
                pair.first._block_index_  = index;
                pair.first._allocator_    = this;

                pair.second._block_index_ = index;
                pair.second._allocator_   = this;
            
                return pair;
            }

            index = (index < _blocks_count_) ? index + 1 : 0;
        
        } while(tow_requests.try_other_memory_blocks);

    }

    return pair;
}

void dynamic_allocator::deallocate(memory_handle& handle) NOEXP {

#ifdef DEBUG
    if (handle._allocator_->type() == allocator_type::dynamic && handle._block_index_ < _blocks_count_) {
        
        // get handle info 
        memory_allocation info = _blocks_[handle._block_index_].get_allocation_info(handle);

        if (info.ptr){
            // deallocate
            _blocks_[handle._block_index_].deallocate(handle);
            handle._ptr_ = nullptr;
            
            // update variables
            _sections_[(u8)info.tag] -= info.size;
            _allocated_memory_       -= info.size;

        }

        return;
    }

    CORE_ERROR(CORE_LOG_CONFIG_ALL, "attempt to deallocate invalid handle using dynamic_allocator {}" , _name_);
    CORE_WARN(0, CORE_WARNINIG_RUNTIME_CRASH);

#else
    if(_blocks_[handle._block_index_].deallocate(handle)) _allocated_memory_ -= info.size;
#endif

}


block_status dynamic_allocator::memory_block_status(u8 block_index) NOEXP {
    block_status obj;
    if(block_index < _blocks_count_) _blocks_[block_index].get_status(obj);
    
    return obj;
}

u32 dynamic_allocator::blocks_count() NOEXP {
    return _blocks_count_;
}

u64 dynamic_allocator::total_memory() NOEXP {
    return _memory_budget_;
}

u64 dynamic_allocator::free_memory() NOEXP {
    u64 free_mem = 0;

    // note: this is O(N) right now , upgrade to better solution later
    for (u8 i = 0; i < _blocks_count_; i++) {
        free_mem += _blocks_[i].free_memory();
    }

    return free_mem;
}

/*
    todo: implement these functions
*/
u64 dynamic_allocator::allocated_memory() NOEXP {
    return _allocated_memory_;
}

u64 dynamic_allocator::allocated_memory(memory_tag section_tag) NOEXP {
#ifdef DEBUG
    u8 stag = (u8)section_tag;

    if (stag < MAX_MEMORY_TAGS) {
        return _sections_[stag];
    }
    else return 0;
#else
    return 0;
#endif
}


string const& dynamic_allocator::name() NOEXP {
    #ifdef DEBUG
        return _name_;
    #else 
        return "";
    #endif
}

subsystem_memory_tag dynamic_allocator::tag()  NOEXP {
    #ifdef DEBUG
        return _tag_;
    #else 
        return "";
    #endif
}


} // namespace core end

#endif

#endif