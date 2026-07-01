#include "test_utils.h"
#include "scheduler.h"
#include "task.h"
#include "heap_pq.h"
#include <unistd.h>
struct scheduler
{
    pq_ty* sched_pq;
    int to_stop;
    task_ty* current_task; /*Null not in run time*/
    int remove_current; /* Flag indicating self-removal; prevents re-entry into the scheduler */
};
static void TestCreateDestroy();
static void TestAdd();
static void TestRemove();
static void TestClear();
static void TestSelfRemove();
static void TestRemoveFromTask();
static void TestRun();
static void TestRun1();
static void TestRun2();
static void TestRun3();
static void TestFail();

int IntCmp(void* data1, void* data2)
{
    int a = *(int*)data1;
    int b = *(int*)data2;

    return (a - b);
}
int PrintInt(void* params)
{
    int* p = (int*)params;
    assert((int)(p[0]) == (int)(p[1]));
    return 1;
}
int main()
{

 
   RUN_TEST(TestCreateDestroy);
    RUN_TEST(TestAdd);
    RUN_TEST(TestRemove);
    RUN_TEST(TestClear);
    RUN_TEST(TestFail);
    RUN_TEST(TestSelfRemove);
    RUN_TEST(TestRemoveFromTask);
    RUN_TEST(TestRun);
    RUN_TEST(TestRun1);
    RUN_TEST(TestRun3);
    RUN_TEST(TestRun2);

  
    TEST_SUMMARY();

    return 0;
}


static void TestCreateDestroy()
{
    sched_ty* s = SchedulerCreate();
    ASSERT_TRUE(s != NULL);
    SchedDestroy(s);
}

static void TestAdd()
{
    sched_ty* s = SchedulerCreate();
    int a[] ={5,6};
    ASSERT_TRUE(1 == SchedIsEmpty(s));
    SchedAddTask(s, PrintInt, &a, 2);
    ASSERT_TRUE(1 == SchedSize(s));
    SchedDestroy(s);

}

static void TestRemove()
{
    sched_ty* s = SchedulerCreate();
    uid_ty t;
    int a[] ={5,6};
    int b[] ={5,6};
    ASSERT_TRUE(0 == SchedSize(s) );
    t = SchedAddTask(s, PrintInt, b, 2);
    ASSERT_TRUE(1 == SchedSize(s) );
    SchedRemoveTask(s,t);
    ASSERT_TRUE(0 == SchedSize(s) );
    t= SchedAddTask(s, PrintInt, &a, 2);
    ASSERT_TRUE(1 == SchedSize(s) );
    SchedRemoveTask(s,t);
    
    ASSERT_TRUE(0 == SchedSize(s) );
    SchedDestroy(s);
}


static void TestClear()
{
    
    sched_ty* s = SchedulerCreate();
    int a[] ={5,6};
    int b[] ={5,6};

    ASSERT_TRUE(0 == SchedSize(s) );
    SchedAddTask(s, PrintInt, &b, 2);
    SchedAddTask(s, PrintInt, &a, 2);
    ASSERT_TRUE(2 == SchedSize(s) );
    SchedClear(s);
    ASSERT_TRUE(0 == SchedSize(s) );
    SchedDestroy(s);
}

int PrintChar(void* c)
{
    puts(c);
    return 0;
}

    
int PrintCharF(void* c)
{
    puts(c);
    return -1;
}

int PrintChar1(void* c)
{
    puts(c);
    return 1;

}
struct 
{
    uid_ty tasks[13];
    sched_ty* s;
}tk;
int PrintCharD(void* c)
{
    static int i = 0;
    puts(c);
    SchedRemoveTask(tk.s, tk.tasks[i+6]);
    ++i;
    return 1;
}
int PrintCharD1(void* c)
{
    static int i = 0;
    puts(c);
    SchedRemoveTask(tk.s, tk.tasks[i]);
    ++i;
    return 0;
}

int PrintCharD2(void* c)
{
    static int i = 0;
    puts(c);
    SchedRemoveTask(tk.s, tk.tasks[i]);
    ++i;
    return 1;
}

