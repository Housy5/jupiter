
#ifndef JUPITER_H
#define JUPITER_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define DEFAULT_STRING_SIZE 64

// M A C R O S
// =========================================================================


#define get(array, index) (array)->items[(index)]

#define da_reserve(array, capacity) do { \
    if ((capacity) > (array)->cap && \
        (capacity) <= SIZE_MAX / sizeof(*(array)->items)) { \
        void *new_items = realloc( \
            (array)->items, \
            (capacity) * sizeof(*(array)->items) \
        ); \
        if (new_items != NULL) { \
            (array)->items = new_items; \
            (array)->cap = (capacity); \
        } \
    } \
} while (0)

#define da_append(array, value) do { \
    if ((array)->size >= (array)->cap) { \
        size_t new_cap = (array)->cap == 0 ? 8 : (array)->cap * 2; \
        da_reserve(array, new_cap); \
    } \
    if ((array)->size < (array)->cap) { \
        (array)->items[(array)->size++] = (value); \
    } \
} while (0)

#define da_insert(array, index, value) do { \
    if ((index) <= (array)->size) { \
        if ((array)->size >= (array)->cap) { \
            size_t new_cap = (array)->cap == 0 ? 8 : (array)->cap * 2; \
            da_reserve(array, new_cap); \
        } \
        if ((array)->size < (array)->cap) { \
            for (size_t i = (array)->size; i > (index); i--) { \
                (array)->items[i] = (array)->items[i - 1]; \
            } \
            (array)->items[index] = (value); \
            (array)->size++; \
        } \
    } \
} while (0)

#define da_remove(array, index) do { \
    if ((index) < (array)->size) { \
        for (size_t i = (index); i + 1 < (array)->size; i++) { \
            (array)->items[i] = (array)->items[i + 1]; \
        } \
        (array)->size--; \
    } \
} while (0)

#define da_pop(array) \
    ((array)->items[--(array)->size])

#define da_poll(array) \
    ((array)->items[--(array)->size + 0]) 

#define da_peek_stack(array) \
    ((array)->items[(array)->size - 1])

#define da_peek_queue(array) \
    ((array)->items[0])

#define da_clear(array) \
    ((array)->size = 0)

#define da_free(array) do { \
    free((array)->items); \
    (array)->items = NULL; \
    (array)->size = 0; \
    (array)->cap = 0; \
} while (0)





// STRING
// ======================================================================


typedef struct {
    size_t size;
    size_t cap;
    char* items;
} jstr;

typedef jstr* JS;

typedef struct {
    size_t size;
    size_t cap;
    JS* items;
} js_list;

js_list* js_list_new(void);
void js_list_free(js_list*);

void js_list_print(js_list*);
void js_list_clear(js_list*);


JS js_new(const char* cstr);
JS js_empty(void);
void js_free(JS s);

JS js_merge(JS dest, JS src); // consumes the source.
JS js_append(JS dest, JS src);
JS js_append_cstr(JS dest, const char* src);
JS js_append_char(JS dest, const char c);
JS js_lower(JS s);
JS js_upper(JS s);
JS js_copy(JS s);
JS js_substr(JS s, size_t start, size_t end);
JS js_chop(JS str, size_t start, size_t end); // consumes the original.
js_list* js_split(JS s, const char delimiter);

size_t js_find_char(JS s, char c);
size_t js_find_str(JS s, JS target);
size_t js_find_cstr(JS s, const char* target);

bool js_equals(JS a, JS b);
bool js_equals_ic(JS a, JS b); // ignore case
bool js_equals_cstr(JS a, const char* cstr);
bool js_equals_cstric(JS a, const char* cstr); // ignore case
bool js_startswith(JS a, JS b);
bool js_startswith_cstr(JS a, const char* cstr);
bool js_endswith(JS a, JS b);
bool js_endswith_cstr(JS str, const char* cstr);








// I/O
// =======================================================================


JS js_readline(void);
JS js_prompt(JS s); // consumes prompt message
JS js_prompt_cstr(const char* cstr);
void js_print(JS s);
void js_print_consume(JS s); // consumes source
void js_println(JS s);
void js_println_consume(JS s); // consumes source








