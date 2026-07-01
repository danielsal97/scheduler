

/******************************************************************************
*   Author:     Daniel Salame 
*   date:       05/10/2025
*   Reviewer:   Cyrine 
*
* Description: 
*   This file implements one single CPU core Scheduler, which provides
*   functionallity for creating, managing and run scheduler tasks.
*   supports create, destroy, run, stop, is_empty, clear, size
*   and clear of scheduler process. 
*
* Notes:
*   - Undefined behavior when shceduler is NULL.
*
*******************************************************************************/

#include <assert.h>     /* assert               */
#include <stdlib.h>     /* malloc, free, size_t */
#include <unistd.h>     /* sleep                */
#include "time.h"       /* time                 */
#include "heap_pq.h"         /* PQ                   */
#include "task.h"       /* Task                 */

#include "scheduler.h"

/*-------------------------Abstraction----------------------------------------*/

static pq_ty* DSCreate(sched_ty* scheduler);
static void DSDestroy(sched_ty* scheduler);
static int DSInsert(sched_ty* scheduler, void* data);
static void* DSRemove(sched_ty* scheduler);
static void DSClear(sched_ty* scheduler);
static task_ty* DSErase(sched_ty* scheduler, uid_ty uid_to_remove);
static size_t DSSize(const sched_ty* scheduler);
static int DSIsEmpty(const sched_ty* scheduler);

/*-------------------------SchedulerCreate Helpers----------------------------*/

static void InitScheduler(sched_ty* scheduler);

/*-------------------------SchedRun Helpers-----------------------------------*/

static void SetCurrentTaskAsNULL(sched_ty* scheduler);
static void SchedStart(sched_ty* scheduler);
static void SchedUpdateCurrent(sched_ty* scheduler, task_ty* task);
static void WaitForTask(task_ty* task);
static int ExecuteTask(sched_ty* scheduler, task_ty* task);
static void Repeat(sched_ty* scheduler, task_ty* task);

/*-------------------------SchedRemoveTask Helpers----------------------------*/

static int RemoveCurrentTask(sched_ty* scheduler, uid_ty uid_to_remove);
static int RemoveTask(task_ty* task, uid_ty uid_to_remove);


/*-------------------------Utilis---------------------------------------------*/

static int IsMatch(void* a, void* b);
static int TimeCmp(void* data1, void* data2);


    struct scheduler
{
    pq_ty* sched_pq;
    int to_stop;
    task_ty* current_task; /*Null not in run time*/
    int remove_current; /* Flag indicating self-removal; prevents re-entry into the scheduler */
};


enum program_status
{
    SUCCESS = 0,
    FAIL = 1
};

enum function_status 
{
    FAILURE = -1,
    REPEAT = 0,
    NOT_REPEAT = 1,
    STOPPED = 2
};

enum bool_state 
{
    FALSE = 0,
    TRUE = 1
};

enum remove_status 
{
    NOT_FOUND = 0,
    FOUND = 1
};



/******************************************************************************
 *                              SchedulerCreate
 *****************************************************************************/
sched_ty* SchedulerCreate(void)
{
    sched_ty* scheduler = (sched_ty*)malloc(sizeof(*scheduler));
    
    if(NULL == scheduler)
    {
        return (NULL);
    }
    
    if (NULL == DSCreate(scheduler))
    {
        free(scheduler);

        return (NULL);
    }

    InitScheduler(scheduler);

    return (scheduler);
}

/*------------------------------InitScheduler--------------------------------*/
static void InitScheduler(sched_ty* scheduler)
{
    scheduler->to_stop = FALSE;
    scheduler->current_task = NULL;
    scheduler->remove_current = FALSE;
}


/******************************************************************************
 *                              SchedulerDestroy
 *****************************************************************************/
void SchedDestroy(sched_ty* scheduler)
{
    assert(NULL != scheduler);

    DSClear(scheduler); 
    DSDestroy(scheduler);
    
    free(scheduler);
    scheduler = NULL;
}


/******************************************************************************
 *                              SchedAddTask
 *****************************************************************************/
