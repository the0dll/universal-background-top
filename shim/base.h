#pragma once
#include <stddef.h>
#include <stdint.h>
typedef void* HWND;
extern "C" void* memset(void*,int,size_t);
extern "C" float sqrtf(float);
#define assert(x) ((void)0)
namespace std {
template<class T> struct underlying_type {using type=__underlying_type(T);};
template<bool,class T>struct enable_if{};
template<class T>struct enable_if<true,T>{using type=T;};
template<class T>T&& move(T& t){return static_cast<T&&>(t);}
}
typedef void* HINSTANCE;