#ifdef JUPITER_IMPLEMENTATION






// I/O IMPLEMENTATION
// =======================================================================

JS js_prompt(JS s) {
    JS result = js_prompt_cstr(s->items);
    js_free(s);
    return result;
}

JS js_prompt_cstr(const char* cstr) {
    printf("%s", cstr);
    return js_readline();
}

JS js_readline(void) { //standard input
    JS line = js_empty();
    if (!line) return NULL;

    int c;
    while ((c = getc(stdin)) != '\n' && c != EOF) {
        if (c == '\r') continue;
        js_append_char(line, (char)c);
    }
    return line;
}

void js_print(JS s) {
    fwrite(s->items, 1, s->size, stdout);
}

void js_print_consume(JS s) {
    js_print(s);
    js_free(s);
}

void js_println(JS s) {
    js_print(s);
    putc('\n', stdout);
}

void js_println_consume(JS s) {
    js_println(s);
    js_free(s);
}











// STRING IMPLEMENTATION
// =======================================================================

void js_list_free(js_list* list) {
    free(list->items);
    free(list);
}

void js_list_print(js_list* list) {
    printf("js_list (%zu items)\n", list->size);
    printf("--------------------\n");

    for (size_t i = 0; i < list->size; i++) {
        printf("  [%zu] ", i);
        js_println(list->items[i]);
    }

    printf("--------------------\n");
}

js_list* js_list_new() {
    js_list* list = malloc(sizeof(js_list));
    list->size = 0;
    list->cap = 16;
    list->items = malloc(sizeof(jstr) * list->cap);
    memset(list->items, 0, sizeof(jstr) * list->cap);
    return list;
}

js_list* js_split(JS str, const char delimiter) {
    js_list* list = js_list_new();

    char buffer[str->size + 1];
    memset(buffer, 0, str->size + 1);

    size_t count = 0;
    char* cursor = str->items;

    while (*cursor) {

        if (*cursor == delimiter) {
            if (*buffer == '\0') {
                cursor++;
                continue;
            }
            cursor++;
            count = 0;
            JS string = js_new(buffer);
            memset(buffer, 0, str->size);
            da_append(list, string);
        }
        else {
            buffer[count] = *cursor;
            count++;
            cursor++;
        }
    }

    if (*buffer != '\0') {
        JS remaining = js_new(buffer);
        da_append(list, remaining);
    }

    return list;
}

bool js_endswith(JS a, JS b) {
    return js_endswith_cstr(a, b->items);
}

bool js_endswith_cstr(JS str, const char* cstr) {
    size_t a_len = str->size;
    size_t b_len = strlen(cstr);

    if (b_len > a_len) return false;

    char* sub = str->items + (a_len - b_len);
    return memcmp(sub, cstr, b_len) == 0;
}


bool js_startswith(JS a, JS b) {
    return js_startswith_cstr(a, b->items);
}


bool js_startswith_cstr(JS str, const char* cstr) {
    size_t length = strlen(cstr);
    if (length >= str->size) return false;
    return memcmp(str->items, cstr, length) == 0;
}


JS js_chop(JS str, size_t start, size_t end) {
    JS substr = js_substr(str, start, end);
    js_free(str);
    return substr;
}


JS js_substr(JS str, size_t start, size_t end) {
    if (start >= end || end > str->size) return NULL;

    JS result = malloc(sizeof(jstr));
    if (!result) return NULL;

    size_t len = end - start;

    result->size = len;
    result->cap = len;
    result->items = malloc(len + 1);

    if (!result->items) {
        free(result);
        return NULL;
    }

    memcpy(result->items, str->items + start, len);
    result->items[len] = '\0';

    return result;
}

JS js_lower(JS s) {
    size_t offset = 'a' - 'A';
    for (size_t i = 0; i < s->size; i++) {
        if (s->items[i] >= 'A' && s->items[i] <= 'Z') {
            s->items[i] += offset;
        }
    }
    return s;
}

JS js_upper(JS s) {
    size_t offset = 'a' - 'A';
    for (size_t i = 0; i < s->size; i++) {
        if (s->items[i] >= 'a' && s->items[i] <= 'z') {
            s->items[i] -= offset;
        }
    }
    return s;
}

