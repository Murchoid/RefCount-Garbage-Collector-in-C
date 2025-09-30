#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "rf-gc.h"

void test_integers() {
    printf("\nTesting integers...");
    // Test creation
    snek_object_t *int1 = new_snek_integer(42);
    assert(int1->kind == INTEGER);
    assert(int1->data.v_int == 42);
    assert(snek_length(int1) == 1);

    // Test addition of integers
    snek_object_t *int2 = new_snek_integer(58);
    snek_object_t *sum = snek_add(int1, int2);
    assert(sum->kind == INTEGER);
    assert(sum->data.v_int == 100);

    // Test addition with float
    snek_object_t *float1 = new_snek_float(0.5);
    snek_object_t *mixed = snek_add(int1, float1);
    assert(mixed->kind == FLOAT);
    assert(fabs(mixed->data.v_float - 42.5) < 0.0001); 

    free(int1);
    free(int2);
    free(sum);
    free(float1);
    free(mixed);
    printf("OK\n");
}

void test_floats() {
    printf("Testing floats...");
    // Test creation
    snek_object_t *float1 = new_snek_float(3.14);
    assert(float1->kind == FLOAT);
    assert(fabs(float1->data.v_float - 3.14) < 0.0001);
    assert(snek_length(float1) == 1);

    // Test float addition
    snek_object_t *float2 = new_snek_float(2.86);
    snek_object_t *sum = snek_add(float1, float2);
    assert(sum->kind == FLOAT);
    assert(fabs(sum->data.v_float - 6.0) < 0.0001);

    free(float1);
    free(float2);
    free(sum);
    printf("OK\n");
}

void test_strings() {
    printf("Testing strings...");
    // Test creation
    snek_object_t *str1 = new_snek_string("hello");
    assert(str1->kind == STRING);
    assert(strcmp(str1->data.v_string, "hello") == 0);
    assert(snek_length(str1) == 5);

    // Test string concatenation
    snek_object_t *str2 = new_snek_string(" world");
    snek_object_t *concat = snek_add(str1, str2);
    assert(concat->kind == STRING);
    assert(strcmp(concat->data.v_string, "hello world") == 0);

    // Test invalid addition
    snek_object_t *int1 = new_snek_integer(42);
    assert(snek_add(str1, int1) == NULL);

    free(str1->data.v_string);
    free(str1);
    free(str2->data.v_string);
    free(str2);
    free(concat->data.v_string);
    free(concat);
    free(int1);
    printf("OK\n");
}

void test_vectors() {
    printf("Testing vectors...");
    // Test vector creation
    snek_object_t *x1 = new_snek_integer(1);
    snek_object_t *y1 = new_snek_integer(2);
    snek_object_t *z1 = new_snek_integer(3);
    snek_object_t *vec1 = new_snek_vector3(x1, y1, z1);
    
    assert(vec1->kind == VECTOR3);
    assert(vec1->data.v_vector3.x->data.v_int == 1);
    assert(vec1->data.v_vector3.y->data.v_int == 2);
    assert(vec1->data.v_vector3.z->data.v_int == 3);

    // Test vector addition
    snek_object_t *x2 = new_snek_integer(4);
    snek_object_t *y2 = new_snek_integer(5);
    snek_object_t *z2 = new_snek_integer(6);
    snek_object_t *vec2 = new_snek_vector3(x2, y2, z2);

    snek_object_t *sum_vec = snek_add(vec1, vec2);
    assert(sum_vec->kind == VECTOR3);
    assert(sum_vec->data.v_vector3.x->data.v_int == 5);
    assert(sum_vec->data.v_vector3.y->data.v_int == 7);
    assert(sum_vec->data.v_vector3.z->data.v_int == 9);

    // Test invalid addition
    snek_object_t *int1 = new_snek_integer(42);
    assert(snek_add(vec1, int1) == NULL);

    // Free the vectors first
    free(vec1);  // This contains x1, y1, z1
    free(vec2);  // This contains x2, y2, z2
    free(sum_vec);
    free(int1);
    printf("OK\n");
}

void test_arrays() {
    printf("Testing arrays...");
    // Test array creation
    snek_object_t *arr1 = new_snek_array(3);
    assert(arr1->kind == ARRAY);
    assert(arr1->data.v_array.size == 3);

    // Test array setting and getting
    snek_object_t *int1 = new_snek_integer(1);
    snek_object_t *int2 = new_snek_integer(2);
    snek_object_t *int3 = new_snek_integer(3);

    assert(snek_array_set(arr1, 0, int1));
    assert(snek_array_set(arr1, 1, int2));
    assert(snek_array_set(arr1, 2, int3));

    assert(snek_array_get(arr1, 0)->data.v_int == 1);
    assert(snek_array_get(arr1, 1)->data.v_int == 2);
    assert(snek_array_get(arr1, 2)->data.v_int == 3);

    // Test array concatenation
    snek_object_t *arr2 = new_snek_array(2);
    snek_object_t *int4 = new_snek_integer(4);
    snek_object_t *int5 = new_snek_integer(5);

    assert(snek_array_set(arr2, 0, int4));
    assert(snek_array_set(arr2, 1, int5));

    snek_object_t *concat_arr = snek_add(arr1, arr2);
    assert(concat_arr->kind == ARRAY);
    assert(concat_arr->data.v_array.size == 5);
    assert(snek_array_get(concat_arr, 3)->data.v_int == 4);
    assert(snek_array_get(concat_arr, 4)->data.v_int == 5);

    // Free the original arrays
    free(arr1->data.v_array.elements);
    free(arr1);
    free(arr2->data.v_array.elements);
    free(arr2);
    
    // Free the concatenated array
    free(concat_arr->data.v_array.elements);
    free(concat_arr);
    
    // Free the integer objects
    free(int1);
    free(int2);
    free(int3);
    free(int4);
    free(int5);
    printf("OK\n");
}

void test_refcounting() {
    printf("Testing reference counting...");
    
    // Test _new_snek_object creation
    snek_object_t *obj = _new_snek_object();
    assert(obj != NULL);
    assert(obj->refcount == 1);

    // Test refcount increment
    refcount_inc(obj);
    assert(obj->refcount == 2);

    // Test refcount decrement
    refcount_dec(obj);
    assert(obj->refcount == 1);

    // Test different types with refcounting
    // Integer
    snek_object_t *int_obj = new_snek_integer(42);
    assert(int_obj->refcount == 1);
    refcount_inc(int_obj);
    assert(int_obj->refcount == 2);
    refcount_dec(int_obj);
    assert(int_obj->refcount == 1);
    refcount_dec(int_obj);  // This should free the object

    // String
    snek_object_t *str_obj = new_snek_string("test");
    assert(str_obj->refcount == 1);
    refcount_inc(str_obj);
    assert(str_obj->refcount == 2);
    refcount_dec(str_obj);
    assert(str_obj->refcount == 1);
    refcount_dec(str_obj);  // This should free both string and object

    // Test NULL handling
    refcount_inc(NULL);  // Should handle this gracefully
    refcount_dec(NULL);  // Should handle this gracefully

    printf("OK\n");
}

int main() {
    printf("\nStarting tests...\n");
    
    test_integers();
    test_floats();
    test_strings();
    test_vectors();
    test_arrays();
    test_refcounting();
    
    printf("\nAll tests completed successfully!\n");
    return 0;
}
