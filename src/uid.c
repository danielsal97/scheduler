/******************************************************************************
*
*  Author:   Daniel Salame
*  Date:     29/09/2025
*  Reviewer: Cyrine Salame 
*
*  Descrption:
*	This source build UID.
*
*  Unique Identifier Assignment.
*
******************************************************************************/

#include <bits/types/sig_atomic_t.h>
#include <sys/types.h> /* pid_t                       */
#include <time.h>      /* time(), time_t              */
#include <string.h>    /* memcpy(), memcmp()          */
#include <ifaddrs.h>   /* getifaddrs(), freeifaddrs() */
#include <unistd.h>    /* getpid() */
#include <pthread.h>
#include "uid.h"
 
volatile static sig_atomic_t counter = 0;


const uid_ty UIDBadUID = {-1, -1, 0, ""};

enum status
{
    FAIL    = -1,
    SUCCESS =  0
}; 


static int GetIp(unsigned char* ip);

uid_ty UIDCreate(void)
{
    uid_ty uid;
    

    uid.pid = getpid();
    uid.timestamp = time(NULL);
    if (FAIL == GetIp(uid.ip))
    {
        return (UIDBadUID);

    }

    uid.cnt = __atomic_fetch_add(&counter, 1, __ATOMIC_SEQ_CST);

    
    return (uid);
 }

int UIDIsSame(uid_ty uid1, uid_ty uid2)
{
return (uid1.pid == uid2.pid && uid1.timestamp == uid2.timestamp
&& strcmp((char*)uid1.ip, (char*)uid2.ip) == 0 && uid1.cnt == uid2.cnt);
}

static int GetIp(unsigned char* ip)
{
    struct ifaddrs *ifap, *ifa;

    if (FAIL == getifaddrs (&ifap))
    {
        return (FAIL);
    }
    
    for (ifa = ifap; ifa; ifa = ifa->ifa_next) 
    {
        if (ifa->ifa_addr && AF_INET == ifa->ifa_addr->sa_family) 
        {
            memcpy(ip, ifa->ifa_addr->sa_data, 14);
        }
    }
    
    freeifaddrs(ifap);
    
    return (SUCCESS);
}


