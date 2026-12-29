#pragma once

#ifndef CORE_TYPES_HPP
#define CORE_TYPES_HPP

#include <stdint.h>
#include <type_traits>
#include <source_location>
#include <string_view>
#include "core/strings/string.hpp"

/*
    use this compile-time code to get name of a type as string
*/
template <typename T> constexpr std::string_view get_type_name() {
    constexpr std::string_view sig = std::source_location::current().function_name();
    
    // Locate "T = " (GCC/Clang) or "get_type_name<" (MSVC)
    auto start = sig.find("T = ");
    if (start != std::string_view::npos) {
        start += 4;
        auto end = sig.find_first_of(";]", start);
        return sig.substr(start, end - start);
    }
    
    start = sig.find("get_type_name<");
    if (start != std::string_view::npos) {
        start += 14;
        auto end = sig.rfind(">(");
        return sig.substr(start, end - start);
    }
    return sig;
}

// few types to get info about types
#define TYPE_NAME(TYPE) string( get_type_name<TYPE>() )

// few macros for type checking
#define IF_TYPE_CONSTRUCTABLE(TYPE) if constexpr (!std::is_trivially_constructible_v<TYPE>)
#define IF_TYPE_DESTRUCTABLE(TYPE)  if constexpr (!std::is_trivially_destructible_v<TYPE>)
// note: check only for constructor not "assign operator ="
#define IF_TYPE_COPYABLE(TYPE) if constexpr (!std::is_trivially_copy_constructible_v<TYPE>)
#define IF_TYPE_MOVEABLE(TYPE) if constexpr (!std::is_trivially_move_constructible_v<TYPE>)

// pointers
typedef uint8_t*  ptr8;
typedef uint16_t* ptr16;
typedef uint32_t* ptr32;
typedef uint64_t* ptr64;

template<typename first_ptr_type, typename second_ptr_type> struct duo_pointers {
	first_ptr_type*  first_ptr;
	second_ptr_type* second_ptr;
};

typedef duo_pointers<void, void> two_pointers;


// unsigned int's
typedef uint8_t  u8 , byte;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// int's
typedef int8_t	int8  , i8;
typedef int16_t int16 , i16;
typedef int32_t int32 , i32;
typedef int64_t int64 , i64;

// float's
typedef float  f32;
typedef double f64;
typedef long double f80;

// keys
typedef u32 key32;
typedef u64 key64;


// indexes 
typedef u8  index8;
typedef u16 index16;
typedef u32 index32;
typedef u64 index64;

// id's
typedef u8  id8;
typedef u16 id16;
typedef u32 id32;
typedef u64 id64;

// vector's for none math use
template<typename type> struct t_vec2 {
	type x, y;
};

template<typename type> struct t_vec3 {
	type x, y, z;
};

template<typename type> struct t_vec4 {
	type x, y, z, w;
};
// ==========================

// id for event listener
struct listener_id {
	id32 index1;
	id32 index2;
};


#endif