/*=============================================================================
 * QLib - qlib.h
 * Single-header C99 utility library (currently: fixed-width aliases & Lists).
 * Requires: <stdlib.h>, <stdint.h>, <stddef.h>.
 * Usage: define QLib_Implementation in ONE .c file before #include "qlib.h".
 *
 * Copyright (c) 2026 Qunerum
 * SPDX-License-Identifier: MIT
 *=============================================================================
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 *===========================================================================*/

#ifndef QUNERUM_QLIB_H // > QLib >
#define QUNERUM_QLIB_H

#ifndef QLib_No_Stdlib // > No Stdlib >
	#include <stdlib.h>
	#define __ql_malloc__(s)     malloc(s)
	#define __ql_calloc__(n, s)  calloc(n, s)
	#define __ql_realloc__(p, s) realloc(p, s)
	#define __ql_free__(p)       free(p)
#else
	#ifdef QLib_Malloc
		#define __ql_malloc__(s) QLib_Malloc(s)
	#else
		#define __ql_malloc__(s) malloc(s)
	#endif
	#ifdef QLib_Calloc
		#define __ql_calloc__(n, s) QLib_Calloc(n, s)
	#else
		#define __ql_calloc__(n, s) calloc(n, s)
	#endif
	#ifdef QLib_Realloc
		#define __ql_realloc__(p, s) QLib_Realloc(p, s)
	#else
		#define __ql_realloc__(p, s) realloc(p, s)
	#endif
	#ifdef QLib_Free
		#define __ql_free__(p) QLib_Free(p)
	#else
		#define __ql_free__(p) free(p)
	#endif
#endif // < No Stdlib <
#ifndef QLib_No_Stdio // > No Stdio >

#endif // < No Stdio <

#include <stdio.h>

#include <stdint.h>
typedef unsigned int uint;
typedef uint8_t      uint8;
typedef uint16_t     uint16;
typedef uint32_t     uint32;
typedef uint64_t     uint64;
typedef int8_t       int8;
typedef int16_t      int16;
typedef int32_t      int32;
typedef int64_t      int64;
typedef uint8        byte;
#include <stddef.h>
typedef size_t       sizet;

#define QLib_Prefix         "\033[1;38;5;242m[\033[1;38;5;219mQLib\033[1;38;5;242m]"
#define QLib_Prefix_Log     "\033[1;38;5;242m[\033[1;38;5;219mQLib   \033[1;38;5;246mLog  \033[1;38;5;242m]"
#define QLib_Prefix_Warning "\033[1;38;5;242m[\033[1;38;5;219mQLib \033[1;38;5;184mWarning\033[1;38;5;242m]"
#define QLib_Prefix_Error   "\033[1;38;5;242m[\033[1;38;5;219mQLib  \033[1;38;5;197mError \033[1;38;5;242m]"
void QLib_Log(const char* format, ...)
#ifdef QLib_Implementation // > QLib implementation >
{
	__builtin_va_list args;
	__builtin_va_start(args, format);
	printf(QLib_Prefix_Log " \033[1;38;5;246m");
	vprintf(format, args);
	printf("\033[0m\n");
	__builtin_va_end(args);
}
#else
;
#endif // < QLib implementation <
void __QLib_Warn(const uint line, const char* format, ...)
#ifdef QLib_Implementation // > QLib implementation >
{
	__builtin_va_list args;
	__builtin_va_start(args, format);
	printf(QLib_Prefix_Warning "[\033[1;38;5;246m%03u\033[1;38;5;242m] \033[1;38;5;184m", line);
	vprintf(format, args);
	printf("\033[0m\n");
	__builtin_va_end(args);
}
#else
;
#endif // < QLib implementation <
#define QLib_Warn(format, ...) __QLib_Warn(__LINE__, format, ##__VA_ARGS__)
void __QLib_Error(const uint line, const char* format, ...)
#ifdef QLib_Implementation // > QLib implementation >
{
	__builtin_va_list args;
	__builtin_va_start(args, format);
	printf(QLib_Prefix_Error "[\033[1;38;5;246m%03u\033[1;38;5;242m] \033[1;38;5;197m", line);
	vprintf(format, args);
	printf("\033[0m\n");
	__builtin_va_end(args);
}
#else
;
#endif // < QLib implementation <
#define QLib_Error(format, ...) __QLib_Error(__LINE__, format, ##__VA_ARGS__)

