/******************************************************************************
*   Author:     Daniel Salame 
*   date:      
*   Reviewer:   
*
* Description:  Priority Queue Implementaion based on Vector.
*
* Notes:
*   - Undefined behavior may occur when operating on an empty priority queue unless
*     specified.
*
*******************************************************************************/

#include <assert.h>        /* assert                */
#include <stddef.h>        /* size_t, sizeof,  NULL */
#include <stdlib.h>        /* malloc, free          */

#include "vector.h"   /* Sorted List data structure */
#include "utils.h"
#include "heap_pq.h"


typedef struct pq
{
    vector_ty* vector;
    pq_cmp_priority_ty cmp;

}heap_pq_ty;

static void Remove_imp(pq_ty* pq_, size_t index);
static void HeapifyUp_imp(pq_ty* pq_, size_t curr_index_);
static void HeapifyDown_imp(pq_ty* pq_, size_t curr_index_);
static void** GetRoot(pq_ty* pq_);
static void PtrSwap(void** left, void** right);
static size_t GetParent(size_t index_);
static size_t GetLeft(size_t index_);
static size_t GetRight(size_t index_);

/******************************************************************************
                            Create
  ****************************************************************************/

heap_pq_ty* PQCreate(pq_cmp_priority_ty cmp_)
{
    /* asserts */

    /* create vector */
    heap_pq_ty* ret = malloc(sizeof(*ret));

    /* Handle failure */
    if (NULL == ret)
    {
        return (NULL);
    }

    /* Init vector struct */
    ret->vector = VectorCreate(1, sizeof(void*));

    if(NULL == ret->vector)
    {
        free(ret);

        return (NULL);
    }
    ret->cmp = cmp_;

    /* return */
    
    return (ret);
}


/******************************************************************************
                            Destroy
  ****************************************************************************/

void PQDestroy(pq_ty* pq_)
{
    /* asserts */
    assert(NULL != pq_);
    
    /* destory */
    if(pq_)
    {
        VectorDestroy(pq_->vector);

        /* dangling */
        DEBUG_ONLY(pq_->vector = BADMEM(vector_ty*));

        /* free pq */
        free(pq_);
    }
}


/******************************************************************************
                            Enqueue
  ****************************************************************************/

int PQEnqueue(pq_ty* pq_, void* new_data_)
{
    /* asserts */
    assert(NULL != pq_);

    /* VectorPushBack, handle on failure - return 1 */

    if(VectorPushBack(pq_->vector, &new_data_))
    {
        return 1;
    }
     
    /* call Heapify */
    HeapifyUp_imp(pq_, PQSize(pq_));
    
    /* return success */
    return 0;
}


/******************************************************************************
                            Dequeue
  ****************************************************************************/

void* PQDequeue(pq_ty* pq_)
{
    void* ret = NULL;
    void** arr = GetRoot(pq_);
    
    /* asserts*/
    assert(NULL != pq_);
    
    ret = GetRoot(pq_)[1];
    
    /* Swap root and last element */
    PtrSwap(&arr[1], &GetRoot(pq_)[PQSize(pq_)]); 
    
    VectorPopBack(pq_->vector);

    /* HeapifyDown */
    HeapifyDown_imp(pq_, 1);

    /* return data from root */
    return ret;
}


/******************************************************************************
                            Peek
  ****************************************************************************/

void* PQPeek(pq_ty* pq_)
{
    /* asserts */
    assert(NULL != pq_);

    /* return the last element from vector */
    return GetRoot(pq_)[1];
}


/******************************************************************************
                            IsEmpty
  ****************************************************************************/

int PQIsEmpty(const pq_ty* pq_)
{ 
    /* assert */
    assert(NULL != pq_);

    /* check if vector size is zero */
    return (0 == VectorGetSize(pq_->vector));
}


/******************************************************************************
                            Size
  ****************************************************************************/

size_t PQSize(const pq_ty* pq_)
{
    /* assert */
    assert(NULL != pq_);
    
    /* return vector size */
    return (VectorGetSize(pq_->vector));
}


/******************************************************************************
                            Clear
  ****************************************************************************/

