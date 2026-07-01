/******************************************************************************
*   Author:     Daniel Salame 
*   date:       
*   Reviewer:    
*
* Description:  Priority Queue API.
*
* Functionality:
*
*   - Create:   Create a new priority queue.
*   - Destroy:  Destroy priority queue and free all resources.
*   - Enqueue:  Insert a new data.
*   - Dequeue:  Remove the the prioritized data.
*   - Peek:     Get the prioritized data.
*   - IsEmpty:  Check if the priority queue is empty.
*   - Size:     Get the size of priority queue.
*   - Clear:    clear all data in priority queue.
*   - Erease:   Remove member from the priority queue.
*
* Notes:
*   - Undefined behavior may occur when operating on an empty priority queue unless
*     specified.
*
*******************************************************************************/

#ifndef __ILRD_PQ_H__
#define __ILRD_PQ_H__

#include <stddef.h> /* size_t */

typedef struct pq pq_ty;

#ifndef NDEBUG

/*********************************************************************  
 *  Action function for debugging
 ********************************************************************/ 
typedef int (*pq_action_ty)(void* data1, void* data2);

#endif 


/*********************************************************************  
 * Description: Match predicate function:
 * Return value: 1 - True, 0 - False.
 ********************************************************************/ 
typedef int (*pq_is_match_ty)(void* data, void* param);

/********************************************************************* 
 * Description: Comparison function
 * Return value:
 *   - > 0 if data1 has greater priority than data2
 *   - < 0 if data1 has lower priority than data2
 *   - = 0 if data1 has the same priority as data2
 ********************************************************************/
typedef int (*pq_cmp_priority_ty)(void* data1, void* data2);

/***************************** PQCreate *******************************/
/*
 * Description: Create a priority queue prioritized by <cmp>.
 * 
 * Return value: Pointer to queue on success, NULL on failure.
 * 
 * Complexity: O(1)
 */
pq_ty* PQCreate(pq_cmp_priority_ty cmp);


/***************************** PQDestroy ******************************/
/*
 * Description: Destroy <pq> and all data stored in it.
 * 
 * Note: If <pq> is NULL, nothing happens.
 * 
 * Complexity: O(n)
 */
void PQDestroy(pq_ty* pq);


/***************************** PQEnqueue *******************************/
/*
 * Description: Insert <new_data> into the <pq>.
 * 
 * Return value: 0 on success, 1 on failure.
 * 
 * Note: Undefined behavior if <pq> is NULL.
 * 
 * Complexity: O(n)
 */
int PQEnqueue(pq_ty* pq, void* new_data);


/***************************** PQDequeue *******************************/
/*
 * Description: Remove <elem> with highest priority from the <pq>.
 * 
 * Return value: data of the deququed element.
 * 
 * Note: Undefined behavior if <pq> is empty.
 * 
 * Complexity: O(1)
 */
void* PQDequeue(pq_ty* pq);


/***************************** PQPeek *******************************/
/*
 * Description: returns the data of the element 
 *              with the highest priority in the queue.
 * 
 * Note: Undefined behavior if <pq> is NULL.
 * 
 * Complexity: O(1)
 */
void* PQPeek(pq_ty* pq);


/***************************** PQIsEmpty *****************************/
/*
 * Description: Check if the queue is empty.
 * 
 * Return: 1 if empty, 0 otherwise.
 * 
 * Complexity: O(1)
 */
int PQIsEmpty(const pq_ty* pq);


/***************************** PQSize *********************************/
/*
 * Description: Return the size of the queue.
 * 
 * Note: Undefined behavior if <pq> is NULL.
 * 
 * Complexity: O(n)
 */
size_t PQSize(const pq_ty* pq);


/***************************** PQClear *********************************/
/*
 * Description: Clear all queue elemnts, <pq> will become valid empty queue.
 * 
 * Note: Undefined behavior if <pq> is NULL.
 * 
 * Complexity: O(n)
 */
void PQClear(pq_ty* pq);


/***************************** PQErase *********************************/
/*
 * Description: Removes the first element from <pq> that matches <param>, 
 *              according to the <is_match> comparison function.
 * 
 * Note: Undefined behavior if <pq> is NULL.
 *       Undefined behavior if <is_match> is NULL.
 *
 * Return: If found, the data of the erased element, otherwise return NULL.
 *
 * Complexity: O(n)
 */
void* PQErase(pq_ty* pq, pq_is_match_ty is_match, void* param);

#ifndef NDEBUG 
/******************************************************************************
                            Printing Priority Queue on debug mode
  ****************************************************************************/
void PrintQueue(pq_ty* pq, pq_action_ty action);
#endif /* end NDEBUG */

#endif /* __ILRD_PQ_H__ */