#define __ql_dtf___(x) #x
#define __ql_dtf__(x) __ql_dtf___(x)
#define QLib_Version_Major    0
#define QLib_Version_Minor    1
#define QLib_Version_Patch    0
#define QLib_Version_Revision 0
#define QLib_Version_Text \
	__ql_dtf__(QLib_Version_Major) "." \
	__ql_dtf__(QLib_Version_Minor) "." \
	__ql_dtf__(QLib_Version_Patch) "." \
	__ql_dtf__(QLib_Version_Revision)

#ifdef QLib_Lists // > Lists >
	/* QLib_List , QLib_List_Add , QLib_List_Get , QLib_List_Set , QLib_List_SetCapacity , QLib_List_GetCapacity
	 * QLib_List_RemoveAt , QLib_List_Clear , QLib_List_Recreate , QLib_List_Free
	 */
	typedef struct {
		sizet dataSize;
		uint capacity, length;
		void* data;
	} __QLib_Struct_List;
	__QLib_Struct_List __QLib_List_Create(const sizet dataSize, const uint capacity) // > List create >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		__QLib_Struct_List self = {0};
		self.dataSize = dataSize;
		self.capacity = capacity;
		self.length = 0;
		self.data = (capacity > 0 && dataSize > 0) ? __ql_calloc__(capacity, dataSize) : NULL;
		#ifdef QLib_Lists_Logs
		QLib_Log("Created new list (ds:%zu;cap:%u;len:%u)", self.dataSize, self.capacity, self.length);
		#endif
		return self;
	}
	#else
	;
	#endif // < QLib implementation <
	#define __QLib_List_Init(n, t, c) __QLib_Struct_List n = __QLib_List_Create(sizeof(t), (c))
	#define __QLib_Get_List_Macro(_1, _2, _3, NAME, ...) NAME
	#define __QLib_List_2(n, t)       __QLib_List_Init(n, t, 0)
	#define __QLib_List_3(n, t, c)    __QLib_List_Init(n, t, (c))
	#define QLib_List(...) __QLib_Get_List_Macro(__VA_ARGS__, __QLib_List_3, __QLib_List_2)(__VA_ARGS__) // < List create <
	void __QLib_List_Add(__QLib_Struct_List* list, const void* value) // > List add >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || !value || list->dataSize == 0) return;
		if (list->length >= list->capacity) {
			void* newData = __ql_realloc__(list->data, (sizet)(list->length + 1) * list->dataSize);
			if (!newData) return;
			list->data = newData;
			#ifdef QLib_Lists_Logs
			QLib_Log("Changing list capacity from %u to %u", list->capacity, list->length + 1);
			#endif
			list->capacity = list->length + 1;
		}
		uint8* dst = (uint8*)list->data + ((sizet)list->length * list->dataSize);
		const uint8* src = (const uint8*)value;
		for (sizet i = 0; i < list->dataSize; i++) dst[i] = src[i];
		list->length++;
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Add(n, t, v) __QLib_List_Add(&n, &(t){(v)}) // < List add <
	void* __QLib_List_Get(__QLib_Struct_List* list, const uint index)
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || !list->data || list->length <= index) return NULL;
		return (uint8*)list->data + ((sizet)index * list->dataSize);
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Get(n, t, i) (*(t*)__QLib_List_Get(&(n), (i))) // < List get <
	void __QLib_List_Set(__QLib_Struct_List* list, const uint index, const void* value) // > List set >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || !list->data || !value || list->dataSize == 0 || index >= list->length) return;
		uint8* dst = (uint8*)list->data + ((sizet)index * list->dataSize);
		const uint8* src = (const uint8*)value;
		for (sizet i = 0; i < list->dataSize; i++) dst[i] = src[i];
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Set(n, t, i, v) __QLib_List_Set(&(n), (i), &(t){(v)}) // < List set <
	void __QLib_List_SetCapacity(__QLib_Struct_List* list, const uint newCapacity) // > List set capacity >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || list->dataSize == 0) return;
		if (newCapacity == 0) {
			__ql_free__(list->data);
			list->data = NULL;
			list->capacity = 0;
			list->length = 0;
			#ifdef QLib_Lists_Logs
			QLib_Log("List new capacity: %u", list->capacity);
			#endif
			return;
		}
		if (newCapacity > SIZE_MAX / list->dataSize) return;
		void* newData = __ql_realloc__(list->data, (sizet)newCapacity * list->dataSize);
		if (!newData) return;
		list->data = newData;
		list->capacity = newCapacity;
		if (list->length > newCapacity) list->length = newCapacity;
		#ifdef QLib_Lists_Logs
		QLib_Log("List new capacity: %u", list->capacity);
		#endif
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_SetCapacity(n, nc) __QLib_List_SetCapacity(&(n), (nc)) // < List set capacity <
	uint __QLib_List_GetCapacity(__QLib_Struct_List* list) // > List get capacity >
	#ifdef QLib_Implementation // > QLib implementation >
	{ return !list ? 0 : list->capacity; }
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_GetCapacity(n) __QLib_List_GetCapacity(&(n)) // < List get capacity <
	uint __QLib_List_Length(__QLib_Struct_List* list)
	#ifdef QLib_Implementation // > QLib implementation >
	{ return !list ? 0 : list->length; }
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Length(n) __QLib_List_Length(&(n))
	void __QLib_List_RemoveAt(__QLib_Struct_List* list, const int index) // > List remove at
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || !list->data || !list->dataSize || !list->length) return;
		int signedIdx = index;
		if (signedIdx < 0) signedIdx += (int)list->length;
		if (signedIdx < 0 || (uint)signedIdx >= list->length) return;
		const uint fi = (uint)signedIdx;
		uint8* base = (uint8*)list->data;
		const sizet ds = list->dataSize;
		if (fi + 1 < list->length) {
			const sizet tailCount = (sizet)(list->length - fi - 1);
			uint8* dst = base + ((sizet)fi * ds);
			const uint8* src = base + ((sizet)(fi + 1) * ds);
			const sizet bytes = tailCount * ds;
			for (sizet i = 0; i < bytes; i++) dst[i] = src[i];
		}
		list->length--;
		#ifdef QLib_Lists_Logs
		if (index < 0) QLib_Log("List element at index %u (%i) has been removed", fi, index);
		else QLib_Log("List element at index %u has been removed", fi);
		#endif
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_RemoveAt(n, i) __QLib_List_RemoveAt(&(n), (i)) // < List remove at <
	void __QLib_List_Clear(__QLib_Struct_List* list) // > List clear >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list) return;
		list->length = 0;
		#ifdef QLib_Lists_Logs
		QLib_Log("List cleared (cap:%u;len:%u)", list->capacity, list->length);
		#endif
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Clear(n) __QLib_List_Clear(&(n)) // < List <
	void __QLib_List_Recreate(__QLib_Struct_List* list, const sizet newSize, const uint capacity) // > List recreate >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list || !newSize) return;
		#ifdef QLib_Lists_Logs
		QLib_Log("Recreating list from (ds:%zu;cap:%u;len:%u) to (ds:%zu;cap:%u;len:0)",
			list->dataSize, list->capacity, list->length, newSize, capacity);
		#endif
		list->length = 0;
		list->capacity = capacity;
		list->dataSize = newSize;
		if (list->data) __ql_free__(list->data);
		list->data = NULL;
		if (capacity) list->data = __ql_calloc__(capacity, newSize);
	}
	#else
	;
	#endif // < QLib implementation <
	#define __QLib_List_Recreate_Init(n, t, c) __QLib_List_Recreate(&(n), sizeof(t), (c))
	#define __QLib_List_Recreate_2(n, t)       __QLib_List_Recreate_Init(n, t, 0)
	#define __QLib_List_Recreate_3(n, t, c)    __QLib_List_Recreate_Init(n, t, (c))
	#define QLib_List_Recreate(...) __QLib_Get_List_Macro(__VA_ARGS__, __QLib_List_Recreate_3, __QLib_List_Recreate_2)(__VA_ARGS__) // < List recreate <
	void __QLib_List_Free(__QLib_Struct_List* list) // > List free >
	#ifdef QLib_Implementation // > QLib implementation >
	{
		if (!list) return;
		#ifdef QLib_Lists_Logs
		QLib_Log("List memory released (ds:%zu;cap:%u;len:%u)", list->dataSize, list->capacity, list->length);
		#endif
		list->dataSize = 0;
		list->capacity = 0;
		list->length = 0;
		if (list->data) __ql_free__(list->data);
		list->data = NULL;
	}
	#else
	;
	#endif // < QLib implementation <
	#define QLib_List_Free(n) __QLib_List_Free(&(n)) // < List free <
#endif // < Lists <
#endif // < QLib <
