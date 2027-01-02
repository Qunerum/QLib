#define QLib_Lists
#define QLib_Lists_Logs
#define QLib_Logs
#define QLib_Implementation
#include "qlib.h"

#include <stdio.h>

int main() {
	QLib_Log("Test log");
	QLib_Warn("Test warn");
	QLib_Error("Test error");
	QLib_Log("= = = > List test < = = =");
	QLib_List(test, int);
	QLib_List_Add(test, int, 21);
	QLib_List_Add(test, int, 37);
	QLib_List_Add(test, int, 37);
	QLib_List_Add(test, int, 6);
	QLib_List_Add(test, int, 69);
	QLib_List_Add(test, int, 9);
	for (uint i = 0; i < QLib_List_Length(test); i++)
		printf("test[%u] = %i\n", i, QLib_List_Get(test, int, i));
	QLib_List_Set(test, int, 1, 16);
	printf("test[1] = %i\n", QLib_List_Get(test, int, 1));
	printf("test.length = %u\n", QLib_List_Length(test));
	printf("test.capacity = %u\n", QLib_List_GetCapacity(test));
	QLib_List_SetCapacity(test, 10);
	printf("test.length = %u\n", QLib_List_Length(test));
	printf("test.capacity = %u\n", QLib_List_GetCapacity(test));
	QLib_List_RemoveAt(test, 4);
	QLib_List_RemoveAt(test, -4);
	for (uint i = 0; i < QLib_List_Length(test); i++)
		printf("test[%u] = %i\n", i, QLib_List_Get(test, int, i));
	QLib_List_Recreate(test, uint8);
	printf("test.length = %u\n", QLib_List_Length(test));
	printf("test.capacity = %u\n", QLib_List_GetCapacity(test));
	QLib_List_Free(test);
}
