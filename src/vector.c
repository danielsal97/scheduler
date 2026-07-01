/*******************************************************************************
*   Author: Daniel Salame
*   Date:   26/08/25
*   Reviewr: Lior
*
*   Description:  Generic dynamic vector
    
    This files implements the vector API for generic dynamic vector,
    which stores any type of data by value using resizable vector. The
    vectpr grows will be automatically and increased mult by 2.
    User can shrink to fit by command or reserve it by commands.
    
    Limitations:
        - Undefined behavior when changing capacity that is lower than the 
          actual size.
          
        - Unedfined behavior on invalid paramaters 

        - No edge cases checking.
 
*    
*******************************************************************************/

#include <stdlib.h> /* malloc, realloc, free */ 
#include <stddef.h> /* size_t, sizeof */
#include <assert.h> /* assert */
#include <string.h> /* memcpy */

#include "vector.h"

#define GROWTH_FACTOR (2)

/*############################################################################*/

struct vector
{
    size_t size;
    size_t capacity;
    size_t element_size;
    char* data;
};

enum
{
    SUCCESS = 0,
    REALLOC_FAIL
};

vector_ty* VectorCreate(size_t capacity, size_t element_size)
{
    vector_ty* vector = (vector_ty*)malloc(sizeof(vector_ty));
    
    if (NULL == vector)
    {
        return (NULL);
    }

    vector->data = (char*)malloc(capacity * element_size);
    
    if (NULL == vector->data)
    {
        free(vector);

        return (NULL);
    }
    
    vector->size = 0;
    vector->capacity = capacity;
    vector->element_size = element_size;

    return (vector);
}


void VectorDestroy(vector_ty* vector)
{
    assert(NULL != vector);

    free(vector->data);
    vector->data = NULL;
    
    free(vector);
    vector = NULL;
}


int VectorPushBack(vector_ty* vector, const void*  data)
{
    int return_val = 0 ;

    assert(NULL != vector);

    if ((vector->size) == (vector->capacity))
    {
        return_val = VectorReserve(vector, (vector->capacity * GROWTH_FACTOR));

        if (REALLOC_FAIL == return_val)
        {
            return (REALLOC_FAIL);
        }

    }
    
    memcpy((vector->data + (vector->size * (vector->element_size))), data, vector->element_size);
    
    ++(vector->size);
    
    return (SUCCESS);
}


void VectorPopBack(vector_ty* vector)
{
    assert(NULL != vector);
    assert(0 != vector->size);

    --(vector->size);
}


size_t VectorGetSize(const vector_ty* vector)
{
    assert(NULL != vector);
    
    return (vector->size);
}


size_t VectorGetCapacity(const vector_ty* vector)
{
    assert(NULL != vector);
    
    return (vector->capacity);
}


int VectorReserve(vector_ty* vector, size_t new_capacity)
{
    char* new_data = NULL;

    assert(NULL != vector);
    assert(new_capacity >= vector->size);
    
    new_data = (char*)realloc(vector->data, new_capacity * vector->element_size);
    
    if (NULL == vector)
    {
        return (REALLOC_FAIL);
    }
    
    vector->data = new_data;
    vector->capacity = new_capacity;

    return (SUCCESS);
}


int ShrinkToFit(vector_ty* vector)
{
    assert(NULL != vector);

    return (VectorReserve(vector, vector->size)); 
}


void* GetAccessToElement(const vector_ty* vector, size_t index)
{
    assert(NULL != vector);

    return ((void*)(vector->data + index * (vector->element_size)));
}
