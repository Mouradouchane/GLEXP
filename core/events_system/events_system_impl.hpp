#pragma once

#ifndef CORE_EVENT_SYSTEM_IMPL_HPP
#define CORE_EVENT_SYSTEM_IMPL_HPP

#include "core/assert.hpp"
#include "core/logger/logger.hpp"

#include "manager.hpp"

#ifdef DEBUG
	CORE_GET_LOGGER_VAR(_em_hpp_logger_, EVENT_SYSTEM_LOGGER);
#else 
	static auto _em_hpp_logger_ = nullptr;
#endif

// todo: move to hpp logs
#define _LOGGER_  _em_hpp_logger_

/*
	event_system implementation 
*/

namespace core {

event_system::event_system(event_manager_configs const& parameters) 
	: _category_(parameters.category) , _name_(parameters.name) ,
	_size_(parameters.size) , _resize_(parameters.resize) , _allocator_((core::dynamic_allocator*)&parameters.allocator)
{
	core::event_system::_total_event_managers_ += 1;
	CORE_DEBUG_D("new event_system created .");
}

event_system::~event_system() {
	
	// destruct all dispatchers
	for (auto& [id, dispatcher] : this->_dispatchers_map_ ) {
		dispatcher->~b_dispatcher(); 
		this->_allocator_->deallocate((void*)dispatcher);
	}
	
	if (core::event_system::_total_event_managers_) {
		core::event_system::_total_event_managers_ -= 1;
	}

	CORE_DEBUG_D("event_system destructed");
}

/*
	event_system functions
*/

template<typename type>
listener_id event_system::start_listen(core::callback<type> const& callback_function) noexcept {
	
	u32 type_index = core::event_system::get_type_id<type>();
	listener_id id = { type_index , 0u };
	auto itr = this->_dispatchers_map_.find(id.index1);
	core::dispatcher<type>* dptr;

	DEBUG_BREAK;

	// if dispatcher not found
	if (itr == this->_dispatchers_map_.end()) {
		// allocate dispatcher
		void* mem = this->_allocator_->allocate(sizeof(core::dispatcher<type>));
		
		// construct dispatcher
		dptr = new (mem) core::dispatcher<type>(this->_size_, this->_resize_, this->_allocator_);
		this->_dispatchers_map_[id.index1] = dptr;
	}
	else dptr = static_cast<core::dispatcher<type>*>(itr->second);

	// insert "callback" in dispatcher
	id.index2 = dptr->subscribe(callback_function);
	CORE_TRACE("new listener start for <{}> id={}", typeid(type).name(), id.index2);

	return id;
}


bool event_system::stop_listen(listener_id id) noexcept {
	auto itr = this->_dispatchers_map_.find(id.index1);
	DEBUG_BREAK;

	if (itr == this->_dispatchers_map_.end()) {
		CORE_FATAL_F(CORE_EVENT_MANAGER_LISTENER_NOT_FOUND, id.index2);
		return false;
	}

#ifdef DEBUG
	bool unsub = itr->second->unsubscribe(id.index2);
	if (unsub) CORE_TRACE("listener {} stoped {}" , id.index2 , id.index1);
	return unsub;
#else 
	return itr->second->unsubscribe(id.index2);
#endif

}

template<typename type> 
void event_system::trigger_all(type const& data) noexcept {
	u32  type_index = core::event_system::get_type_id<type>();
	auto itr = this->_dispatchers_map_.find(type_index);
	
	DEBUG_BREAK;

	if (itr != this->_dispatchers_map_.end()) {
		core::dispatcher<type>* dis = static_cast<core::dispatcher<type>*>(itr->second);
		dis->trigger_all(data);
		return;
	}

	CORE_WARN_D("event triggered for <{}> but no dispatcher found to handled yet !" , typeid(type).name() );
}


template<typename type>
void event_system::trigger(listener_id id, type const& data) noexcept {
	u32  type_index = core::event_system::get_type_id<type>();
	DEBUG_BREAK;

	// note: if type_index not matching index1 , this usually a "usage-bug"
	if (type_index != id.index1) {
		CORE_WARN_F(CORE_EVENT_MANAGER_LISTENER_INVALID,id.index1 , id.index2 , type_index);
		DEBUG_BREAK;
		return;
	}

	auto itr = this->_dispatchers_map_.find(type_index);
	if (itr != this->_dispatchers_map_.end()) {
		core::dispatcher<type>* dis = static_cast<core::dispatcher<type>*>(itr->second);
		dis->trigger(id.index2,data);
		return;
	}

	CORE_WARN(0,"event triggered for <{}> but no dispatcher found to handled yet !" , typeid(type).name() );
}

// todo: implement this
template<typename type> 
void event_system::queue_all(type data) noexcept {

	CORE_STACK_TRACE();
	CORE_ASSERT(1, "todo:not implemented yet !");
}

// todo: implement this
template<typename type>
void event_system::queue(listener_id id, type const& data) noexcept {

	CORE_STACK_TRACE();
	CORE_ASSERT(1, "todo:not implemented yet !");
}

} // namespace core end

#endif
