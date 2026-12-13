#pragma once

#include "types.hpp"

#include <cstdint>


template<typename T>
SDK_Class CUtlMem
{
	T* mem;
	uint32_t alloc;
	uint32_t growSize;
};

SDK_Class CUtlBuffer : public CUtlMem<uint8_t>
{
	typedef int(*CUtlBuffer_Function1_t)(void*);
	typedef bool(*CUtlBuffer_Resize_t)(void*, int32_t);

public:
	int32_t get;						//0x10
	int32_t put;						//0x14
	int32_t offset;						//0x18
	uint32_t flags;						//0x1C
	CUtlBuffer_Function1_t fn0x20;		//0x20
	void* __pad0x28;					//0x28
	CUtlBuffer_Resize_t resizeFn;		//0x30
	void* __pad0x38;					//0x38
};