bool js_equals(JS a, JS b) {
    if (a == b) return true;
    if (a->size != b->size) return false;
    return strncmp(a->items, b->items, a->size) == 0;
}

bool js_equals_ic(JS a, JS b) {
    if (a == b) return true;
    if (a->size != b->size) return false;
    return strncasecmp(a->items, b->items, a->size) == 0;
}

bool js_equals_cstr(JS a, const char* c) {
    if (strnlen(c, a->size) != a->size) return false;
    return strncmp(a->items, c, a->size);
}

bool js_equals_cstric(JS a, const char* c) {
    if (strnlen(c, a->size) != a->size) return false;
    return strncasecmp(a->items, c, a->size);
}

size_t js_find_cstr(JS s, const char* cstr) {
    char* cursor = s->items;

    while (*cursor) {
        if (*cursor == *cstr) {
            if (strncmp(cstr, cursor, strlen(cstr)) == 0) {
                return (size_t)(cursor - s->items);
            }
        }
        cursor++;
    }

    return SIZE_MAX;
}

size_t js_find_str(JS s, JS target) {
    if (target->size == 0)
        return 0;

    if (target->size > s->size)
        return SIZE_MAX;

    char* cursor = s->items;
    char* end = s->items + s->size - target->size + 1;

    while (cursor < end) {
        if (*cursor == *target->items &&
            memcmp(cursor, target->items, target->size) == 0) {
            return (size_t)(cursor - s->items);
        }

        cursor++;
    }

    return SIZE_MAX;
}

size_t js_find_char(JS s, char c) {
    for (size_t i = 0; i < s->size; i++) {
        if (s->items[i] == c) return i;
    }
    return SIZE_MAX;
}

JS js_copy(JS s) {
    JS new = malloc(sizeof(jstr));
    char* new_items = malloc(sizeof(char) * s->cap + 1);
    memset(new_items, 0, sizeof(char) * s->cap + 1);
    memcpy(new_items, s->items, sizeof(char) * s->cap);
    new->cap = s->cap;
    new->size = s->size;
    new->items = new_items;
    return new;
}

JS js_append_char(JS dest, const char c) {
    da_append(dest, c);
    da_append(dest, 0);
    dest->size--;
    return dest;
}

JS js_merge(JS dest, JS src) {
    js_append(dest, src);
    js_free(src);
    return dest;
}

JS js_append(JS dest, JS src) {
    for (size_t i = 0; i < src->size; i++) {
        da_append(dest, src->items[i]);
    }
    da_append(dest, 0);
    dest->size--;
    return dest;
}

JS js_append_cstr(JS dest, const char* src) {
    size_t len = strlen(src);
    for (size_t i = 0; i < len; i++) {
        da_append(dest, src[i]);
    }
    da_append(dest, 0);
    dest->size--;
    return dest;
}

JS js_empty(void) {
    JS result = malloc(sizeof(jstr));
    if (result == NULL) return NULL;

    result->cap = 32;
    result->size = 0;

    size_t item_length = sizeof(char) * result->cap + 1;
    result->items = malloc(item_length);
    if (result->items == NULL) {
        free(result);
        return NULL;
    }
    memset(result->items, 0, item_length);

    return result;
}

JS js_new(const char* cstr) {
    JS result = malloc(sizeof(jstr));
    if (result == NULL) return NULL;

    size_t len = strlen(cstr);
    result->size = len;
    result->cap = DEFAULT_STRING_SIZE;

    while (len > result->cap) {
        result->cap *= 2;
    }

    result->items = malloc((sizeof(char) * result->cap) + 1);
    if (result->items == NULL) {
        free(result);
        return NULL;
    }

    memset(result->items, 0, sizeof(char) * result->cap + 1);
    memcpy(result->items, cstr, len);
    return result;
}

void js_free(JS s) {
    free(s->items);
    s->items = NULL;
    s->cap = 0;
    s->size = 0;
    free(s);
}

#endif // JUPITER_IMPLEMENTATION
#endif 