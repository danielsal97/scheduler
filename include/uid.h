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
#ifndef __ILRD_UID_H__
#define __ILRD_UID_H__

#include <sys/types.h> /* pid_t */
#include <time.h> /* time_t */




/* Struct implantation may changed in the future. */
typedef struct uid 
{
    pid_t pid;
    time_t timestamp;
    size_t cnt;

    unsigned char ip[14]; /* The first not null var from getifaddrs() */
} uid_ty;

/*
 *  Bad Unique Identifier.
 */
extern const uid_ty UIDBadUID;

/*
 *  Description: Create new UID.
 *
 *  Return:
 *      On Success: New UID.
 *      On Failure: UIDBadUID
 */

uid_ty UIDCreate(void);

/*
 *  Description:
 *  This function check whether <uid1> is the same uid.
 */
int UIDIsSame(uid_ty uid1, uid_ty uid2);
#endif /* end __ILRD_UID_H__i */