int Stop(void* c)
{
    SchedStop((sched_ty*)c);
    return 0;
}

int Stop1(void* c)
{
    SchedStop((sched_ty*)c);
    return 1;
}
static void TestFail()
{
    sched_ty* s = SchedulerCreate();
    SchedAddTask(s, PrintCharF, "h", 1);
    SchedAddTask(s, PrintCharF, "e", 2);
    SchedAddTask(s, PrintCharF, "l", 3);
    SchedAddTask(s, PrintCharF, "l", 4);
    SchedAddTask(s, PrintCharF, "o", 5);
    SchedAddTask(s, PrintCharF, " ", 6);
    SchedAddTask(s, PrintCharF, "w", 7);
    SchedAddTask(s, PrintCharF, "o", 8);
    SchedAddTask(s, PrintCharF, "r", 9);
    SchedAddTask(s, PrintCharF, "l", 10);
    SchedAddTask(s, PrintCharF, "d", 11);
    SchedAddTask(s, PrintCharF, "!", 12);
    SchedAddTask(s, Stop1, s, 13);
    ASSERT_TRUE(13 == SchedSize(s) );
    SchedRun(s);

    ASSERT_TRUE(12 == SchedSize(s) );
    SchedDestroy(s);
}

static void TestSelfRemove()
{   
    sched_ty* s  = SchedulerCreate();
    tk.s = s;
    tk.tasks[0] =   SchedAddTask(s, PrintCharD1, "h", 1);
    tk.tasks[1] =   SchedAddTask(s, PrintCharD1, "e", 2);
    tk.tasks[2] =   SchedAddTask(s, PrintCharD1, "l", 3);
    tk.tasks[3] =   SchedAddTask(s, PrintCharD1, "l", 4);
    tk.tasks[4] =   SchedAddTask(s, PrintCharD1, "o", 5);
    tk.tasks[5] =   SchedAddTask(s, PrintCharD1, " ", 6);
    tk.tasks[6] =   SchedAddTask(s, PrintCharD1, "w", 7);
    tk.tasks[7] =   SchedAddTask(s, PrintCharD1, "o", 8);
    tk.tasks[8] =   SchedAddTask(s, PrintCharD1, "r", 9);
    tk.tasks[9] =   SchedAddTask(s, PrintCharD1, "l", 10);
    tk.tasks[10] =  SchedAddTask(s, PrintCharD1, "d", 11);
    tk.tasks[11] =  SchedAddTask(s, PrintCharD1, "!", 12);
    
    SchedRun(s);
    SchedDestroy(s);

}

static void TestRemoveFromTask()
{   
    sched_ty* s  = SchedulerCreate();
    tk.s = s;
    tk.tasks[0] =   SchedAddTask(s, PrintCharD, "h", 1);
    tk.tasks[1] =   SchedAddTask(s, PrintCharD, "e", 2);
    tk.tasks[2] =   SchedAddTask(s, PrintCharD, "l", 3);
    tk.tasks[3] =   SchedAddTask(s, PrintCharD, "l", 4);
    tk.tasks[4] =   SchedAddTask(s, PrintCharD, "o", 5);
    tk.tasks[5] =   SchedAddTask(s, PrintCharD, " ", 6);
    tk.tasks[6] =   SchedAddTask(s, PrintCharD, "w", 7);
    tk.tasks[7] =   SchedAddTask(s, PrintCharD, "o", 8);
    tk.tasks[8] =   SchedAddTask(s, PrintCharD, "r", 9);
    tk.tasks[9] =   SchedAddTask(s, PrintCharD, "l", 10);
    tk.tasks[10] =  SchedAddTask(s, PrintCharD, "d", 11);
    tk.tasks[11] =  SchedAddTask(s, PrintCharD, "!", 12);

    SchedRun(s);
    SchedDestroy(s);
}


