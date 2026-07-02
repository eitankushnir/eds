#ifndef EDS__H
#define EDS__H
#include <stddef.h>

#define EDS_IS_POINTER_TO(var, type) _Generic((var), typeof(type) *: 1, default: 0)

#if defined(EDS_NO_CHECKS)
#define EDS_ASSERT_POINTER_TO(var, type, errmsg) ((void)0)
#else
#define EDS_ASSERT_POINTER_TO(var, type, errmsg) \
  EDS_IS_POINTER_TO(var, type) ? (void)0 : eds_error(errmsg)
#endif

#ifndef EDS_NO_LIST
#define EDS_LIST_INITIAL_CAPACITY 10

typedef struct list list;

#define list(type) _list_create(EDS_LIST_INITIAL_CAPACITY, sizeof(type), NULL, #type)
#define list_with_capacity(type, capacity) _list_create((capacity), sizeof(type), NULL, #type)
#define list_with_free(type, free_fn) _list_create(EDS_LIST_INITIAL_CAPACITY, sizeof(type), (free_fn), #type)
#define list_with_capacity_free(type, capacity, free_fn) _list_create((capacity), sizeof(type), (free_fn), #type)

#define list_destroy(list) _list_destroy(&(list))

#if defined(EDS_NO_CHECKS)
#define list_assert_type(list, type, action) ((void)0)
#else
#define list_assert_type(list, type, action) _list_assert_type(list, #type, action)
#endif

#define list_of_type(list, type) _list_of_type(list, #type)

#define list_get(type, list, index) \
  (list_assert_type(list, type, "get"), (*(type *)list_at((list), (index))))

#define list_set(type, list, index, data) \
  (list_assert_type(list, type, "set"), _list_set(list, index, &(type){data}))

#define list_append(type, list, data) \
  (list_assert_type(list, type, "set"), _list_append(list, &(type){data}))

#define list_insert(type, list, index, data) \
  (list_assert_type(list, type, "set"), _list_insert(list, index, &(type){data}))

#define list_clear(list) list_set_size(list, 0)
#define list_trim(list) list_set_capacity(list, list_size(list))

