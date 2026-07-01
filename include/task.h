
/******************************************************************************
*   Author:     Daniel Salame 
*   Date:       04/10/2025
*   Reviewer:   Cyrine 
*
* Description:  
*   This file defines the interface for the Task module, which provides
*   functionality for creating, managing, and running scheduled tasks.
*   Each task contains an operation function, parameters, scheduling interval,
*   a unique identifier (UID), and the next scheduled run time.
*
* Notes:
*   - Undefined behavior may occur if API functions are passed NULL pointers,
*     unless otherwise specified.
*
*******************************************************************************/
#ifndef __ILRD_TASK_H__
#define __ILRD_TASK_H__

#include "uid.h"

typedef struct task
{
   int (*op_func)(void *params);
   void *param;
   size_t interval_in_sec;
   uid_ty task_uid;
   time_t time_to_run;
   
}task_ty;



/***************************** TaskCreate *******************************/
/*
 * Description: Create a <task>.
 * 
 * Return value: Pointer to task on success, NULL on failure.
 * 
 * Complexity: O(1).
 */
task_ty* TaskCreate(int (*op_func)(void *), void *params, size_t interval);



/***************************** TaskDestroy *******************************/
/*
 * Description: Distroy a <task>.
 * 
 * Note: If <task_to_destroy> is NULL, nothing happens.
 *
 * Complexity: O(1).
 */
void TaskDestroy(task_ty* task_to_destroy);



/***************************** TaskRun *******************************/
/*
* Description: Start the scheduler operation, treverse over the tasks
*
* Return: status_ty: 
*   -   FAILURE     = -1
*   -   REPEAT      = 0,
*   -   NOT_REPEAT  = 1,
*
* Note: Undefined behavour if <task_to_run> is NULL.
*
* Complexity: O(n)
*/
int TaskRun(task_ty* task_to_run);



/***************************** TaskGetTime *******************************/
/*
* Description: getting the timestamp of the current task
*
* Return: the current timestamp of the task
*
* Note: Undefined behavour if <wanted_task> is NULL.
*
* Complexity: O(1)
*/
time_t TaskGetTimeToRun(task_ty* wanted_task);



/***************************** TaskUpdateTimeToRun *******************************/
/*
* Description: updating the current task scheduled time to run,
                based on the updated time of the clock 
*
*
* Note: Undefined behavour if <task> is NULL.
*
* Complexity: O(1)
*/
void TaskUpdateNextTimeToRun(task_ty* task);



/***************************** TaskGetUID *******************************/
/*
* Description: Get the UID of <task>
*
* Note: Undefined behavour if <task> is NULL.
*
*/
uid_ty TaskGetUID(task_ty* task);

#endif /* __ILRD_TASK_H__ */
