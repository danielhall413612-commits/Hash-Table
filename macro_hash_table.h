#ifndef MHT_H
#define MHT_H

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

//COMPARE FUNCTION should return 0 if equal or the DIFFERENCE, negative if b is smaller than A and positive if b is larger

typedef struct{
	void (*get)(void*, void*, void*);
	void (*getAt)(void*, size_t, void*, int);
	void (*set)(void*, void*, void*);
	void (*erase)(void*,void*);
	void (*clear)(void*);
	void (*destroy)(void*);
}HT_VTable;

typedef struct{
	HT_VTable vTable;
	void* array;
	size_t count;
	size_t size;
	float growth;
}HT_Super;

#define HASHTABLE(K__, T__)\
\
typedef struct{\
	K__ key;\
	T__ element;\
}K__##_##T__##HashTableElement;\
\
typedef struct{\
	HT_Super super;\
	K__ nullKey;\
	size_t (*hash)(K__ key);\
	int (*compare)(K__ a, K__ b);\
}K__##_##T__##HashTable;\
\
void ht_##K__##_##T__##_set_array(void* a, void* ia, size_t size, K__ key, T__ element){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__##_##T__##HashTableElement* iarr = (K__##_##T__##HashTableElement*) ia;\
	size_t index = arr->hash(key)%size;\
	while(arr->compare((iarr[index].key), arr->nullKey) != 0){\
		if(arr->compare((iarr[index].key), key) != 0) {\
			iarr[index].element = element;\
			if (arr->compare(key, arr->nullKey) == 0) arr->super.count--;\
			return;\
		}\
		if(++index >= size) index = 0;\
	}\
	arr->super.count++;\
	iarr[index].key = key;\
	iarr[index].element = element;\
}\
\
int ht_##K__##_##T__##_grow(void* a){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	size_t nsize = (size_t)((float)arr->super.size * arr->super.growth);\
	K__##_##T__##HashTableElement* narray = (K__##_##T__##HashTableElement*)malloc(nsize * sizeof(K__##_##T__##HashTableElement));\
	if(!narray){printf("out of memory\n"); return 0;}\
	for(int i = 0; i < arr->super.size; i++){\
		if (arr->compare((((K__##_##T__##HashTableElement*)(arr->super.array))[i].key), arr->nullKey) != 0){\
			ht_##K__##_##T__##_set_array(a, narray, nsize, ((K__##_##T__##HashTableElement*)(arr->super.array))[i].key, ((K__##_##T__##HashTableElement*)(arr->super.array))[i].element);\
		}\
	}\
	free(arr->super.array);\
	arr->super.size = nsize;\
	arr->super.array = (void*)narray;\
	return 1;\
}\
\
int ht_##K__##_##T__##_shrink(void* a){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	size_t nsize = (size_t)((float)arr->super.count * arr->super.growth);\
	K__##_##T__##HashTableElement* narray = (K__##_##T__##HashTableElement*)malloc(nsize * sizeof(K__##_##T__##HashTableElement));\
	if(!narray){printf("out of memory\n"); return 0;}\
	for(int i = 0; i < arr->super.size; i++){\
		if (arr->compare((((K__##_##T__##HashTableElement*)(arr->super.array))[i].key),arr->nullKey) != 0){\
			ht_##K__##_##T__##_set_array(a, \
					narray, \
					nsize, \
					((K__##_##T__##HashTableElement*)(arr->super.array))[i].key, \
					((K__##_##T__##HashTableElement*)(arr->super.array))[i].element);\
		}\
	}\
	free(arr->super.array);\
	arr->super.size = nsize;\
	arr->super.array = (void*)narray;\
	return 1;\
}\
\
void ht_##K__##_##T__##_get(void* a, void* key, void* getTo){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__##_##T__##HashTableElement* iarr = (K__##_##T__##HashTableElement*) arr->super.array;\
	size_t index = arr->hash(*(K__*)key) % arr->super.size;\
	while(arr->compare(*(K__*)key, arr->nullKey) != 0){\
		if(arr->compare(*(K__*)key, iarr[index].key == 0)){\
			*(T__*)getTo = iarr[index].element;\
			return;\
		}\
		if(++index >= arr->super.size) index = 0;\
	}\
	printf("this key is not mapped\n");\
}\
\
void ht_##K__##_##T__##_get_at(void* a, size_t at, void* getTo, int key){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__##_##T__##HashTableElement* iarr = (K__##_##T__##HashTableElement*) arr->super.array;\
	if (at >= arr->super.size) {printf("index out of range\n"); return;}\
	*(T__*)getTo = (key) ? iarr[at].key : iarr[at].element;\
}\
\
void ht_##K__##_##T__##_set(void* a, void* key, void* value){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__* k = (K__*) key;\
	T__* t = (T__*) value;\
	if (arr->super.count + 1 >= arr->super.size) ht_##K__##_##T__##_grow(a);\
	ht_##K__##_##T__##_set_array(a, arr->super.array, arr->super.size,*k,*t);\
}\
\
void ht_##K__##_##T__##_erase(void* a, void* key){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__##_##T__##HashTableElement* iarr = (K__##_##T__##HashTableElement*) arr->super.array;\
	size_t index = arr->hash(*(K__*)key)%arr->super.size;\
	int gotten = 0;\
	while(arr->compare(iarr[index].key, arr->nullKey != 0)){\
		if(arr->compare(iarr[index].key, *(K__*)key) == 0) {\
			iarr[index].key = arr->nullKey;\
			gotten = 1;\
			break;\
		}\
		if(++index >= arr->super.size) index = 0;\
	}\
	if(gotten){\
		arr->super.count--;\
		if(arr->super.count <= (arr->super.size/arr->super.growth)/arr->super.growth) ht_##K__##_##T__##_shrink(a);\
	}\
}\
\
void ht_##K__##_##T__##_clear(void* a){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	K__##_##T__##HashTableElement* iarr = (K__##_##T__##HashTableElement*) arr->super.array;\
	for(int i = 0; i < arr->super.size; i++){\
		if(arr->compare(iarr[i].key, arr->nullKey) != 0) iarr[i].key == arr->nullKey;\
	}\
	arr->super.count = 0;\
	free(iarr);\
	arr->super.array = (K__##_##T__##HashTableElement*)malloc(sizeof(K__##_##T__##HashTableElement));\
	arr->super.size = 1;\
	if (!arr->super.array)printf("out of memory\n");\
}\
\
void ht_##K__##_##T__##_destroy(void* a){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*) a;\
	free(arr->super.array);\
	free(a);\
}\
\
K__##_##T__##HashTable* ht_##K__##_##T__##_init(size_t isize, float growth, size_t (*hash)(K__),int (*compare)(K__, K__), K__ nullKey){\
	K__##_##T__##HashTable* arr = (K__##_##T__##HashTable*)malloc(sizeof(K__##_##T__##HashTable));\
	if(!arr){ printf("out of mempry\n"); return NULL;}\
	arr->super.size = isize;\
	arr->super.growth = growth;\
	arr->super.count = 0;\
	arr->nullKey = nullKey;\
	arr->hash = hash;\
	arr->compare = compare;\
\
	arr->super.array = malloc(isize * sizeof(K__##_##T__##HashTableElement));\
	if(!arr->super.array){\
		printf("out of memory\n");\
		free(arr);\
		return NULL;\
	}\
	for(int i = 0; i < isize; i++){\
		((K__##_##T__##HashTableElement*) arr->super.array)[i].key = nullKey;\
	}\
	\
	arr->super.vTable.get = ht_##K__##_##T__##_get;\
	arr->super.vTable.getAt = ht_##K__##_T__##_get_at;\
	arr->super.vTable.set = ht_##K__##_##T__##_set;\
	arr->super.vTable.erase = ht_##K__##_##T__##_erase;\
	arr->super.vTable.clear = ht_##K__##_##T__##_clear;\
	arr->super.vTable.destroy = ht_##K__##_##T__##_destroy;\
	\
	return arr;\
}

int HT_size(void* a);
int HT_count(void* a);
void HT_get(void* a, void* key, void* getTo);
void HT_get_key_at(void* a, size_t at, void* getTo);
void HT_get_element_at(void* a, size_t at, void* getTo);
void HT_set(void* a, void* key, void* value);
void HT_erase(void* a, void* key);
void HT_clear(void* a);
void HT_destroy(void* a);

#endif
