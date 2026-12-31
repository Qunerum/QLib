#define QLib_Lists
#define QLib_Lists_Logs
#define QLib_Implementation
#include "qlib.h"

#include <stdio.h>

int main() {
	QLib_List(test, int);
	QLib_List_Add(test, int, 21);
	QLib_List_Add(test, int, 37);
	printf("test[0] = %i\n", QLib_List_Get(test, int, 0));
	printf("test[1] = %i\n", QLib_List_Get(test, int, 1));
	QLib_List_Set(test, int, 1, 16);
	printf("test[1] = %i\n", QLib_List_Get(test, int, 1));
	printf("test.length = %u\n", QLib_List_Length(test));
	printf("test.capacity = %u\n", QLib_List_GetCapacity(test));
	QLib_List_SetCapacity(test, 10);
	printf("test.length = %u\n", QLib_List_Length(test));
	printf("test.capacity = %u\n", QLib_List_GetCapacity(test));
}
