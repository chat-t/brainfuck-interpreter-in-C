#ifdef DYNAMIC_ARRAYS_IMPLEMENTATION

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define DEFINE_ARRAY(T, Name) typedef struct {T* items; size_t size; size_t capacity;}Name;

#define ArrayInit(arr, arrSize)do{\
	(arr)->size = 0;\
	(arr)->capacity = (arrSize);\
	if((arrSize) == 0){\
		(arr)->capacity = 1;\
	}\
	(arr)->items = malloc(((arr)->capacity) * sizeof((arr)->items[0]));\
	if(!((arr)->items)){ \
		fprintf(stderr, "couldn't allocate memory for array!\n");\
		exit(EXIT_FAILURE);\
	}\
}while(0)

#define ArrayPush(arr, item) do{\
	if ((arr)->capacity > (arr)->size) {\
		(arr)->size++;\
		((arr)->items)[(arr)->size - 1] = item;\
	}\
	else if ((arr)->capacity == (arr)->size) {\
		(arr)->capacity = (arr)->size * 2;\
		void* _da_temp = realloc((arr)->items, (arr)->capacity * sizeof(((arr)->items)[0]));\
		if (!_da_temp) {\
			fprintf(stderr, "couldn't change the size of the array!\n");\
			exit(EXIT_FAILURE);\
		}\
		(arr)->items = _da_temp; \
		(arr)->size++;\
		((arr)->items)[(arr)->size - 1] = item;\
	}\
}while(0)

#define ArrayPop(arr) do{ \
	if((arr)->size <= 0){ \
		continue; \
	} \
	(arr)->size--; \
} while(0)

#define ArrayRemoveAt(arr, index) do{\
	if (index >= (arr)->size || index < 0) { \
		fprintf(stderr, "attempting to access memory not available to you.\n"); \
		exit(EXIT_FAILURE); \
	} \
	memmove(&((arr)->items)[index], &((arr)->items)[index + 1], ((arr)->size - index) * sizeof(((arr)->items)[0])); \
	(arr)->size--; \
}while (0)

#define ArrayInsertAt(arr, index, item) do{\
	if(index > (arr)->capacity || index < 0){\
		fprintf(stderr, "Can't add element at index %d, out of bounds.", index);\
		exit(EXIT_FAILURE); \
	} \
	if ((arr)->size < (arr)->capacity){ \
		(arr)->size++; \
	} \
	else if ((arr)->size == (arr)->capacity) { \
		(arr)->capacity = (arr)->size * 2; \
		(arr)->size++; \
		void* _da_temp = realloc((arr)->items, sizeof((arr)->items[0]) * (arr)->capacity); \
		if (!(_da_temp)) { \
			fprintf(stderr, "couldn't reallocate memory for insertion"); \
			exit(EXIT_FAILURE); \
		} \
		(arr)->items = _da_temp;\
	} \
	memmove(&((arr)->items)[index + 1], &((arr)->items)[index], ((arr)->size - index - 1) * sizeof((arr)->items[0])); \
	(arr)->items[index] = item; \
}while(0)

#define ArrayConcat(arr1, arr2) do{ \
	if ((arr2)->size > (arr1)->capacity ) { \
		void* _da_temp = realloc((arr1)->items, sizeof((arr1)->items[0]) * (arr1)->capacity); \
		if (!(_da_temp)) { \
			fprintf(stderr, "couldn't reallocate strings for concatenation"); \
			exit(EXIT_FAILURE); \
		} \
		(arr)->items = _da_temp;\
	} \
	(arr1)->capacity += (arr2)->size; \
	for (int i = 0; i < (arr2)->size; i++) { \
		(arr1)->items[(arr1)->size] = (arr2)->items[i]; \
		(arr1)->size++; \
	} \
}while(0)

#define ArrayFree(arr)do{ \
	free((arr)->items); \
	(arr)->items = NULL; \
	(arr)->capacity = 0; \
	(arr)->size = 0; \
}while(0)

#define ArrayClear(arr) ((arr)->size = 0)

#define ArrayReserve(arr, size)do{ \
	(arr)->capacity = size; \
	void* _da_temp = realloc((arr)->items, sizeof((arr)->items[0]) * (arr)->capacity); \
	if (!(_da_temp)) { \
		fprintf("Couldn't reserve space for array.\n")\
		exit(EXIT_FAILURE);\
	}\
	(arr)->items = _da_temp; \
}while(0)

#define ArrayFind(arr, key, res)do{ \
	*res = -1;\
	for(int i = 0;i<(arr)->size;i++){ \
		if ((arr)->items[i] == key) { \
			*res = i; \
		} \
	} \
}while(0)

#define ArrayShrinkToFit(arr) do{ \
	void* _da_temp = realloc((arr)->items, sizeof((arr)->items[0]) * (arr)->size); \
	if (_da_temp == NULL) { \
		fprintf(stderr, "Can't shrink array.\n"); \
		exit(EXIT_FAILURE); \
	} \
	(arr)->items = _da_temp; \
	(arr)->capacity = (arr)->size; \
}while(0)

// sentinal linear search, might be useful later.

//int ArrayFind(Array* arr, int key) {
//	int last = arr->items[arr->size - 1];
//	arr->items[arr->size - 1] = key;
//	int i = 0;
//	while (arr->items[i] != key)
//		i++;
//	arr->items[arr->size - 1] = last;
//	if ((i < arr->size - 1) || (last == key))
//		return i;
//	else
//		return -1;
//}

#endif