#define list_pop(type, list, index, target) \
  (list_assert_type(list, type, "pop"),     \
   EDS_ASSERT_POINTER_TO(target, type, "list_pop target pointer does not point to a value of " #type), _list_pop(list, index, target))

#define list_foreach(type, list, item)                                                   \
  for (size_t EDS_ITERATOR = (list_assert_type(list, type, "foreach"), 0), EDS_KEEP = 1; \
       EDS_KEEP && EDS_ITERATOR < list_size(list);                                       \
       EDS_KEEP = !EDS_KEEP, EDS_ITERATOR++)                                             \
    for (type item = list_get(type, list, EDS_ITERATOR); EDS_KEEP; EDS_KEEP = !EDS_KEEP)

size_t list_size(list *list);
size_t list_capacity(list *list);
bool list_is_empty(list *list);

void list_set_size(list *list, size_t size);
void list_set_capacity(list *list, size_t capacity);

void *list_at(list *list, size_t index);
void _list_set(list *list, size_t index, void *data);
void _list_append(list *list, void *data);
void _list_insert(list *list, size_t index, void *data);

void list_remove(list *list, size_t index);
void _list_pop(list *list, size_t index, void *out_target);

list *_list_create(size_t capacity, size_t data_size, void (*free_fn)(void *), const char *type_name);
void _list_destroy(list **list);

void _list_assert_type(list *list, const char *check, const char *action);

#endif // EDS_NO_LIST

#ifndef EDS_NO_HASHMAP

typedef struct hashmap hashmap;
#define EDS_HASHMAP_INITIAL_CAPACITY 8
#define EDS_HASHMAP_LOAD_FACTOR 0.6f

#if defined(EDS_NO_CHECKS)
#define hashmap_assert_type(hashmap, KT, VT, action) ((void)0)
#define strmap_assert_type(hashmap, VT, action) ((void)0)
#define strmap_assert_strmap(hashmap, action) ((void)0)
#define hashmap_assert_val_type(hashmap, VT, action) ((void)0)
#define hashmap_assert_key_type(hashmap, KT, action) ((void)0)
#else
#define hashmap_assert_type(hashmap, KT, VT, action) _hashmap_assert_type(hashmap, #KT, #VT, action)
#define hashmap_assert_val_type(hashmap, VT, action) _hashmap_assert_val_type(hashmap, #VT, action)
#define hashmap_assert_key_type(hashmap, KT, action) _hashmap_assert_key_type(hashmap, #KT, action)
#define strmap_assert_type(hashmap, VT, action) _strmap_assert_type(hashmap, #VT, action)
#define strmap_assert_strmap(hashmap, action) _strmap_assert_strmap(hashmap, action)
#endif

#define hashmap(KT, VT) _hashmap_create(EDS_HASHMAP_INITIAL_CAPACITY, sizeof(KT), sizeof(VT), #KT, #VT, _eds_cmp_bytes, _eds_hash_bytes, EDS_HASHMAP_LOAD_FACTOR)
#define strmap(VT) _hashmap_create(EDS_HASHMAP_INITIAL_CAPACITY, sizeof(char *), sizeof(VT), "strmap", #VT, _eds_cmp_str, _eds_hash_str, EDS_HASHMAP_LOAD_FACTOR)

#define hashmap_destroy(hashmap) _hashmap_destroy(&(hashmap))
#define strmap_destroy(strmap) _hashmap_destroy(&(strmap))

#define hashmap_set(KT, VT, HashMap, Key, Value) \
  (hashmap_assert_type(HashMap, KT, VT, "set"), _hashmap_set(HashMap, &(KT){Key}, &(VT){Value}))

#define strmap_set(VT, StrMap, Key, Value) \
  (strmap_assert_type(StrMap, VT, "set"), _hashmap_set(StrMap, &(char *){Key}, &(VT){Value}))

#define hashmap_get(KT, VT, HashMap, Key, Target)                                                                                                  \
  (hashmap_assert_type(HashMap, KT, VT, "get"), EDS_ASSERT_POINTER_TO(Target, VT, "hashmap_get target pointer does not point to a value of " #VT), \
   _hashmap_get(HashMap, &(KT){Key}, Target))

#define strmap_get(VT, StrMap, Key, Target)                                                                                                 \
  (strmap_assert_type(StrMap, VT, "get"), EDS_ASSERT_POINTER_TO(Target, VT, "strmap_get target pointer does not point to a value of " #VT), \
   _hashmap_get(StrMap, &(char *){Key}, Target))

#define hashmap_pop(KT, VT, HashMap, Key, Target)                                                                                                  \
  (hashmap_assert_type(HashMap, KT, VT, "pop"), EDS_ASSERT_POINTER_TO(Target, VT, "hashmap_pop target pointer does not point to a value of " #VT), \
   _hashmap_pop(HashMap, &(KT){Key}, Target))

#define strmap_pop(VT, StrMap, Key, Target)                                                                                                 \
  (strmap_assert_type(StrMap, VT, "pop"), EDS_ASSERT_POINTER_TO(Target, VT, "strmap_pop target pointer does not point to a value of " #VT), \
   _hashmap_pop(StrMap, &(char *){Key}, Target))

#define hashmap_remove(KT, HashMap, Key) \
  (hashmap_assert_key_type(HashMap, KT, "remove"), _hashmap_remove(HashMap, &(KT){Key}))

#define strmap_remove(StrMap, Key) \
  (strmap_assert_strmap(StrMap, "remove"), _hashmap_remove(StrMap, &(char *){Key}))

#define hashmap_contains(KT, HashMap, Key) \
  (hashmap_assert_key_type(HashMap, KT, "contains"), _hashmap_contains(HashMap, &(KT){Key}))

#define strmap_contains(StrMap, Key) \
  (strmap_assert_strmap(StrMap, "contains"), _hashmap_contains(StrMap, &(char *){Key}))

hashmap *_hashmap_create(
    size_t capacity,
    size_t key_size,
    size_t val_size,
    char *key_name,
    char *val_name,
    bool (*cmp_fn)(const void *, const void *, size_t),
    size_t (*hash_fn)(const void *, size_t),
    float load_factor);

void hashmap_set_key_free_fn(hashmap *hashmap, void (*key_free_fn)(void *));
#define strmap_set_key_free_fn(strmap, free_fn) hashmap_set_key_free_fn(strmap, free_fn)
void hashmap_set_val_free_fn(hashmap *hashmap, void (*val_free_fn)(void *));
#define strmap_set_val_free_fn(strmap, free_fn) hashmap_set_val_free_fn(strmap, free_fn)

void _hashmap_destroy(hashmap **hashmap);

size_t hashmap_capacity(hashmap *hashmap);
#define strmap_capacity(strmap) hashmap_capacity(strmap)

size_t hashmap_size(hashmap *hashmap);
#define strmap_size(strmap) hashmap_size(strmap)

void _hashmap_grow(hashmap *hashmap);
void _hashmap_set(hashmap *hashmap, void *key, void *value);

bool _hashmap_get(hashmap *hashmap, void *key, void *out_target);

bool _hashmap_remove(hashmap *hashmap, void *key);
bool _hashmap_pop(hashmap *hashmap, void *key, void *out_target);

void _hashmap_assert_type(hashmap *hashmap, const char *key_name, const char *val_name, const char *action);
void _hashmap_assert_val_type(hashmap *hashmap, const char *val_name, const char *action);
void _hashmap_assert_key_type(hashmap *hashmap, const char *key_name, const char *action);

void _strmap_assert_type(hashmap *hashmap, const char *val_name, const char *action);
void _strmap_assert_strmap(hashmap *hashmap, const char *action);

void hashmap_clear(hashmap *hashmap);
#define strmap_clear(strmap) hashmap_clear(strmap)

bool _hashmap_contains(hashmap *hashmap, void *key);
#endif // EDS_NO_HASHMAP

#ifndef EDS_NO_STRINGS

typedef char *estr;

#define EDS_ESTR_INITIAL_CAPACITY 16

struct estr_header *_estr_header(estr str);
size_t estr_len(estr str);
size_t estr_cap(estr str);

estr _estr_copy(estr *destptr, const char *src);
#define estr_copy(dest, cstring_src) _estr_copy(&(dest), cstring_src)

estr _estr_copy_estr(estr *destptr, estr src);
#define estr_copy_estr(dest, estr_src) _estr_copy(&(dest), estr_src)

estr _estr_cat(estr *destptr, const char *src);
#define estr_cat(dest, cstring_src) _estr_cat(&(dest), cstring_src)

estr _estr_catf(estr *destptr, const char *fmt, ...)
    __attribute__((format(printf, 2, 3)));
#define estr_catf(dest, fmt, ...) _estr_catf(&(dest), fmt, __VA_ARGS__)

estr _estr_cat_estr(estr *destptr, estr src);
#define estr_cat_estr(dest, estr_src) _estr_cat_estr(&(dest), estr_src)

estr _estr_setlen(estr str, size_t len);
void _estr_setlen_field(estr str, size_t len);
estr _estr_setcap(estr *strptr, size_t cap);

estr estr_create_empty(size_t capacity);
#define estr(content) _estr(content)
estr _estr(const char *content);
estr estrf(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
#define estr_empty estr_create_empty(EDS_ESTR_INITIAL_CAPACITY)

#define estr_free(str) free(_estr_header(str))
void estr_free_ptr(void *estr_ptr);

#endif // EDS_NO_STRINGS

#ifndef EDS_NO_QUEUE

typedef struct queue queue;
#define EDS_QUEUE_INITIAL_CAPACITY 8
#define queue_isempty(q) queue_size(q) == 0

#if defined(EDS_NO_CHECKS)
#define queue_assert_type(queue, type, action) ((void)0)
#else
#define queue_assert_type(queue, type, action) _queue_assert_type(queue, #type, action)
#endif

#define queue(type) _queue_create(EDS_QUEUE_INITIAL_CAPACITY, sizeof(type), #type)
#define queue_with_capacity(type, capacity) _queue_create(capacity, sizeof(type), #type)

#define queue_destroy(queue) _queue_destroy(&(queue))

#define queue_peek(type, queue) \
  (queue_assert_type(queue, type, "peek"), (*(type *)_queue_peek((queue))))

#define queue_enqueue(type, queue, data) \
  (queue_assert_type(queue, type, "enqueue"), _queue_enqueue(queue, &(type){data}))

#define queue_dequeue(type, queue, target)    \
  (queue_assert_type(queue, type, "dequeue"), \
   EDS_ASSERT_POINTER_TO(target, type, "queue_dequeue target pointer does not point to a value of " #type), _queue_dequeue(queue, target))

queue *_queue_create(size_t capacity, size_t data_size, const char *type_name);
void _queue_enqueue(queue *q, void *data);
void _queue_dequeue(queue *q, void *out_target);
void queue_set_capacity(queue *q, size_t capacity);
void *_queue_peek(queue *q);
size_t queue_size(queue *q);

void _queue_destroy(queue **qptr);
void _queue_assert_type(queue *q, const char *check, const char *action);

#endif // EDS_NO_QUEUE

#ifndef EDS_NO_STACK

typedef struct stack stack;

#define EDS_STACK_INITIAL_CAPACITY 8
#define stack_isempty(stack) stack_size(stack) == 0

#if defined(EDS_NO_CHECKS)
#define stack_assert_type(stack, type, action) ((void)0)
#else
#define stack_assert_type(stack, type, action) _stack_assert_type(stack, #type, action)
#endif

#define stack(type) _stack_create(EDS_STACK_INITIAL_CAPACITY, sizeof(type), #type)
#define stack_with_capacity(type, capacity) _stack_create(capacity, sizeof(type), #type)

#define stack_destroy(stack) _stack_destroy(&(stack))

#define stack_peek(type, stack) \
  (stack_assert_type(stack, type, "peek"), (*(type *)_stack_peek((stack))))

#define stack_push(type, stack, data) \
  (stack_assert_type(stack, type, "push"), _stack_push(stack, &(type){data}))

#define stack_pop(type, stack, target)    \
  (stack_assert_type(stack, type, "pop"), \
   EDS_ASSERT_POINTER_TO(target, type, "stack_pop target pointer does not point to a value of " #type), _stack_pop(stack, target))

stack *_stack_create(size_t capacity, size_t data_size, const char *type_name);
void _stack_push(stack *stack, void *data);
void _stack_pop(stack *stack, void *out_target);
void stack_set_capacity(stack *stack, size_t capacity);
void *_stack_peek(stack *stack);
size_t stack_size(stack *stack);

void _stack_destroy(stack **stackptr);
void _stack_assert_type(stack *stack, const char *check, const char *action);
#endif // EDS_NO_STACK
#endif

#define EDS_IMPLEMENTATION
#ifdef EDS_IMPLEMENTATION

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void eds_error(char *format, ...) {
  va_list vargs;
  va_start(vargs, format);
  fprintf(stderr, "EDS ERROR: ");
  vfprintf(stderr, format, vargs);
  fprintf(stderr, "\n");
  va_end(vargs);
  exit(128);
}

void *eds_malloc(size_t bytes) {
  void *p = malloc(bytes);
  if (!p)
    eds_error("Failed to allocate %zu bytes.", bytes);
  return p;
}

void *eds_realloc(void *p, size_t bytes) {
  p = realloc(p, bytes);
  if (!p)
    eds_error("Failed to reallocate %zu bytes.", bytes);
  return p;
}

void eds_free(void *ptr) {
  free(*(void **)ptr);
  *(void **)ptr = NULL;
}

#ifndef EDS_NO_LIST

struct list {
  void *data;
  size_t size;
  size_t capacity;
  size_t data_size;

  const char *type_name;

  void (*free_fn)(void *);
};

list *_list_create(size_t capacity, size_t data_size, void (*free_fn)(void *), const char *type_name) {
  if (!capacity) {
    eds_error("list cannot have 0 capacity");
  }
  list *list = eds_malloc(sizeof(struct list));
  list->capacity = capacity;
  list->size = 0;
  list->data_size = data_size;
  list->free_fn = free_fn;
  list->data = eds_malloc(data_size * capacity);
  list->type_name = type_name;
  return list;
}

void _list_destroy(list **listptr) {
  list *l = *listptr;
  if (!l)
    return;

  if (l->free_fn) {
    for (size_t i = 0; i < l->size; i++) {
      void *item_to_remove = (char *)l->data + l->data_size * i;
      l->free_fn(item_to_remove);
    }
  }

  free(l->data);
  free(l);

  *listptr = NULL;
}

size_t list_size(list *list) {
  return list->size;
}
size_t list_capacity(list *list) {
  return list->capacity;
}
bool list_is_empty(list *list) {
  return list->size == 0;
}

void *list_at(list *list, size_t index) {
  if (index >= list->size)
    eds_error("Index %zu is out of bounds in list of size %zu.", index, list->size);

  return (char *)list->data + list->data_size * index;
}

void _list_set(list *list, size_t index, void *data) {
  if (index >= list->size)
    eds_error("Index %zu is out of bounds in list of size %zu.", index, list->size);

  memcpy((char *)list->data + index * list->data_size, data, list->data_size);
}

void _list_append(list *list, void *data) {
  if (list->size >= list->capacity) {
    list->data = eds_realloc(list->data, list->data_size * list->capacity * 2);
    list->capacity *= 2;
  }

  memcpy((char *)list->data + list->size * list->data_size, data, list->data_size);
  list->size++;
}

void _list_assert_type(list *list, const char *check, const char *action) {
  if (strcmp(check, list->type_name) != 0) {
    if (action)
      eds_error("Type mismatch. Trying to use %s with type %s on list of type %s.", action, check, list->type_name);
    else
      eds_error("Type mismatch. List of type %s does not match type %s.\n", list->type_name, check);
  }
}

void list_remove(list *list, size_t index) {
  if (index >= list->size)
    eds_error("Index %zu is out of bounds in list of size %zu.", index, list->size);

  void *item_to_remove = (char *)list->data + index * list->data_size;
  if (list->free_fn)
    list->free_fn(item_to_remove);

  size_t item_to_shift = list->size - index - 1;
  if (item_to_shift) {
    size_t bytes_to_shift = item_to_shift * list->data_size;
    memmove(item_to_remove, (char *)item_to_remove + list->data_size, bytes_to_shift);
  }

  list->size--;
}

void _list_pop(list *list, size_t index, void *out_target) {
  if (index >= list->size)
    eds_error("Index %zu is out of bounds in list of size %zu.", index, list->size);

  void *item_to_remove = (char *)list->data + index * list->data_size;
  memcpy(out_target, item_to_remove, list->data_size);

  size_t item_to_shift = list->size - index - 1;
  if (item_to_shift) {
    size_t bytes_to_shift = item_to_shift * list->data_size;
    memmove(item_to_remove, (char *)item_to_remove + list->data_size, bytes_to_shift);
  }

  list->size--;
}

void _list_insert(list *list, size_t index, void *data) {
  if (index == list->size) {
    _list_append(list, data);
    return;
  }

  if (index > list->size)
    eds_error("Index %zu is out of bounds in list of size %zu.", index, list->size);

  if (list->size >= list->capacity) {
    list->data = eds_realloc(list->data, list->data_size * list->capacity * 2);
    list->capacity *= 2;
  }

  size_t item_to_shift = list->size - index;
  if (!item_to_shift)
    return;

  size_t bytes_to_shift = item_to_shift * list->data_size;
  memmove((char *)list->data + (index + 1) * list->data_size, (char *)list->data + list->data_size * index, bytes_to_shift);
  memcpy((char *)list->data + index * list->data_size, data, list->data_size);
  list->size++;
}

void list_set_size(list *list, size_t size) {
  if (size > list->size)
    eds_error("Cannot use list_set_size with size %zu which is larger than list size %zu. \nTo extend the list use list_set_capacity.", size, list->size);

  if (!list->free_fn) {
    list->size = size;
    return;
  }

  for (size_t i = size; i < list->size; i++) {
    void *item_to_free = (char *)list->data + i * list->data_size;
    list->free_fn(item_to_free);
  }

  list->size = size;
}

void list_set_capacity(list *list, size_t capacity) {
  if (capacity == 0) {
    free(list->data);
    list->data = NULL;
    list->capacity = 0;
    return;
  }

  if (capacity == list->capacity)
    return;

  if (capacity < list->size && list->free_fn) {
    for (size_t i = capacity; i < list->size; i++) {
      list->free_fn((char *)list->data + i * list->data_size);
    }
    list->size = capacity;
  }

  list->data = eds_realloc(list->data, capacity * list->data_size);
  list->capacity = capacity;
}

bool _list_of_type(list *l, char *type_name) {
  return strcmp(l->type_name, type_name) == 0;
}
#endif // EDS_NO_LIST

#ifndef EDS_NO_HASHMAP

size_t _eds_hash_bytes(const void *key, size_t key_size) {
  // FNV-1a hashing
  size_t hash = 14695981039346656037ULL; // FNV-1 64-bit offset basis.

  const char *bytes = (const char *)key;
  for (size_t i = 0; i < key_size; i++) {
    hash = (hash ^ bytes[i]);
    hash = hash * 1099511628211; // FNV-1 prime.
  }

  return hash;
}

size_t _eds_hash_str(const void *key, size_t key_size) {
  (void)key_size;
  const char *str = *(const char **)key;
  size_t len = strlen(str);

  return _eds_hash_bytes(str, len);
}

bool _eds_cmp_str(const void *key1, const void *key2, const size_t key_size) {
  (void)key_size;
  char *str1 = *(char **)key1;
  char *str2 = *(char **)key2;

  return strcmp(str1, str2) == 0;
}

bool _eds_cmp_bytes(const void *key1, const void *key2, const size_t key_size) {
  return memcmp(key1, key2, key_size) == 0;
}

struct hashmap {
  void *keys;
  size_t key_size;
  void (*key_free_fn)(void *);
  const char *key_name;

  void *values;
  size_t value_size;
  void (*val_free_fn)(void *);
  const char *val_name;

  char *states;
  size_t capacity;
  size_t size;

  bool (*cmp_fn)(const void *, const void *, size_t key_size);
  size_t (*hash_fn)(const void *, size_t key_size);

  float load_factor;
};

hashmap *_hashmap_create(
    size_t capacity,
    size_t key_size,
    size_t val_size,
    char *key_name,
    char *val_name,
    bool (*cmp_fn)(const void *, const void *, size_t),
    size_t (*hash_fn)(const void *, size_t),
    float load_factor) {

  hashmap *hm = eds_malloc(sizeof(hashmap));
  hm->keys = eds_malloc(key_size * capacity);
  hm->key_size = key_size;
  hm->key_free_fn = NULL;
  hm->key_name = key_name;

  hm->values = eds_malloc(val_size * capacity);
  hm->value_size = val_size;
  hm->val_free_fn = NULL;
  hm->val_name = val_name;

  hm->states = eds_malloc(sizeof(char) * capacity);
  memset(hm->states, 0, sizeof(char) * capacity);

  hm->capacity = capacity;
  hm->size = 0;

  hm->hash_fn = hash_fn;
  hm->cmp_fn = cmp_fn;
  hm->load_factor = load_factor;

  return hm;
}

void hashmap_set_key_free_fn(hashmap *hashmap, void (*key_free_fn)(void *)) {
  hashmap->key_free_fn = key_free_fn;
}
void hashmap_set_val_free_fn(hashmap *hashmap, void (*val_free_fn)(void *)) {
  hashmap->val_free_fn = val_free_fn;
}

void _hashmap_destroy(hashmap **hashmapptr) {
  hashmap *hm = *hashmapptr;
  if (!hm)
    return;

  if (hm->val_free_fn) {
    for (size_t i = 0; i < hm->capacity; i++) {
      if (hm->states[i] == 1)
        hm->val_free_fn((char *)hm->values + i * hm->value_size);
    }
  }

  if (hm->key_free_fn) {
    for (size_t i = 0; i < hm->capacity; i++) {
      if (hm->states[i] == 1)
        hm->key_free_fn((char *)hm->keys + i * hm->key_size);
    }
  }

  free(hm->values);
  free(hm->keys);
  free(hm->states);
  free(hm);
  *hashmapptr = NULL;
}

size_t hashmap_capacity(hashmap *hashmap) {
  return hashmap->capacity;
}
size_t hashmap_size(hashmap *hashmap) {
  return hashmap->size;
}

void _hashmap_grow(hashmap *hashmap) {
  size_t cap = hashmap->capacity;
  size_t new_cap = hashmap->capacity * 2;

  void *keys_grow = eds_malloc(hashmap->key_size * new_cap);
  void *values_grow = eds_malloc(hashmap->value_size * new_cap);
  char *states_grow = eds_malloc(sizeof(char) * new_cap);
  memset(states_grow, 0, sizeof(char) * new_cap);

  for (size_t i = 0; i < cap; i++) {
    if (hashmap->states[i] != 1)
      continue;

    void *key = (char *)hashmap->keys + i * hashmap->key_size;
    void *val = (char *)hashmap->values + i * hashmap->value_size;

    size_t hash = hashmap->hash_fn(key, hashmap->key_size);
    for (size_t j = 0; j < new_cap; j++) {
      size_t idx = (hash + j) & (new_cap - 1);
      if (states_grow[idx] != 1) {
        memcpy((char *)keys_grow + idx * hashmap->key_size, key, hashmap->key_size);
        memcpy((char *)values_grow + idx * hashmap->value_size, val, hashmap->value_size);
        states_grow[idx] = 1;
        break;
      }
    }
  }

  free(hashmap->keys);
  free(hashmap->values);
  free(hashmap->states);
  hashmap->keys = keys_grow;
  hashmap->values = values_grow;
  hashmap->states = states_grow;
  hashmap->capacity = new_cap;
}

void _hashmap_set(hashmap *hashmap, void *key, void *value) {
  if (hashmap->size >= hashmap->capacity * hashmap->load_factor) {
    _hashmap_grow(hashmap);
  }

  size_t hash = hashmap->hash_fn(key, hashmap->key_size);
  for (size_t i = 0; i < hashmap->capacity; i++) {
    size_t idx = (hash + i) & (hashmap->capacity - 1);
    void *test_key = (char *)hashmap->keys + idx * hashmap->key_size;
    void *valueptr = (char *)hashmap->values + idx * hashmap->value_size;

    if (hashmap->states[idx] != 1) {
      memcpy(test_key, key, hashmap->key_size);
      memcpy(valueptr, value, hashmap->value_size);
      hashmap->states[idx] = 1;
      hashmap->size++;
      break;
    } else if (hashmap->cmp_fn(key, test_key, hashmap->key_size) == true) {
      if (hashmap->val_free_fn)
        hashmap->val_free_fn(valueptr);
      memcpy(valueptr, value, hashmap->value_size);
      break;
    }
  }
}

bool _hashmap_get(hashmap *hashmap, void *key, void *out_target) {
  size_t idx = hashmap->hash_fn(key, hashmap->key_size) & (hashmap->capacity - 1);

  for (size_t i = idx; i < hashmap->capacity; i++) {
    char state = hashmap->states[i];
    if (state == 0)
      return false;

    if (state == 1) {
      void *test_key = (char *)hashmap->keys + i * hashmap->key_size;
      if (hashmap->cmp_fn(test_key, key, hashmap->key_size) == true) {
        void *value = (char *)hashmap->values + i * hashmap->value_size;
        memcpy(out_target, value, hashmap->value_size);
        return true;
      }
    }
  }

  return false;
}

bool _hashmap_remove(hashmap *hashmap, void *key) {
  size_t hash = hashmap->hash_fn(key, hashmap->key_size);

  for (size_t i = 0; i < hashmap->capacity; i++) {
    size_t idx = (hash + i) & (hashmap->capacity - 1);
    char state = hashmap->states[idx];
    if (state == 0)
      return false;

    if (state == 1) {
      void *test_key = (char *)hashmap->keys + idx * hashmap->key_size;
      if (hashmap->cmp_fn(test_key, key, hashmap->key_size) == true) {
        void *value = (char *)hashmap->values + idx * hashmap->value_size;
        if (hashmap->val_free_fn)
          hashmap->val_free_fn(value);
        if (hashmap->key_free_fn)
          hashmap->key_free_fn(test_key);

        hashmap->states[idx] = 2;
        hashmap->size--;
        return true;
      }
    }
  }

  return false;
}

bool _hashmap_pop(hashmap *hashmap, void *key, void *out_target) {
  size_t hash = hashmap->hash_fn(key, hashmap->key_size);

  for (size_t i = 0; i < hashmap->capacity; i++) {
    size_t idx = (hash + i) & (hashmap->capacity - 1);
    char state = hashmap->states[idx];
    if (state == 0)
      return false;

    if (state == 1) {
      void *test_key = (char *)hashmap->keys + idx * hashmap->key_size;
      if (hashmap->cmp_fn(test_key, key, hashmap->key_size) == true) {
        void *value = (char *)hashmap->values + idx * hashmap->value_size;
        memcpy(out_target, value, hashmap->value_size);

        if (hashmap->key_free_fn)
          hashmap->key_free_fn(test_key);

        hashmap->states[idx] = 2;
        hashmap->size--;
        return true;
      }
    }
  }

  return false;
}

void _hashmap_assert_type(hashmap *hashmap, const char *key_name, const char *val_name, const char *action) {
  if (strcmp(key_name, hashmap->key_name) != 0 || strcmp(val_name, hashmap->val_name) != 0) {
    if (action) {
      eds_error("Type mismatch. Trying to use %s with type (%s, %s) on hashmap of type (%s, %s).",
                action,
                key_name, val_name,
                hashmap->key_name, hashmap->val_name);
    } else {
      eds_error("Type mismatch. hashmap of type (%s, %s) does not match (%s, %s).",
                hashmap->key_name, hashmap->val_name,
                key_name, val_name);
    }
  }
}

void _hashmap_assert_key_type(hashmap *hashmap, const char *key_name, const char *action) {
  if (strcmp(key_name, hashmap->key_name) != 0) {
    if (action) {
      eds_error("Type mismatch. Trying to use %s with key type '%s' on hashmap with key type '%s'.",
                action,
                key_name,
                hashmap->key_name);
    } else {
      eds_error("Type mismatch. hashmap with key type '%s' does not match '%s'",
                hashmap->key_name,
                key_name);
    }
  }
}

void _hashmap_assert_val_type(hashmap *hashmap, const char *val_name, const char *action) {
  if (strcmp(val_name, hashmap->val_name) != 0) {
    if (action) {
      eds_error("Type mismatch. Trying to use %s with value type '%s' on hashmap with value type '%s'.",
                action,
                val_name,
                hashmap->val_name);
    } else {
      eds_error("Type mismatch. hashmap with value type '%s' does not match '%s'",
                hashmap->val_name,
                val_name);
    }
  }
}

void _strmap_assert_type(hashmap *hashmap, const char *val_name, const char *action) {
  bool is_strmap = hashmap->cmp_fn == _eds_cmp_str;
  bool correct_value = strcmp(val_name, hashmap->val_name) == 0;
  if (is_strmap && !correct_value) {
    if (action) {
      eds_error("Type mismatch. Trying to use %s with type (strmap, %s) on strmap of type (%s, %s).",
                action,
                val_name,
                hashmap->key_name, hashmap->val_name);
    } else {
      eds_error("Type mismatch. strmap of type (strmap, %s) does not match (%s, %s).",
                hashmap->val_name,
                hashmap->key_name, val_name);
    }
  }
}

void _strmap_assert_strmap(hashmap *hashmap, const char *action) {
  bool is_strmap = hashmap->cmp_fn == _eds_cmp_str;
  if (!is_strmap) {
    if (action) {
      eds_error("Type mismatch. Trying to use %s with type (strmap, _) on map of type (%s, %s)",
                action,
                hashmap->key_name, hashmap->val_name);
    } else {
      eds_error("Type mismatch. Expected strmap but got hashmap of type (%s, %s)",
                hashmap->key_name, hashmap->val_name);
    }
  }
}

void hashmap_clear(hashmap *hashmap) {
  for (size_t i = 0; i < hashmap->capacity; i++) {
    if (hashmap->states[i] == 1) {
      void *key = (char *)hashmap->keys + i * hashmap->key_size;
      void *value = (char *)hashmap->values + i * hashmap->value_size;
      if (hashmap->val_free_fn)
        hashmap->val_free_fn(value);
      if (hashmap->key_free_fn)
        hashmap->key_free_fn(key);
    }
    hashmap->states[i] = 0;
  }

  hashmap->size = 0;
}

bool _hashmap_contains(hashmap *hashmap, void *key) {
  size_t idx = hashmap->hash_fn(key, hashmap->key_size) & (hashmap->capacity - 1);

  for (size_t i = idx; i < hashmap->capacity; i++) {
    char state = hashmap->states[i];
    if (state == 0)
      return false;

    void *test_key = (char *)hashmap->keys + i * hashmap->key_size;
    if (state == 1 && hashmap->cmp_fn(test_key, key, hashmap->key_size) == true) {
      return true;
    }
  }

  return false;
}
#endif // EDS_NO_HASHMAP

#ifndef EDS_NO_STRING

struct estr_header {
  size_t capacity;
  size_t length;
};

struct estr_header *_estr_header(estr str) {
  return ((struct estr_header *)str - 1);
}

size_t estr_len(estr str) {
  return _estr_header(str)->length;
}
size_t estr_cap(estr str) {
  return _estr_header(str)->capacity;
}

estr estr_create_empty(size_t capacity) {
  struct estr_header *header = eds_malloc(sizeof(char) * (capacity + 1) + sizeof(struct estr_header));
  header->capacity = capacity;
  header->length = 0;

  estr str = (estr)(header + 1);
  str[0] = '\0';
  return str;
}

estr _estr(const char *orig) {
  size_t len = strlen(orig);
  struct estr_header *header = eds_malloc(sizeof(char) * (len + 1) + sizeof(struct estr_header));
  header->capacity = len;
  header->length = len;

  estr str = (estr)(header + 1);
  memcpy(str, orig, len + 1);
  return str;
}

estr estrf(const char *fmt, ...) {
  va_list vargs;
  va_start(vargs);
  size_t len = vsnprintf(NULL, 0, fmt, vargs);
  va_end(vargs);

  struct estr_header *header = eds_malloc(sizeof(char) * (len + 1) + sizeof(struct estr_header));
  header->capacity = len;
  header->length = len;
  va_start(vargs);
  estr str = (estr)(header + 1);
  vsnprintf(str, len + 1, fmt, vargs);
  va_end(vargs);

  return str;
}

estr _estr_copy(estr *destptr, const char *src) {
  estr dest = *destptr;
  size_t srclen = strlen(src);
  if (estr_cap(dest) < srclen)
    dest = _estr_setcap(destptr, srclen);

  memcpy(dest, src, srclen + 1);
  return dest;
}

estr _estr_copy_estr(estr *destptr, estr src) {
  estr dest = *destptr;
  size_t srclen = estr_len(src);
  if (estr_cap(dest) < srclen)
    dest = _estr_setcap(destptr, srclen);

  memcpy(dest, src, srclen + 1);
  return dest;
}

estr _estr_cat(estr *destptr, const char *src) {
  estr dest = *destptr;
  size_t srclen = strlen(src);
  if (estr_cap(dest) < srclen + estr_len(dest))
    dest = _estr_setcap(destptr, srclen + estr_len(dest));

  memcpy(dest + estr_len(dest), src, srclen + 1);
  return dest;
}

estr _estr_catf(estr *destptr, const char *fmt, ...) {
  estr dest = *destptr;
  va_list vargs;
  va_start(vargs);
  size_t len = vsnprintf(NULL, 0, fmt, vargs);
  va_end(vargs);

  if (estr_cap(dest) <= estr_len(dest) + len)
    dest = _estr_setcap(destptr, estr_len(dest) + len);

  va_start(vargs);
  vsnprintf(dest + estr_len(dest), len + 1, fmt, vargs);
  dest[estr_len(dest) + len] = '\0';
  va_end(vargs);

  return dest;
}

estr _estr_cat_estr(estr *destptr, estr src) {
  estr dest = *destptr;
  size_t srclen = estr_len(src);
  if (estr_cap(dest) < srclen + estr_len(dest))
    dest = _estr_setcap(destptr, srclen + estr_len(dest));

  memcpy(dest + estr_len(dest), src, srclen + 1);
  return dest;
}

estr _estr_setlen(estr str, size_t len) {
  if (len > estr_len(str))
    eds_error("Cannot use estr_setlen with length %zu which is larger than list length %zu. \nTo extend the string use estr_setcap.", len, estr_len(str));

  str[len] = '\0';
  return str;
}

void _estr_setlen_field(estr str, size_t len) {
  _estr_header(str)->length = len;
}
estr _estr_setcap(estr *strptr, size_t cap) {
  if (!cap)
    eds_error("Cannot set estr capacity to 0");

  estr str = *strptr;
  struct estr_header *header = _estr_header(str);
  header = eds_realloc(header, sizeof(struct estr_header) + sizeof(char) * (cap + 1));
  header->capacity = cap;
  if (cap <= header->length) {
    header->length = cap;
    *((char *)header + sizeof(struct estr_header) + cap) = '\0';
  }

  str = (estr)(header + 1);
  *strptr = str;
  return str;
}

void estr_free_ptr(void *estr_ptr) {
  estr s = *(estr *)estr_ptr;
  free(_estr_header(s));
}

#endif // EDS_NO_STRING

#ifndef EDS_NO_QUEUE

struct queue {
  void *data;
  size_t size;
  size_t capacity;
  size_t data_size;
  size_t head_index;
  size_t end_index;

  const char *type_name;
};

queue *_queue_create(size_t capacity, size_t data_size, const char *type_name) {
  queue *q = eds_malloc(sizeof(queue));
  q->data = eds_malloc(data_size * capacity);
  q->data_size = data_size;
  q->capacity = capacity;
  q->head_index = 0;
  q->end_index = 0;
  q->size = 0;

  q->type_name = type_name;

  return q;
}

void queue_set_capacity(queue *q, size_t capacity) {
  if (capacity < q->size)
    eds_error("Cannot set queue capacity to %zu: lower than queue size %zu", capacity, q->size);

  void *new_data = eds_malloc(q->data_size * capacity);
  if (q->size > 0) {
    size_t first_batch = q->capacity - q->head_index;
    if (first_batch > q->size)
      first_batch = q->size;

    memcpy(new_data, (char *)q->data + q->data_size * q->head_index, q->data_size * first_batch);

    if (q->size > first_batch) {
      size_t second_batch = q->size - first_batch;
      memcpy((char *)new_data + q->data_size * first_batch, q->data, q->data_size * second_batch);
    }
  }

  free(q->data);
  q->data = new_data;
  q->capacity = capacity;
  q->head_index = 0;
  q->end_index = q->size;
}

void _queue_enqueue(queue *q, void *data) {
  if (q->size >= q->capacity)
    queue_set_capacity(q, q->capacity * 2);

  memcpy((char *)q->data + q->data_size * q->end_index, data, q->data_size);
  q->size++;
  q->end_index = (q->end_index + 1) % q->capacity;
}

void _queue_dequeue(queue *q, void *out_target) {
  if (q->size == 0)
    eds_error("Cannot dequeue from an empty queue.");

  memcpy(out_target, (char *)q->data + q->data_size * q->head_index, q->data_size);
  q->size--;
  q->head_index = (q->head_index + 1) % q->capacity;
}

void *_queue_peek(queue *q) {
  if (q->size == 0)
    eds_error("Cannot peek into an empty queue.");
  return (char *)q->data + q->data_size * q->head_index;
}
size_t queue_size(queue *q) {
  return q->size;
}

void _queue_destroy(queue **qptr) {
  queue *q = *qptr;
  if (!q)
    return;

  free(q->data);
  free(q);
  *qptr = NULL;
}

void _queue_assert_type(queue *q, const char *check, const char *action) {
  if (strcmp(check, q->type_name) != 0) {
    if (action)
      eds_error("Type mismatch. Trying to use %s with type %s on queue of type %s.", action, check, q->type_name);
    else
      eds_error("Type mismatch. Queue of type %s does not match type %s.\n", q->type_name, check);
  }
}

#endif // EDS_NO_QUEUE

#ifndef EDS_NO_STACK

struct stack {
  void *data;
  size_t capacity;
  size_t size;
  size_t data_size;

  const char *type_name;
};

stack *_stack_create(size_t capacity, size_t data_size, const char *type_name) {
  stack *s = eds_malloc(sizeof(struct stack));
  s->capacity = capacity;
  s->size = 0;
  s->data = eds_malloc(data_size * capacity);
  s->type_name = type_name;
  s->data_size = data_size;

  return s;
}

void _stack_push(stack *stack, void *data) {
  if (stack->size >= stack->capacity)
    stack_set_capacity(stack, stack->capacity * 2);

  memcpy((char *)stack->data + stack->data_size * stack->size, data, stack->data_size);
  stack->size++;
}

void _stack_pop(stack *stack, void *out_target) {
  if (stack->size == 0)
    eds_error("Cannot pop from an empty stack.");

  memcpy(out_target, (char *)stack->data + stack->data_size * (stack->size - 1), stack->data_size);
  stack->size--;
}

void stack_set_capacity(stack *stack, size_t capacity) {
  if (stack->size > capacity)
    eds_error("Cannot set stack capacity to %zu: lower than stack size %zu", capacity, stack->size);

  stack->data = eds_realloc(stack->data, stack->data_size * capacity);
  stack->capacity = capacity;
}

void *_stack_peek(stack *stack) {
  if (stack->size == 0)
    eds_error("Cannot peek into an empty stack.");

  return (void *)((char *)stack->data + stack->data_size * (stack->size - 1));
}

size_t stack_size(stack *stack) {
  return stack->size;
}

void _stack_destroy(stack **stackptr) {
  stack *s = *stackptr;
  if (!s)
    return;

  free(s->data);
  free(s);
  *stackptr = NULL;
}

void _stack_assert_type(stack *stack, const char *check, const char *action) {
  if (strcmp(check, stack->type_name) != 0) {
    if (action)
      eds_error("Type mismatch. Trying to use %s with type %s on stack of type %s.", action, check, stack->type_name);
    else
      eds_error("Type mismatch. Stack of type %s does not match type %s.\n", stack->type_name, check);
  }
}
#endif // EDS_NO_STACK

#endif // EDS_IMPLEMENTATION