uid_ty SchedAddTask(sched_ty* scheduler, 
                    int (*sched_task_op_ty)(void*),
                    void *param, size_t interval_in_sec)
{
    task_ty* new_task = NULL;
    
    assert(NULL != scheduler);
    assert(NULL != sched_task_op_ty);

    new_task = TaskCreate(sched_task_op_ty,param, interval_in_sec);
    
    if(NULL == new_task)
    {
        return (UIDBadUID);
    }
    
    if(FAILURE == DSInsert(scheduler, new_task))
    {
        TaskDestroy(new_task);
        
        new_task =  NULL;
        
        return (UIDBadUID);
    }

    return (new_task->task_uid);
}


/******************************************************************************
 *                              SchedRun
 *****************************************************************************/
int  SchedRun(sched_ty* scheduler)
{
    int task_status = SUCCESS;
    
    assert(NULL != scheduler);
    
    SchedStart(scheduler);
    
    while (FALSE == scheduler->to_stop)
    {
        task_ty* task = DSRemove(scheduler);
        
        if (NULL == task)
        {
            return (FAILURE);
        }
        
        SchedUpdateCurrent(scheduler, task);        
        
        WaitForTask(task);
        
        task_status =  ExecuteTask(scheduler ,task);

        if (FAILURE == task_status)
        {
            SetCurrentTaskAsNULL(scheduler);

            return (FAILURE);
        }
    }
    
    SetCurrentTaskAsNULL(scheduler);

    return (STOPPED);
}
/*------------------------------SetCurrentTaskAsNULL---------------------------*/
static void SetCurrentTaskAsNULL(sched_ty* scheduler)
{

    scheduler->current_task = NULL;
}
/*------------------------------SchedStart------------------------------------*/
static void SchedStart(sched_ty* scheduler)
{
    assert(NULL != scheduler);

    scheduler->to_stop = FALSE;
}

/*------------------------------SchedUpdateCurrent----------------------------*/
static void SchedUpdateCurrent(sched_ty* scheduler, task_ty* task)
{
    assert(NULL != scheduler);
    
    scheduler->current_task = task;
}

/*------------------------------WaitForTask-----------------------------------*/

static void WaitForTask(task_ty* task)
{
    time_t period_time = 0;
     
    assert(NULL != task);
    
    period_time = TaskGetTimeToRun(task) - time(NULL);
    
    if(period_time > 0)
    {
        while(sleep(period_time))
        {};
    }
}

/*------------------------------ExecuteTask-----------------------------------*/
static int ExecuteTask(sched_ty* scheduler, task_ty* task)
{
    int action = REPEAT;
        
    assert(NULL != scheduler);
    assert(NULL != task);
    
    action = TaskRun(task);

    if (REPEAT == action && FALSE == scheduler->remove_current)
    {
        Repeat(scheduler, task);
       
        return (REPEAT); 
    }
       
    TaskDestroy(task);

    return (action);
}

/*------------------------------Repeat----------------------------------------*/
static void Repeat(sched_ty* scheduler, task_ty* task)
{
    assert(NULL != scheduler);
    assert(NULL != task);
    
    TaskUpdateNextTimeToRun(task);
          
    DSInsert(scheduler, task);         
}


/******************************************************************************
 *                              SchedStop
 *****************************************************************************/
void SchedStop(sched_ty* scheduler)
{
    assert(NULL != scheduler);

    scheduler->to_stop = TRUE;
}


/******************************************************************************
 *                              SchedRemoveTask
 *****************************************************************************/
int SchedRemoveTask(sched_ty* scheduler, uid_ty uid_to_remove)
{
    task_ty* task = NULL;
    
    assert(NULL != scheduler); 
  
    if (RemoveCurrentTask(scheduler, uid_to_remove))
    { 
        return (FOUND);
    }

    task = DSErase(scheduler, uid_to_remove);

    if (RemoveTask(task, uid_to_remove))
    {
        return (FOUND);
    }

    return (NOT_FOUND);
}

