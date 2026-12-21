/**
*   @file    llist.h
*   @version 1.0.0
*
*   @brief   AUTOSAR IPC module implementation.
*   @details Low Level Driver implementation.
*
*   @addtogroup IPC_DRIVER
*   @{
*/
/*==================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : IPC
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
==================================================================================================*/
/*==================================================================================================
==================================================================================================*/

#ifndef LLIST_H_
#define LLIST_H_
#ifdef __cplusplus
extern "C"{
#endif

#include <stdint.h>

struct llist
{
    void *data;
    uint32_t attr;
    struct llist *next;
    struct llist *prev;
};

#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

extern void add_to_list(struct llist **head, struct llist *node);
extern void remove_from_list(struct llist **head, struct llist *node);

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif


#endif /* LLIST_H_ */