static void TestRun()
{
    sched_ty* s = SchedulerCreate();
    SchedAddTask(s, PrintChar, "h", 1);
    SchedAddTask(s, PrintChar, "e", 2);
    SchedAddTask(s, PrintChar, "l", 3);
    SchedAddTask(s, PrintChar, "l", 4);
    SchedAddTask(s, PrintChar, "o", 5);
    SchedAddTask(s, PrintChar, " ", 6);
    SchedAddTask(s, PrintChar, "w", 7);
    SchedAddTask(s, PrintChar, "o", 8);
    SchedAddTask(s, PrintChar, "r", 9);
    SchedAddTask(s, PrintChar, "l", 10);
    SchedAddTask(s, PrintChar, "d", 11);
    SchedAddTask(s, PrintChar, "!", 12);
    SchedAddTask(s, Stop1, s, 13);

    ASSERT_TRUE(13 == SchedSize(s) );
    SchedRun(s);
    puts("stopped for 2 sec");

    ASSERT_TRUE(12 == SchedSize(s) );
    SchedDestroy(s);
}

static void TestRun1()
{
    sched_ty* s = SchedulerCreate();
    SchedAddTask(s, PrintChar, "h", 1);
    SchedAddTask(s, PrintChar, "e", 2);
    SchedAddTask(s, PrintChar, "l", 3);
    SchedAddTask(s, PrintChar, "l", 4);
    SchedAddTask(s, PrintChar, "o", 5);
    SchedAddTask(s, PrintChar, " ", 6);
    SchedAddTask(s, PrintChar, "w", 7);
    SchedAddTask(s, PrintChar, "o", 8);
    SchedAddTask(s, PrintChar, "r", 9);
    SchedAddTask(s, PrintChar, "l", 10);
    SchedAddTask(s, PrintChar, "d", 11);
    SchedAddTask(s, PrintChar, "!", 12);
    SchedAddTask(s, Stop, s, 13);
    ASSERT_TRUE(13 == SchedSize(s) );
    SchedRun(s);
    puts("stopped for 2 sec");

    ASSERT_TRUE(13 == SchedSize(s) );
    SchedDestroy(s);
}


static void TestRun2()
{
    sched_ty* s = SchedulerCreate();
    SchedAddTask(s, PrintChar1, "h", 1);
    SchedAddTask(s, PrintChar1, "e", 2);
    SchedAddTask(s, PrintChar1, "l", 3);
    SchedAddTask(s, PrintChar1, "l", 4);
    SchedAddTask(s, PrintChar1, "o", 5);
    SchedAddTask(s, PrintChar1, " ", 6);
    SchedAddTask(s, PrintChar1, "w", 7);
    SchedAddTask(s, PrintChar1, "o", 8);
    SchedAddTask(s, PrintChar1, "r", 9);
    SchedAddTask(s, PrintChar1, "l", 10);
    SchedAddTask(s, PrintChar1, "d", 11);
    SchedAddTask(s, PrintChar1, "!", 12);
    SchedAddTask(s, Stop, s, 13);
    ASSERT_TRUE(13 == SchedSize(s) );
    SchedRun(s);
    ASSERT_TRUE(1 == SchedSize(s) );
    SchedDestroy(s);
}
static void TestRun3()
{
    sched_ty* s = SchedulerCreate();
    SchedAddTask(s, PrintChar1, "h", 1);
    SchedAddTask(s, PrintChar1, "e", 2);
    SchedAddTask(s, PrintChar1, "l", 3);
    SchedAddTask(s, PrintChar1, "l", 4);
    SchedAddTask(s, PrintChar1, "o", 5);
    SchedAddTask(s, PrintChar1, " ", 6);
    SchedAddTask(s, PrintChar1, "w", 7);
    SchedAddTask(s, PrintChar1, "o", 8);
    SchedAddTask(s, PrintChar1, "r", 9);
    SchedAddTask(s, PrintChar1, "l", 10);
    SchedAddTask(s, PrintChar1, "d", 11);
    SchedAddTask(s, PrintChar1, "!", 12);
    SchedAddTask(s, Stop1, s, 13);
    ASSERT_TRUE(13 == SchedSize(s) );
    SchedRun(s);
    ASSERT_TRUE(0 == SchedSize(s) );
    SchedDestroy(s);
}
