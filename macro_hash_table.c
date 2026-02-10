#include "macro_hash_table.h"

int HT_size(void* a){
	return ((HT_Super*)a)->size;
}

int HT_count(void* a){
	return ((HT_Super*)a)->count;
}

void HT_get(void* a, void* key, void* getTo){
	((HT_Super*)a)->vTable.get(a, key, getTo);
}

void HT_get_key_at(void* a, size_t at, void* getTo){
	((HT_Super*)a)->vTable.getAt(a, at, getTo, 1);
}

void HT_get_element_at(void* a, size_t at, void* getTo){
	((HT_Super*)a)->vTable.getAt(a, at, getTo, 0);
}

void HT_set(void* a, void* key, void* value){
	((HT_Super*)a)->vTable.set(a, key, value);
}

void HT_erase(void* a, void* key){
	((HT_Super*)a)->vTable.erase(a, key);
}

void HT_clear(void* a){
	((HT_Super*)a)->vTable.clear(a);
}

void HT_destroy(void* a){
	((HT_Super*)a)->vTable.destroy(a);
}
