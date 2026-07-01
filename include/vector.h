/*******************************************************************************
*   Author: Daniel Salame
*   Date:   26/08/25
*   Reviewr: Lior
*
*   Description:  Generic dynamic vector
    
    This files defines the API for generic dynamic vector,
    which stores any type of data by value using resizable vector. The
    vector grows will be automatically and increased mult by 2.
    User can shrink to fit by command or reserve it by commands.
    
    Limitations:
        - Undefined behavior when changing capacity that is lower than the 
          actual size.
          
        - Unedfined behavior on invalid paramaters 

        - No edge cases checking.
 
*    
*******************************************************************************/

#ifndef __ILRD_VECTOR_H__
#define __ILRD_VECTOR_H__

#include "stddef.h" /* size_t */

typedef struct vector vector_ty;


/* Creates a new vector with given capacity and element size.
 * UB if capacity == 0. Returns NULL on allocation failure.
 *  Runtime: O(systemcall) */
vector_ty* VectorCreate(size_t capacity, size_t element_size);


/* Frees all resources used by the vector 
 * UB if vector is NULL. 
 * RunTime: O(systemcall */
void VectorDestroy(vector_ty* vector);


/* Appends an element. Resizes if needed.
 * Returns 0 on success, 1 on failure.
 * UB if vector or data is NULL. 
 * Runtime: Amorized O(1), worst case O(systemcall). */
int VectorPushBack(vector_ty* vector, const void*  data);


/* Removes the last element.
 * UB if vector is NULL or empty.
 * Runtime: O(1). */
void VectorPopBack(vector_ty* vector);


/* Returns current number of elements.
 * UB if vector is NULL. 
 * Runtime: O(1). */
size_t VectorGetSize(const vector_ty* vector);
    

/* Returns current capacity.
 * UB if vector is NULL.
 * Runtime: O(1). */
size_t VectorGetCapacity(const vector_ty* vector);


/* Increases capacity to new_capacity.
 * UB if vector is NULL or new_capacity < size.
 * Returns 0 on success, 1 on failure.
 * Runtime O(systemcall). */
int VectorReserve(vector_ty* vector, size_t new_capacity);


/* Shrinks capacity to match size.
 * UB if vector is NULL.
 * Returns 0 on success, 1 on failure.
 * Runtime O(systemcall). */
int  ShrinkToFit(vector_ty* vector);


/* Returns pointer to element at index.
 * UB if vector is NULL or index >= size.
 * Runtime: O(1). */
void* GetAccessToElement(const vector_ty* vector, size_t index);

#endif /* __ILRD_VECTOR_H__ */




