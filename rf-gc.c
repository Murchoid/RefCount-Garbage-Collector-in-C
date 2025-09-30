#include "rf-gc.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void refcount_dec(snek_object_t *obj) {
  if(obj == NULL) {
    return;
  }

  obj->refcount--;

  if(obj->refcount == 0) {
    refcount_free(obj);
  }
}

void refcount_free(snek_object_t *obj) {
  if (obj == NULL) {
    return;
  }

  switch (obj->kind) {
    case INTEGER:
    case FLOAT:
      break;

    case STRING:
      free(obj->data.v_string);
      break;

    case VECTOR3:
      refcount_dec(obj->data.v_vector3.x);
      refcount_dec(obj->data.v_vector3.y);
      refcount_dec(obj->data.v_vector3.z);
      break;

    case ARRAY:
      snek_array_t elms = obj->data.v_array;
      size_t size = elms.size;
      for(size_t i = 0; i < size; i++) {
        refcount_dec(elms.elements[i]);
      }
      free(elms.elements);
      break;
      
    default:
      break;
  }

  free(obj);
}

void refcount_inc(snek_object_t *obj) {
  if(obj == NULL) {
    return;
  }
  obj->refcount++;
}

snek_object_t *_new_snek_object() {
  // ?
  snek_object_t *newObj = calloc(1, sizeof(snek_object_t));
  if(newObj == NULL) {
    return NULL;
  }
  newObj->refcount = 1;
  return newObj;
}

snek_object_t *snek_add(snek_object_t *a, snek_object_t *b) {
  if (a == NULL || b == NULL) {
    return NULL;
  }

  switch (a->kind) {
  case INTEGER:
    switch (b->kind) {
    case INTEGER:
      return new_snek_integer(a->data.v_int + b->data.v_int);
    case FLOAT:
      return new_snek_float((float)a->data.v_int + b->data.v_float);
    default:
      return NULL;
    }
  case FLOAT:
    switch (b->kind) {
    case FLOAT:
      return new_snek_float(a->data.v_float + b->data.v_float);
    default:
      return snek_add(b, a);
    }
  case STRING:
    switch (b->kind) {
    case STRING: {
      int a_len = strlen(a->data.v_string);
      int b_len = strlen(b->data.v_string);
      int len = a_len + b_len + 1;
      char *dst = calloc(len, sizeof(char));

      strcat(dst, a->data.v_string);
      strcat(dst, b->data.v_string);

      snek_object_t *obj = new_snek_string(dst);
      free(dst);

      return obj;
    }
    default:
      return NULL;
    }
  case VECTOR3:
    switch (b->kind) {
    case VECTOR3:
      return new_snek_vector3(
        snek_add(a->data.v_vector3.x, b->data.v_vector3.x),
        snek_add(a->data.v_vector3.y, b->data.v_vector3.y),
        snek_add(a->data.v_vector3.z, b->data.v_vector3.z)
      );
    default:
      return NULL;
    }
  case ARRAY:
    switch (b->kind) {
    case ARRAY: {
      size_t a_len = (size_t)snek_length(a);
      size_t b_len = (size_t)snek_length(b);
      size_t length = a_len + b_len;

      snek_object_t *array = new_snek_array(length);

      for (int i = 0; i < a_len; i++) {
        snek_array_set(array, i, snek_array_get(a, i));
      }

      for (int i = 0; i < b_len; i++) {
        snek_array_set(array, i + a_len, snek_array_get(b, i));
      }

      return array;
    }
    default:
      return NULL;
    }
  default:
    return NULL;
  }
}

int snek_length(snek_object_t *obj) {
  // ?
  if(obj == NULL) {
    return -1;
  }
  if(obj->kind == VECTOR3) {
    return 3;
  }
  if(obj->kind == ARRAY) {
    return obj->data.v_array.size;
  }
  if(obj->kind == STRING) {
    return strlen(obj->data.v_string);
  }
  if(obj->kind == INTEGER || obj->kind == FLOAT) {
    return 1;
  }

  return -1;
}

bool snek_array_set(snek_object_t *snek_obj, size_t index, snek_object_t *value) {
  // ?
  if(snek_obj == NULL) {
    return false;
  }
  if(snek_obj->kind != ARRAY) {
    return false;
  }
  if(snek_obj ->data.v_array.size < index) {
    return false;
  }
  if(snek_obj ->data.v_array.elements[index] != NULL) {
    snek_object_t *curr = snek_obj ->data.v_array.elements[index];
    curr->refcount--;
    return false;
  }
  snek_obj ->data.v_array.elements[index] = value;
  value->refcount++;

  return true;

}

snek_object_t *snek_array_get(snek_object_t *snek_obj, size_t index) {
  // ?
  if(snek_obj == NULL) {
    return NULL;
  }
  if(snek_obj->kind != ARRAY) {
    return NULL;
  }
  if(snek_obj->data.v_array.size < index) {
    return NULL;
  }

  return snek_obj->data.v_array.elements[index];

}

snek_object_t *new_snek_array(size_t size) {
  snek_object_t *newSnekObj = _new_snek_object();
  if(newSnekObj == NULL) {
    return NULL;
  }

  snek_object_t **snekObjArr = calloc(size, sizeof(snek_object_t *));
  if(snekObjArr == NULL) {
    free(newSnekObj);
    return NULL;
  }

  newSnekObj->kind = ARRAY;
  snek_array_t newArray = {
    size,
    elements: snekObjArr
  };

  newSnekObj->data.v_array = newArray;

  return newSnekObj;
}

snek_object_t *new_snek_vector3(
    snek_object_t *x, snek_object_t *y, snek_object_t *z
) {
  if(x == NULL || y == NULL || z == NULL) {
    return NULL;
  }
  snek_object_t *newSkekObj = _new_snek_object();

  if(newSkekObj == NULL) {
    return NULL;
  }

  newSkekObj->kind = VECTOR3;

  // Increment reference counts for components
  refcount_inc(x);
  refcount_inc(y);
  refcount_inc(z);

  snek_vector_t sneckVector = { x, y, z };
  newSkekObj->data.v_vector3 = sneckVector;

  return newSkekObj;
}


snek_object_t *new_snek_float(float value) {
  snek_object_t *obj = _new_snek_object();
  if (obj == NULL) {
    return NULL;
  }

  obj->kind = FLOAT;
  obj->data.v_float = value;
  return obj;
}

snek_object_t *new_snek_integer(int value) {
  snek_object_t *new = _new_snek_object();
  if(new == NULL) {
    return NULL;
  }

  new->kind = INTEGER;
  new->data.v_int = value;
  return new;
}

snek_object_t *new_snek_string(char *value) {
  snek_object_t *obj = _new_snek_object();
  if (obj == NULL) {
    return NULL;
  }
  size_t c_length = strlen(value);
  char *new_string = malloc(c_length + 1);

  if(new_string == NULL) {
    free(obj);
    return NULL;
  }

  strcpy(new_string,value);

  obj->kind = STRING;
  obj->data.v_string = new_string;
  
  return obj;
}