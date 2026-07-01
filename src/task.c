/******************************************************************************
*   Author:     Daniel Salame 
*   Date:       04/10/2025
*   Reviewer:   Cyrine 
*
* Description:  
*   This file implements for the Task module, which provides
*   functionality for creating, managing, and running tasks.
*   Each task contains an operation function, parameters, scheduling interval,
*   a unique identifier (UID), and the next scheduled run time.
*
* Notes:
*   - Undefined behavior may occur if API functions are passed NULL pointers,
*     unless otherwise specified.
*
*******************************************************************************/

#include <time.h>    /* time                 */
#include <stdlib.h>  /* malloc, free, size_t */
#include "uid.h"     /* uid                  */

#include "task.h"

typedef enum 
{
    REPEAT      = 0,
    NOT_REPEAT  = 1,
    FAILURE     = -1

}status_ty;

/******************************************************************************
 *                              TaskCreate
 * ***************************************************************************/
task_ty* TaskCreate(int (*op_func)(void *), void *params, size_t interval)
{
    task_ty* task = (task_ty*)malloc(sizeof(*task));
    
    if(NULL == task)
    {
        return (NULL);
    }

    task->op_func = op_func;
    task->param = params;
    task->interval_in_sec = interval;
    task->time_to_run = time(NULL) + interval;
    
    task->task_uid = UIDCreate();

    if(UIDIsSame(task->task_uid, UIDBadUID))
    {
        free(task);

        return (NULL);
    }

    return (task);


}

/******************************************************************************
 *                              TaskDestroy
 * ***************************************************************************/
void TaskDestroy(task_ty* task_to_destroy)
{
    free(task_to_destroy);
}

/******************************************************************************
 *                              TaskRun
 * ***************************************************************************/

status_ty TaskRun(task_ty* task_to_run)
{
    return (task_to_run->op_func(task_to_run->param));
}

/******************************************************************************
 *                              TaskGetTimeToRun
 * ***************************************************************************/
time_t TaskGetTimeToRun(task_ty* wanted_task)
{
    return (wanted_task->time_to_run);
}

/******************************************************************************
 *                              TaskUpdateNextTimeToRun
 * ***************************************************************************/
void TaskUpdateNextTimeToRun(task_ty* task)
{
    task->time_to_run = time(NULL) + task->interval_in_sec;
}

/******************************************************************************
 *                              TaskGetUID
 * ***************************************************************************/
uid_ty TaskGetUID(task_ty* task)
{
    return (task->task_uid);
}