/*------------------------------RemoveCurrentTask-----------------------------*/
static int RemoveCurrentTask(sched_ty* scheduler, uid_ty uid_to_remove)
{
    task_ty* task = NULL;

    assert(NULL != scheduler);
    
    task = scheduler->current_task;

    if(task && IsMatch(task, &uid_to_remove))
    {
        scheduler->remove_current = TRUE;

        return (TRUE);
    }
    return (FALSE);
}

/*------------------------------RemoveTask------------------------------------*/
static int RemoveTask(task_ty* task, uid_ty uid_to_remove)
{
    assert(NULL != task);

    if (NULL != task && UIDIsSame(task->task_uid, uid_to_remove))
    {
        TaskDestroy(task);

        return (TRUE);
    }

    return (FALSE);
}


/******************************************************************************
 *                              SchedSize
 *****************************************************************************/
size_t SchedSize(const sched_ty* scheduler)
{
    size_t is_running_task = 0;

    assert(NULL != scheduler);
    
    is_running_task = (NULL != scheduler->current_task) ? 1 : 0;
    
    return DSSize(scheduler) + is_running_task;
}


/******************************************************************************
 *                              SchedIsEmpty
 *****************************************************************************/
int SchedIsEmpty(const sched_ty* scheduler)
{
    assert(NULL != scheduler);

    return DSIsEmpty(scheduler) && NULL == scheduler->current_task;
}


/******************************************************************************
 *                              SchedClear
 *****************************************************************************/
void SchedClear(sched_ty* scheduler)
{
    assert(NULL != scheduler);

    DSClear(scheduler);
}



/*#############################################################################
 *                              Abstaction
 *###########################################################################*/

/*------------------------------DSCreate-------------------------------------*/
static pq_ty* DSCreate(sched_ty* scheduler)
{
    scheduler->sched_pq = PQCreate(TimeCmp);
    
    if(NULL == scheduler->sched_pq)
    {
        return (NULL);
    }
    
    return (scheduler->sched_pq); 
}

/*------------------------------DSClear---------------------------------------*/

static void DSClear(sched_ty* scheduler)
{
    assert(NULL != scheduler);
   
    while(!DSIsEmpty(scheduler))
    {
        TaskDestroy(DSRemove(scheduler));
    }
}

/*------------------------------DSRemove--------------------------------------*/
static void* DSRemove(sched_ty* scheduler)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);
    
    if (DSIsEmpty(scheduler))
    {
            return (NULL);
    }

    return (PQDequeue(scheduler->sched_pq));
}

/*------------------------------DSDestroy-------------------------------------*/

static void DSDestroy(sched_ty* scheduler)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);

    PQDestroy(scheduler->sched_pq);
    scheduler->sched_pq = NULL;
}

/*------------------------------DSInsert--------------------------------------*/
static int DSInsert(sched_ty* scheduler, void* data)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);
    
    return (PQEnqueue(scheduler->sched_pq, data));
}

/*------------------------------DSErase---------------------------------------*/
static task_ty* DSErase(sched_ty* scheduler, uid_ty uid_to_remove)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);
    
    return ((task_ty*)PQErase(scheduler->sched_pq, IsMatch, &uid_to_remove));
}

/*------------------------------DSSize----------------------------------------*/

static size_t DSSize(const sched_ty* scheduler)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);

    return (PQSize(scheduler->sched_pq));
}

/*------------------------------DSIsEmpty-------------------------------------*/

static int DSIsEmpty(const sched_ty* scheduler)
{
    assert(NULL != scheduler);
    assert(NULL != scheduler->sched_pq);

    return (PQIsEmpty(scheduler->sched_pq));
}

/*##############################################################################
 *                              Utils
 *############################################################################*/

/*------------------------------IsMatch---------------------------------------*/

static int IsMatch(void* a, void* b)
{
    assert(NULL != a);
    assert(NULL != b);

    return (UIDIsSame(((task_ty*)a)->task_uid, *(uid_ty*)b));
}


/*------------------------------TimeCmp---------------------------------------*/

static int TimeCmp(void* data1, void* data2)
{
    task_ty* a = (task_ty*)data1;
    task_ty* b = (task_ty*)data2;

    return (a->time_to_run - b->time_to_run);
}
