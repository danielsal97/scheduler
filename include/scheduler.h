
/******************************************************************************
*   Author:     Daniel Salame 
*   date:       05/10/2025
*   Reviewer:   Cyrine 
*
* Description: 
*   This file defines the interface for Sone single CPU core scheduler,
*   which provides functionallity for creating, managing and run scheduler tasks.
*   supports create, destroy, run, stop, is_empty, clear, size
*   and clear of scheduler process.
*
* Notes:
*   - Undefined behavior when shceduler is NULL.
*
*******************************************************************************/

#ifndef __ILRD_SCHEDULER_H__
#define __ILRD_SCHEDULER_H__

#include <stddef.h>  /* size_t */

#include "uid.h"


typedef struct scheduler sched_ty;

/***************************** SchedulerCreate *******************************/
/*
 * Description: Create a scheduler.
 * 
 * Return value: Pointer to scheduler on success, NULL on failure.
 * 
 * Complexity: O(1).
 */
sched_ty* SchedulerCreate(void);



/***************************** SchedDestroy ******************************/
/*
 * Description: Destroy <scheduler> and all tasks stored in it.
 * 
 * Note: If <scheduler> is NULL, nothing happens.
 * 
 * Complexity: O(n).
 */
void SchedDestroy(sched_ty* scheduler);                                                                         



/***************************** SchedRemoveTask ******************************/
/*
 * Description: Remove <uid_to_remove> form <scheduler>.
 * 
 * Note: Undefined behaviour If <scheduler> is NULL.
 * 
 * Return: 0 if task exist and was removed, 1 if not exist 
 * Complexity: O(n).
 */
int SchedRemoveTask(sched_ty* scheduler, uid_ty uid_to_remove);



/***************************** SchedAddTask ******************************/
/*
 * Description: Adds a new task to the scheduler.
 * 
 * Note: Undefined behavior if <scheduler> or <sched_task_op_ty> is NULL.
 * 
 * Parameters: 
 *      - scheduler:          The active scheduler instance.
 *      - sched_task_op_ty:   Operation function to execute.
 *                                return values:
 *                                  FAILURE     = -1
 *                                  REPEAT      = 0,
 *                                  NOT_REPEAT  = 1,
 *      - param:              Parameters passed to the operation function.
 *      - interval:           Time interval between executions.
 *
 * Return value: 
 *      - Task UID on success.
 *      - Invalid UID on failure.
 *
 * Complexity: O(n)
 */
uid_ty SchedAddTask(sched_ty* scheduler, 
                    int (*sched_task_op_ty)(void*),
                    void *param, size_t interval_in_sec);



/***************************** SchedRun ******************************/
/*
 * Description: Executes tasks in their scheduled order, 
 *              responding to each task's return status.
 * 
 * Note:
 *      - Undefined behavior if <scheduler> is NULL.
 *      - Execution stops when a task returns FAILURE or STOP.
 * 
 * Return: SUCCESS = 0 
 *         FAILURE = 1
 *         STOPPED = 2
 * Complexity: O(n).
 */
int  SchedRun(sched_ty* scheduler);



/***************************** SchedStop ******************************/
/*
 * Description: Stop <scheduler> 
 * 
 * Note: Undefined behaviour If <scheduler> is NULL.
 * 
 * Complexity: O(1).
 */
void SchedStop(sched_ty* scheduler);



/***************************** SchedSize *********************************/
/*
 * Description: Return number of tasks in  scheduler.
 * 
 * Note: Undefined behavior if <scheduler> is NULL.
 * 
 * Complexity: O(n).
 */
size_t SchedSize(const sched_ty* scheduler);



/***************************** SchedIsEmpty *****************************/
/*
 * Description: Check if the scheduler is empty.
 * 
 * Return: 1 if empty, 0 otherwise.
 *
 * Notes:
 *   - Undefined behavior if <scheduler> is NULL.
 * 
 * Complexity: O(1).
 */
int SchedIsEmpty(const sched_ty* scheduler);



/***************************** SchedClear *****************************/
/*
 * Description: Clear all tasks from <scheduler>
 * 
 * Notes:
 *   - Undefined behavior if <scheduler> is NULL.
 * 
 * Complexity: O(n).
 */
void SchedClear(sched_ty* scheduler);

#endif /* __ILRD_SCHEDULER_H__ */
