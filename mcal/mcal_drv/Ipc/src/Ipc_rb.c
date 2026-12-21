//PRQA S 0292, 0816,3344,3103,4404,4116,4558,1863,1822 EOF
/**
*   @file    Ipc_rb.c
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
#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "SchM_Ipc.h"
#include "Ipc_rb.h"
#include "McalLib.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"

static int advance_pointer(IpcCircleBuffer* rb)
{
    int ret = 0;
    if (rb->full) {
        rb->tail = (rb->tail + 1) % rb->capacity;
        ret = -1;
    }

    rb->head = (rb->head + 1) % rb->capacity;
    rb->full = (rb->head == rb->tail);
    return ret;
}

static void retreat_pointer(IpcCircleBuffer* rb)
{
    rb->full = FALSE;
    rb->tail = (rb->tail + 1) % rb->capacity;
}
#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#define IPC_START_SEC_CODE
#include "Ipc_MemMap.h"
/*================================================================================================*/
/**
* @brief          clear ringbuffer
* @details        Use this api to clear ringbuffer
*
* @param[in]      rb: the pointer of ringbuffer
*
* @retval         void
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
void circular_buf_clear(IpcCircleBuffer* rb){
    rb->full = FALSE;
    rb->head = 0;
    rb->tail = 0;
}

/*================================================================================================*/
/**
* @brief          check ringbuffer is full state
* @details        Use this api to get ringbuffer full state
*
* @param[in]      rb: the pointer of ringbuffer
*
* @retval         boolean(true ort false)
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
boolean circular_buf_full(IpcCircleBuffer* rb)
{
    return rb->full;
}

/*================================================================================================*/
/**
* @brief          get ringbuffer's capacity
* @details        Use this api to get ringbuffer's capacity
*
* @param[in]      rb: the pointer of ringbuffer
*
* @retval         void
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
sint32 circular_buf_capacity(IpcCircleBuffer* rb)
{
    return rb->capacity;
}

/*================================================================================================*/
/**
* @brief          check ringbuffer empty state
* @details        Use this api to check ringbuffer's empty state
*
* @param[in]      rb: the pointer of ringbuffer
*
* @retval         boolean (true or false)
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
boolean circular_buf_empty(IpcCircleBuffer* rb)
{
    return (!rb->full && (rb->head == rb->tail));
}

/*================================================================================================*/
/**
* @brief          ringbuffer initial function
* @details        Use this api to initial a ringbuffer
*
* @param[in]      rb: the pointer of ringbuffer
* @param[in]      buffer: the pointer of ringbuffer
* @param[in]      buffer_size: the pointer of ringbuffer
*
* @retval         return zero present success, nonzero is failure
* @pre            none
* @post           none
*
* @implements
* @api
*
*/
sint32 ipc_circular_buf_init(IpcCircleBuffer* rb, sint8* buffer, sint32 buffer_size)
{
    sint32 element_size = 0;
    if (NULL == rb) {
        return -1;
    }
    element_size = (sint32)sizeof(IpcRbElement);

    if((buffer_size % element_size) != 0){
        return -2;
    }

    rb->capacity = buffer_size / element_size;
    rb->buffer = (IpcRbElement*)buffer;

    return 0;
}
/*================================================================================================*/
/**
* @brief          get ringbuffer current size
* @details        Use this api to get a ringbuffer's used size
*
* @param[in]      rb: the pointer of ringbuffer
* @param[in]      buffer: the pointer of ringbuffer
* @param[in]      buffer_size: the pointer of ringbuffer
*
* @retval         return rinbuffer's used size, nonzero present failure
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
sint32 ipc_circular_buf_size(IpcCircleBuffer* rb)
{
    sint32 size;

    if (NULL == rb) {
        return -1;
    }
    size = rb->capacity;

    if(FALSE == rb->full)
    {
        if(rb->head >= rb->tail)
        {
            size = (rb->head - rb->tail);
        }
        else
        {
            size = (rb->capacity + rb->head - rb->tail);
        }
    }

    return size;
}
/*================================================================================================*/
/**
* @brief          write data to ringbuffer
* @details        this function write data to a ringbuffer
*
* @param[in]      rb: the pointer of ringbuffer
* @param[in]      data: input to ringbuffer's data pointer
* @param[in]      data_length: data's length, this length shouldn't be large than rpmsg's payload size(RL_BUFFER_PAYLOAD_SIZE)
*
* @retval         return size of write to ringbuffer, -1 present input data is overlap
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
sint32 ipc_circular_buf_put(IpcCircleBuffer* rb, char* data, sint32 data_length)
{
    int ret = 0;
    IpcRbElement* write_buffer;
    sint32 write_len = 0;
    write_len = data_length;
    if (data_length > (sint32)RL_BUFFER_PAYLOAD_SIZE) {
        write_len = (sint32)RL_BUFFER_PAYLOAD_SIZE;
    }
    write_buffer = rb->buffer + rb->head;
    write_buffer->length = (uint32)write_len;
    (void)memcpy(write_buffer->DataBuffer, data, (uint32)write_len);

    ret = advance_pointer(rb);
    if (ret < 0) {
        /* data is overlap */
        write_len = -1;
    }
    return write_len;
}
/*================================================================================================*/
/**
* @brief          read msg from ringbuffer
* @details        read data from a ringbuffer
*
* @param[in]      rb: the pointer of ringbuffer
* @param[in]      data: output from ringbuffer's data pointer
* @param[in]      data_length: read data buffer's length
*
* @retval         return rinbuffer's read size, -1 present data buffer's len is not enough
* @pre            use api (ipc_circular_buf_init) to initial ringbuffer pointer
* @post           none
*
* @implements
* @api
*
*/
sint32 ipc_circular_buf_get(IpcCircleBuffer* rb, char * data, sint32 len)
{
    sint32 store_len = 0;
    IpcRbElement* element;

    if (FALSE == circular_buf_empty(rb)) {
        element = (IpcRbElement*)(rb->buffer + rb->tail);
        store_len = (sint32)element->length;
        if(element->length > len){
            return -1;
        }
        (void)memcpy(data, element->DataBuffer, (uint32)store_len);

        retreat_pointer(rb);
    }

    return store_len;
}

#define IPC_STOP_SEC_CODE
#include "Ipc_MemMap.h"

#ifdef __cplusplus
}
#endif