void PQClear(pq_ty* pq_)
{
    /* assert */
    assert(NULL != pq_);

    /* remove all elements in vector */
    while(!PQIsEmpty(pq_))
    {
        VectorPopBack(pq_->vector);
    }

    /* shrink to fit - reduce memory */
    ShrinkToFit(pq_->vector);
}


/******************************************************************************
                            Erase
  ****************************************************************************/

void* PQErase(pq_ty* pq_, pq_is_match_ty is_match_, void* param_)
{
    void** arr = NULL;
    size_t i = 0;

    /* asserts */
    assert(NULL != pq_);
    
    arr = GetRoot(pq_);
    
    /* itterate over indexes */
    for(i = 1; i <= PQSize(pq_); ++i)
    {   
        /* store data in ret */
        void* ret =  arr[i];
        
        /* if is_match with param */
        if(is_match_(ret, param_))
        {
            size_t parent = GetParent(i);
            PtrSwap(&arr[i], &arr[PQSize(pq_)]);

            VectorPopBack(pq_->vector);
            
         
                if (parent >= 1 && 0 < pq_->cmp(arr[parent], arr[i]) )
                {
                    HeapifyUp_imp(pq_, i);
                }
                else
                {
                    HeapifyDown_imp(pq_, i);
                }
            /* retrun data */
            return ret;
        }
    }
    
    /* return NULL - data not found */
    return NULL;

                
}

static void HeapifyDown_imp(pq_ty* pq_, size_t idx_)
{
    void** arr = NULL;
    size_t copy_val = 0; 
    size_t left_idx = 0;
    size_t right_idx = 0;
    /* asserts */
    assert(NULL != pq_);
    
    if(idx_ > PQSize(pq_))
    {
        return;
    }

    arr = GetRoot(pq_);
    left_idx = GetLeft(idx_);
    right_idx = GetRight(idx_); 

    /* copy of curr_index_ */
    copy_val = idx_;


    /* check if left value is greater than curr_index */
    if (left_idx <= PQSize(pq_) && 0 < pq_->cmp(arr[idx_], arr[left_idx]))
    {
        /* update curr_index_ */
        idx_ = left_idx;
    }

    /* check if right index is greater than curr_index */
    if (right_idx <= PQSize(pq_) && 0 < pq_->cmp(arr[idx_], arr[right_idx]))
    {
        /* update curr_index_ */
        idx_ = right_idx;
    }
    
    /* if curr_index_ isn't equal to its copy */
    if (idx_ != copy_val)
    {
        /* swap */
        PtrSwap(&arr[idx_], &arr[copy_val]);
        
        /* recurssion on heapify */
        HeapifyDown_imp(pq_, idx_);
    }

}



static void HeapifyUp_imp(pq_ty* pq_, size_t curr_index_)
{
    void** arr = NULL;
    size_t parent_idx = 0;

    assert(NULL != pq_);
    assert(0 != curr_index_);

    /* base case: at root */
    if (curr_index_ <= 1)
    {
        return;
    }

    arr = GetRoot(pq_);
    parent_idx = GetParent(curr_index_);

    /* if parent is greater than child (min-heap), swap and recurse */
    if (pq_->cmp(arr[parent_idx], arr[curr_index_]) > 0)
    {
        PtrSwap(&arr[parent_idx], &arr[curr_index_]);
        HeapifyUp_imp(pq_, parent_idx);
    }
 }
static void PtrSwap(void** left, void** right)
{
    void* temp = NULL;

    assert(NULL != left);
    assert(NULL != right);
    
    temp = *left;
    
    *left = *right;
    
    *right = temp;
}


static void** GetRoot(pq_ty* pq_)
{
    return (void**)GetAccessToElement(pq_->vector, 0) - 1;
}


static size_t GetParent(size_t index_)
{
    return (index_ / 2);
}


static size_t GetLeft(size_t index_)
{
    return (index_ * 2);
}


static size_t GetRight(size_t index_)
{

    return (2 * index_ + 1);
}


#ifndef NDEBUG
/******************************************************************************
                            Printing Priority Queue on debug mode
  ****************************************************************************/

void PrintQueue(pq_ty* pq_, pq_action_ty action)
{
    int i = 0;

    for(i = 1; i <= PQSize(pq_); ++i)
    {   
        printf("%d, ", *(int*)GetRoot(pq_)[i]) ;
    }
}

#endif

