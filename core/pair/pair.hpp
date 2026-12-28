#pragma once 

#ifndef CORE_PAIR_HPP
#define CORE_PAIR_HPP

#include "core/macros.hpp"

template<typename first_type, typename second_type> struct pair {
	first_type  first;
	second_type second;

	pair<first_type, second_type>& operator=(u64 val) NOEXP {
		memset(this,0, sizeof(pair<first_type, second_type>));
	}
};

template<typename type> struct same_pair {
	type first;
	type second;
	
	pair<first_type, second_type>& operator=(u64 val) NOEXP {
		memset(this,0, sizeof(pair<first_type, second_type>));
	}
};

#endif