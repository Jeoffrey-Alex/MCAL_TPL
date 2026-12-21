/**
*   @file    McalLib.c
*   @implements McalLib.c_Artifact
*   @version 1.0.0
*
*   @brief   Mcal library.
*   @details Provides basic Api services for mcal module driver.
*   @{
*/
/*=================================================================================================
*   Project              : AUTOSAR 4.4 MCAL
*   Platform             : M57
*   Peripheral           : none
*   Dependencies         : none
*
*
*   (c) Copyright (c) 2019-2024 Axera Semiconductor, Inc.
*       Copyright 2019-2024 AXERA.
*   All Rights Reserved.
=================================================================================================*/
#include "Compiler.h"
#include "Platform_Types.h"
#ifdef __cplusplus
extern "C"{
#endif
/*=================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
=================================================================================================*/
/* Inclusion of Gpio Register structure header file */

#include "McalLib.h"
#include "StdRegMacros.h"
#include "Reg_eSys.h"
#if (MCAL_PRINTF == UART_PRINTF)
#include "Uart.h"
#endif

#if (MCAL_IPC_LOG_PRINT == STD_ON)
#include "Logtty.h"
#endif

/*******************************************************************************
**                      Private Object Like Macro Definitions                 **
*******************************************************************************/
#define DELAY_DUMMY_CNT_1US         (100U)
#define DELAY_DUMMY_CNT_1MS         (100000U)
#define DELAY_DUMMY_CNT_1S          (100000000U)

#define DELAY_TMR32_EN_ADDR         (DELAY_TMR32_BASE + 0x14U)
#define DELAY_TMR32_INT_EN_ADDR     (DELAY_TMR32_BASE + 0x20U)
#define DELAY_TMR32_CNT_ADDR        (DELAY_TMR32_BASE + 0x0U)
#define DELAY_TMR32_CFG_VAL_ADDR    (DELAY_TMR32_BASE + 0x4U)
#define DELAY_TMR32_CFG_UPDATE_ADDR (DELAY_TMR32_BASE + 0x10U)

#define ADDR_128K                   (0x20000U)
#define REMAP_REGION_MAX            (4U)

//PRQA S 4603 EOF
//PRQA S 4600,4601,5140 ++
#define va_list __builtin_va_list
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_end(ap) __builtin_va_end(ap)
#define va_copy(to, from) __builtin_va_copy(to, from)
#define va_arg(to, type) __builtin_va_arg(to, type)

#define get_num_va_args(_args, _lcount)				\
	(((_lcount) > 1)  ? va_arg(_args, long long int) :	\
	(((_lcount) == 1) ? va_arg(_args, long int) :		\
			    va_arg(_args, int)))

#define get_unum_va_args(_args, _lcount)				\
	(((_lcount) > 1)  ? va_arg(_args, unsigned long long int) :	\
	(((_lcount) == 1) ? va_arg(_args, unsigned long int) :		\
			    va_arg(_args, unsigned int)))
//PRQA S 4600,4601,5140 --

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
typedef struct
{
	uint64 phy_addr;
	uint32 virt_addr;
	uint32 remap_size;
}RemapCfgType;

typedef struct
{
	RemapCfgType remap_cfg_core0[REMAP_REGION_MAX];
	RemapCfgType remap_cfg_core1[REMAP_REGION_MAX];
}RemapCfgMngType;

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#define MCALLIB_START_SEC_VAR_NO_INIT_32
#include "McalLib_MemMap.h"

#if (MCAL_CURRENT_TIME_API == STD_ON)
static volatile uint32 OverFlwCnt = 0;
#endif

#if defined(SAFETY_DEBUG)
boot_params_rcore_t* const pBootParams = (boot_params_rcore_t*)(AXERA_OCM_BASEADDR + 0x40000UL);
#else
boot_params_rcore_t* const pBootParams = (boot_params_rcore_t*)(AXERA_OCM_BASEADDR + 0x20000UL);
#endif

#define MCALLIB_STOP_SEC_VAR_NO_INIT_32
#include "McalLib_MemMap.h"

/*=================================================================================================
*                                       LOCAL FUNCTIONS
=================================================================================================*/

#define MCALLIB_START_SEC_CODE
#include "McalLib_MemMap.h"

/**
* @brief          Whether the timer32 can be used for delay.
* @details        If the timer32 is turned on and  interrupt disabled, which can be used to delay.
*
*
* @return 0        Timer32 invalid
*         1        Timer32 valid
*
* @implements
*
* @api
*/
static inline uint8 Mcal_IsTmr32Valid (void)
{
    /* Tmr32 enable */
    if((REG_READ32(DELAY_TMR32_EN_ADDR) & BIT0) == BIT0)
    {
        return 1U;
    }
    else
    {
        return 0U;
    }
}


/*=================================================================================================
*                                       GLOBAL FUNCTIONS
=================================================================================================*/

/**
* @brief          Delay function.
* @details        This function provides a microsecond delay Api.
*
* @param[in]      Us   Delay time in microseconds.
*
* @return                     NONE
* @api
*/
NO_OPT_FUNC
void Mcal_DelayUs(uint32 Us)
{
    uint32 DelayCnt = 0, DummyCnt = 0;

    if(Mcal_IsTmr32Valid() != 0U)
    {
        uint32 StartTick = 0, DeltaTick = 0, DelayTick = 0;

        StartTick = REG_READ32(DELAY_TMR32_CNT_ADDR);
        DelayTick = Us*(TMR32_CLK_FREQ/1000000U);
        do
        {
            DeltaTick = REG_READ32(DELAY_TMR32_CNT_ADDR) - StartTick + 1U;
        }while (DeltaTick < DelayTick);
    }
    else
    {
        for(DelayCnt = Us; DelayCnt > 0U; DelayCnt--)
        {
            DummyCnt = DELAY_DUMMY_CNT_1US;
            while((DummyCnt--) != 0U);
        }
    }
}
END_NO_OPT

/**
* @brief          Delay function.
* @details        This function provides a millisecond delay Api.
*
* @param[in]      Us   Delay time in milliseconds.
*
* @return                     NONE
* @api
*/
NO_OPT_FUNC
void Mcal_DelayMs(uint32 Ms)
{
    uint32 DelayCnt = 0, DummyCnt = 0;

    if(Mcal_IsTmr32Valid() != 0U)
    {
        uint32 StartTick = 0, DeltaTick = 0, DelayTick = 0;

        StartTick = REG_READ32(DELAY_TMR32_CNT_ADDR);
        DelayTick = Ms*(TMR32_CLK_FREQ/1000U);
        do
        {
            DeltaTick = REG_READ32(DELAY_TMR32_CNT_ADDR) - StartTick + 1U;
        }while (DeltaTick < DelayTick);
    }
    else
    {
        for(DelayCnt = Ms; DelayCnt > 0U; DelayCnt--)
        {
            DummyCnt = DELAY_DUMMY_CNT_1MS;
            while((DummyCnt--) != 0U);
        }
    }
}
END_NO_OPT

/**
* @brief          Delay function.
* @details        This function provides a second delay Api.
*
* @param[in]      Us   Delay time in seconds.
*
* @return                     NONE
* @api
*/
NO_OPT_FUNC
void Mcal_DelayS(uint32 S)
{
    uint32 DelayCnt = 0, DummyCnt = 0;

    if(Mcal_IsTmr32Valid() != 0U)
    {
        uint32 StartTick = 0, DeltaTick = 0, DelayTick = 0;

        StartTick = REG_READ32(DELAY_TMR32_CNT_ADDR);
        DelayTick = S*(TMR32_CLK_FREQ);
        do
        {
            DeltaTick = REG_READ32(DELAY_TMR32_CNT_ADDR) - StartTick + 1U;
        }while (DeltaTick < DelayTick);
    }
    else
    {
        for(DelayCnt = S; DelayCnt > 0U; DelayCnt--)
        {
            DummyCnt = DELAY_DUMMY_CNT_1S;
            while((DummyCnt--) != 0U);
        }
    }
}
END_NO_OPT

#if (MCAL_CURRENT_TIME_API == STD_ON)
/**
* @brief          get corrent time.
* @details        This function provides a corrent time Api.The function relies on timer interrupts
*
* @param[in]      time_unit   unit of time.
*
* @return                     time value
* @api
*/
uint64 Mcal_GetCurrTime(TimeUintType time_unit)
{
	uint32 Div = 0;
    uint64 OverFlowTemp = 0;
    uint64 RetTime = 0;
    uint64 CountValue = 0;

    if(Mcal_IsTmr32Valid() != 0U)
    {
        switch (time_unit)
        {
        case TIME_USEC:
            Div = TMR32_CLK_FREQ/1000000U;
            break;
        case TIME_MSEC:
            Div = TMR32_CLK_FREQ/1000U;
            break;
        case TIME_SEC:
            Div = TMR32_CLK_FREQ;
            break;
        default:
            Div = 1U;
            break;
        }

        ASM_KEYWORD("dsb sy" ::: "memory");
        ASM_KEYWORD("isb"    ::: "memory");
        do {
            OverFlowTemp = (uint64)(*(volatile uint32 *)&OverFlwCnt);
            CountValue = (uint64)REG_READ32(DELAY_TMR32_CNT_ADDR);
            ASM_KEYWORD("dsb sy" ::: "memory");
            ASM_KEYWORD("isb"    ::: "memory");
        } while ((OverFlowTemp != (uint64)(*(volatile uint32 *)&OverFlwCnt)) || (CountValue < 5U));

        CountValue |= (OverFlowTemp << 32U);
        RetTime = CountValue / Div;
    }
	return RetTime;
}

/**
* @brief          Delay timer overflow callback function.
* @details        The dalay timer needs to set the overflow interrupt, and this function is called in the interrupt handler function.
*
* @param[in]      void.
*
* @return         void
* @api
*/
void Mcal_DelayTimerOverFlw_Cbk(void)
{
    OverFlwCnt++;
    /* Set Configure Value to 0xffffffff */
    REG_WRITE32(DELAY_TMR32_CFG_VAL_ADDR, 0xFFFFFFFFUL);
    /* Updata configure value */
    REG_BIT_SET32(DELAY_TMR32_CFG_UPDATE_ADDR, BIT0);
    ASM_KEYWORD("dsb sy" ::: "memory");
    ASM_KEYWORD("isb"    ::: "memory");
}

#endif

#if (MCAL_PRINTF == UART_PRINTF)
static inline void IsThrEmpty( uint32 timeout)
{
	uint32 TimeOutCnt = timeout;
    uint32 RegSta;

    do
    {
        RegSta = REG_READ32(UART0_LSR_ADDR32()) & LSR_THRE_MASK_U32;
        TimeOutCnt--;
    } while ((RegSta == 0U) && (TimeOutCnt != 0U));
}

static inline void Uart_Putc(const char ch)
{
	if(ch == '\n') {
		IsThrEmpty(UART_PUT_TIMEOUT);
        REG_WRITE32(UART0_THR_ADDR32(), (uint32)'\r');
	}
	IsThrEmpty(UART_PUT_TIMEOUT);
	REG_WRITE32(UART0_THR_ADDR32(), (uint32)ch);
}
#endif

#if ((MCAL_PRINTF == UART_PRINTF) || (MCAL_IPC_LOG_PRINT == STD_ON))
static inline void output_char(char c)
{
#if (MCAL_PRINTF == UART_PRINTF)
    if(Uart_IsIpAvailable() == 1u)
    {
        Uart_Putc(c);
    }
#endif

#if (MCAL_IPC_LOG_PRINT == STD_ON)
    (void)IpcLogByteInput((uint8)c);
#endif

}

static inline int string_print(const char *str)
{
	int count = 0;

	if (str == NULL_PTR)
    {
		return -1;
	}

	for ( ; *str != '\0'; str++)
    {
		(void)output_char(*str);
		count++;
	}

	return count;
}

//PRQA S 1337,1840,1842,2003,3310,2023,2024,2983,4441,5140 ++
static inline int unsigned_num_print(unsigned long long int unum, unsigned int radix, char padc, int padn)
{
    /* Just need enough space to store 64 bit decimal integer */
    char num_buf[20];
    int i = 0, count = 0;
    unsigned long long rem;

    do {
        rem = unum % radix;
        if (rem < 0xa)
            num_buf[i] = '0' + rem;
        else
            num_buf[i] = 'a' + (rem - 0xa);
        i++;
        unum /= radix;
    } while (unum > 0U);

    if (padn > 0) {
        while (i < padn)
        {
            (void)output_char(padc);
            count++;
            padn--;
        }
    }

    while (--i >= 0)
    {
        (void)output_char(num_buf[i]);
        count++;
    }

    return count;
}

/*******************************************************************
 * Reduced format print for Trusted firmware.
 * The following type specifiers are supported by this print
 * %x - hexadecimal format
 * %s - string format
 * %d or %i - signed decimal format
 * %u - unsigned decimal format
 * %p - pointer format
 *
 * The following length specifiers are supported by this print
 * %l - long int (64-bit on AArch64)
 * %ll - long long int (64-bit on AArch64)
 * %z - uint32 sized integer formats (64 bit on AArch64)
 *
 * The following padding specifiers are supported by this print
 * %0NN - Left-pad the number with 0s (NN is a decimal number)
 *
 * The print exits on all other formats specifiers other than valid
 * combinations of the above specifiers.
 *******************************************************************/
static inline int Mcal_vprintf(const char *fmt, va_list args)
{
    int l_count;
    long long int num;
    unsigned long long int unum;
    char *str;
    char padc = '\0'; /* Padding character */
    int padn; /* Number of characters to pad */
    int count = 0; /* Number of printed characters */

    while (*fmt != '\0')
    {
        l_count = 0;
        padn = 0;

        if (*fmt == '%')
        {
            fmt++;
            /* Check the format specifier */
loop:
            switch (*fmt) {
            case 'i': /* Fall through to next one */
            case 'd':
                num = get_num_va_args(args, l_count);
                if (num < 0) {
                    (void)output_char('-');
                    unum = (unsigned long long int)-num;
                    padn--;
                } else
                    unum = (unsigned long long int)num;

                count += unsigned_num_print(unum, 10,
                                padc, padn);
                break;
            case 's':
                str = va_arg(args, char *);
                count += string_print(str);
                break;
            case 'p':
                unum = (uint32)va_arg(args, void *);
                if (unum > 0U)
                {
                    count += string_print("0x");
                    padn -= 2;
                }

                count += unsigned_num_print(unum, 16,
                                padc, padn);
                break;
            case 'x':
                unum = get_unum_va_args(args, l_count);
                count += unsigned_num_print(unum, 16,
                                padc, padn);
                break;
            case 'z':
                //if (sizeof(uint32) == 8U)
                //    l_count = 2;
                fmt++;
                goto loop;
            case 'l':
                l_count++;
                fmt++;
                goto loop;
            case 'u':
                unum = get_unum_va_args(args, l_count);
                count += unsigned_num_print(unum, 10,
                                padc, padn);
                break;
            case '0':
                padc = '0';
                padn = 0;
                fmt++;

                for (;;)
                {
                    char ch = *fmt;
                    if ((ch < '0') || (ch > '9')) {
                        goto loop;
                    }
                    padn = (padn * 10) + (ch - '0');
                    fmt++;
                }
            default:
                /* Exit on any other format specifier */
                return -1;
            }
            fmt++;
            continue;
        }
        (void)output_char(*fmt);
        fmt++;
        count++;
    }

    return count;
}
#endif

/**
 * @brief          MCAL printf function.
 * @details        This function provides a simplified printf-like functionality.
 *                 It supports printing integers and strings based on the format string.
 *                 The format string uses '%' followed by 'd' for integers and 's' for strings.
 *
 * @param[in]      fmt   Format string specifying the output format.
 * @param[in]      ...   Variable number of arguments corresponding to the format specifiers.
 *
 * @return         count Number of printed characters
 * @api
 */
int Mcal_Printf (const char *fmt, ...)
{

    int count = 0;
#if ((MCAL_PRINTF == UART_PRINTF) || (MCAL_IPC_LOG_PRINT == STD_ON))
	va_list va;

	va_start(va, fmt);
	count = Mcal_vprintf(fmt, va);
	va_end(va);
#endif
	return count;
}
//PRQA S 1337,1840,1842,2003,3310,2023,2024,2983,4441,5140 --

void ax_memcpy(void *dest, const void *src, uint32 count)
{
	unsigned long *dl = (unsigned long *)dest;
    const unsigned long *sl = (const unsigned long *)src;
	char *d8;
    const char *s8;

	if (src == dest)
		return ;

	/* while all data is aligned (common case), copy a word at a time */
	if ( (((uint32)dest | (uint32)src) & (sizeof(*dl) - 1U)) == 0U) {
		while (count >= sizeof(*dl)) {
			*dl++ = *sl++;
			count -= sizeof(*dl);
		}
	}
	/* copy the reset one byte at a time */
	d8 = (char *)dl;
	s8 = (const char *)sl;
	while ((count--) != 0U)
		*d8++ = *s8++;
}

void ax_memset(void *start, uint8 value, uint32 len)
{
	unsigned long *sl = (unsigned long *) start;
	char *s8;

	unsigned long cl = 0;
	unsigned int i;

    unsigned char uc = (unsigned char)value;

	/* do it one word at a time (32 bits or 64 bits) while possible */
	if ( ((uint32)start & (sizeof(*sl) - 1U)) == 0UL)
    {
		for (i = 0U; i < sizeof(*sl); i++)
        {
			cl <<= 8;
			cl |= uc;
		}
		while (len >= sizeof(*sl))
        {
			*sl++ = cl;
			len -= sizeof(*sl);
		}
	}
	/* fill 8 bits at a time */
	s8 = (char *)sl;
	while ((len--) > 0U)
		*s8++ = (char)uc;
}

int ax_memcmp(const void * cs,const void * ct,uint32 count)
{
	const unsigned char *su1 = (const unsigned char *)cs;
    const unsigned char *su2 = (const unsigned char *)ct;
	int res = 0;

	for(; 0U < count; ++su1, ++su2, count--) //PRQA S 2463
		if ((res = (int)*su1 - (int)*su2) != 0)
			break;
	return res;
}

/**
 *  @brief Get the Current R5F core's ID
 *  return Current R5F core's ID (Core_ID_0 or Core_ID_1)
 */
CoreIDType Mcal_GetCoreID(void)
{
    uint32 regVal = 0;

    regVal = armR5ReadMpidrReg();
    return (CoreIDType)(regVal & 0xffU);
}

int ffs64(uint64 x)
{
    int result;
    if (x == 0ULL) {
        return 0;
    }
    uint32 lo = (uint32)x;
    uint32 hi = (uint32)(x >> 32);

    if (lo != 0U) {
        __asm__("rbit %0, %1\n\t"
                "clz %0, %0"
                : "=r" (result)
                : "r" (lo));
        return result + 1;
    } else {
        __asm__("rbit %0, %1\n\t"
                "clz %0, %0"
                : "=r" (result)
                : "r" (hi));
        return result + 33;
    }
}

int ffs32(uint32 x)
{
    int result;
    if (x == 0U) {
        return 0;
    }

    __asm__("rbit %0, %1\n\t"
            "clz %0, %0"
            : "=r" (result)
            : "r" (x));

    return result + 1;
}

int fls64(uint64 x)
{
    int result;
    if (x == 0ULL) {
        return 0;
    }
    uint32 hi = (uint32)(x >> 32);
    uint32 lo = (uint32)x;

    if (hi != 0U) {
        __asm__("clz %0, %1" : "=r" (result) : "r" (hi));
        return 32 - result + 32;
    } else {
        __asm__("clz %0, %1" : "=r" (result) : "r" (lo));
        return 32 - result;
    }
}

int fls32(uint32 x)
{
    int result;
    if (x == 0U) {
        return 0;
    }

    __asm__("clz %0, %1" : "=r" (result) : "r" (x));

    return 32 - result;
}

#ifdef _LINARO_C_M57_
/**
 * @brief memcpy - Copy one area of memory to another
 * @dest: Where to copy to
 * @src: Where to copy from
 * @count: The size of the area.
 */
 __attribute__((optimize("O2"))) void * memcpy(void *dest, const void *src, uint32 count)
{
	unsigned long *dl = (unsigned long *)dest;
    const unsigned long *sl = (const unsigned long *)src;
	char *d8;
    const char *s8;

	if (src == dest)
		return dest;

	/* while all data is aligned (common case), copy a word at a time */
	if ( (((uint32)dest | (uint32)src) & (sizeof(*dl) - 1U)) == 0U) {
		while (count >= sizeof(*dl)) {
			*dl++ = *sl++;
			count -= sizeof(*dl);
		}
	}
	/* copy the reset one byte at a time */
	d8 = (char *)dl;
	s8 = (const char *)sl;
	while ((count--) != 0U)
		*d8++ = *s8++;

	return dest;
}

/**
 * @brief memset - Fill a region of memory with the given value
 * @s: Pointer to the start of the area.
 * @c: The byte to fill the area with
 * @count: The size of the area.
 *
 * Do not use memset() to access IO space, use memset_io() instead.
 */
void * memset(void * s,int c,uint32 count)
{
	unsigned long *sl = (unsigned long *) s;
	char *s8;

	unsigned long cl = 0;
	unsigned int i;

    unsigned char uc = (unsigned char)c;

	/* do it one word at a time (32 bits or 64 bits) while possible */
	if ( ((uint32)s & (sizeof(*sl) - 1U)) == 0UL)
    {
		for (i = 0U; i < sizeof(*sl); i++)
        {
			cl <<= 8;
			cl |= uc;
		}
		while (count >= sizeof(*sl))
        {
			*sl++ = cl;
			count -= sizeof(*sl);
		}
	}
	/* fill 8 bits at a time */
	s8 = (char *)sl;
	while ((count--) > 0U)
		*s8++ = (char)uc;

	return s;
}

/**
 * @brief strcpy - Copy a %NUL terminated string
 * @dest: Where to copy the string to
 * @src: Where to copy the string from
 */
char * strcpy(char * dest,const char *src)
{
	char *tmp = dest;

	while ((*dest++ = *src++) != '\0')
		/* nothing */;
	return tmp;
}

/**
 * @brief strncpy - Copy a length-limited, %NUL-terminated string
 * @dest: Where to copy the string to
 * @src: Where to copy the string from
 * @count: The maximum number of bytes to copy
 *
 * Note that unlike userspace strncpy, this does not %NUL-pad the buffer.
 * However, the result is not %NUL-terminated if the source exceeds
 * @count bytes.
 */
char * strncpy(char * dest,const char *src,uint32 count)
{
	char *tmp = dest;

	while (count > 0U)
    {
        if ((*dest = *src) == '\0')
        {
            break;
        }
        dest++;
        src++;
        count--;
    }

	return tmp;
}

/**
 * @brief strcmp - Compare two strings
 * @cs: One string
 * @ct: Another string
 */
int strcmp(const char * cs,const char * ct)
{
    unsigned char c1, c2;
    int res;

    do
    {
        c1 = (unsigned char)*cs++;
        c2 = (unsigned char)*ct++;
        res = (int)(c1 - c2);
    } while (res == 0 && c1 != 0U);

    return res;
}

/**
 * @brief strncmp - Compare two length-limited strings
 * @cs: One string
 * @ct: Another string
 * @count: The maximum number of bytes to compare
 */
int strncmp(const char * cs,const char * ct,uint32 count)
{
    int res = 0;
    while (count > 0UL) {
        res = (int)(*cs - *ct);
        if (res != 0 || *cs == '\0')
        {
            break;
        }
        cs++;
        ct++;
        count--;
    }
    return res;
}
#endif

int raise(void)
{
	return 0;
}

/**
* @brief          Convert the virtual address to the physical address
* @details        Convert the virtual address accessed by the cpu to the physical address accessed by the peripheral.
*
* @param[in]      VirtAddr   virtual address
*
* @return                    physical address
* @api
*/
uint64 Mcal_Virt2PhyAddr(uint32 VirtAddr)
{
    RemapCfgType * remap_regn_cfg = NULL_PTR;
    uint64 PhyAddr = VirtAddr;
	uint8 i = 0;
    RemapCfgMngType* pRemapCfgMng = (RemapCfgMngType*)(pBootParams->remap_config); //PRQA S 0660,0662

    if(VirtAddr < ADDR_128K) /* TCM */
    {
        if(Core_ID_0 == Mcal_GetCoreID())
        {
            PhyAddr = (uint64)(VirtAddr + AXERA_MCU0_SLV_BASEADDR);
        }
        else
        {
            PhyAddr = (uint64)(VirtAddr + AXERA_MCU1_SLV_BASEADDR);
        }
    }
    else
    {
        if((VirtAddr >= 0x40000000UL) && (VirtAddr < 0xffff0000UL)) /* DDR */
        {
            if(Core_ID_0 == Mcal_GetCoreID())
            {
                remap_regn_cfg = &(pRemapCfgMng->remap_cfg_core0[0]);
            }
            else
            {
                remap_regn_cfg = &(pRemapCfgMng->remap_cfg_core1[0]);
            }

            for(i = 0; i< REMAP_REGION_MAX; i++)
            {
                if(0U != remap_regn_cfg[i].remap_size)
                {
                    if((VirtAddr >= remap_regn_cfg[i].virt_addr) && (VirtAddr < (remap_regn_cfg[i].virt_addr + remap_regn_cfg[i].remap_size)))
                    {
                        PhyAddr = remap_regn_cfg[i].phy_addr + (VirtAddr - (uint64)remap_regn_cfg[i].virt_addr);
                        break;
                    }
                }
		    }
	    }
    }

    return PhyAddr;
}

/**
* @brief          Convert the physical address to the virtual address
* @details        Convert the physical address accessed by the peripheral to the virtual address accessed by the cpu.
*
* @param[in]      PhyAddr   physical address
*
* @return                   virtual address
* @api
*/
uint32 Mcal_Phy2VirtAddr(uint64 PhyAddr)
{
    uint32 VirtAddr = (uint32)PhyAddr;
    RemapCfgType * remap_regn_cfg = NULL_PTR;
    uint8 i = 0;
    RemapCfgMngType* pRemapCfgMng = (RemapCfgMngType*)(pBootParams->remap_config); //PRQA S 0660,0662

    if( (PhyAddr >= AXERA_MCU0_SLV_BASEADDR) && (PhyAddr < (ADDR_128K + AXERA_MCU0_SLV_BASEADDR)) ) /* Core0 TCM */
    {
        VirtAddr = (uint32)(PhyAddr - AXERA_MCU0_SLV_BASEADDR);
    }
    else if( (PhyAddr >= AXERA_MCU1_SLV_BASEADDR) && (PhyAddr < (ADDR_128K + AXERA_MCU1_SLV_BASEADDR)) )  /* Core1 TCM */
    {
        VirtAddr = (uint32)(PhyAddr - AXERA_MCU1_SLV_BASEADDR);
    }
    else
    {
        if(Core_ID_0 == Mcal_GetCoreID())
        {
            remap_regn_cfg = &(pRemapCfgMng->remap_cfg_core0[0]);
        }
        else
        {
            remap_regn_cfg = &(pRemapCfgMng->remap_cfg_core1[0]);
        }

        for(i = 0; i< REMAP_REGION_MAX; i++)
        {
			if(0U != remap_regn_cfg[i].remap_size)
            {
				if((PhyAddr >= remap_regn_cfg[i].phy_addr) && (PhyAddr < (remap_regn_cfg[i].phy_addr + remap_regn_cfg[i].remap_size))) /* DDR */
                {
					VirtAddr = (uint32)(remap_regn_cfg[i].virt_addr + (PhyAddr - remap_regn_cfg[i].phy_addr));
					break;
				}
			}
		}

    }

    return VirtAddr;
}

/**
* @brief          Check whether the device boot AB manage has been marked as boot success.
*
* @param[in]      void

* @return         TRUE   The device boot AB manage is marked as boot success.
*                 FALSE  The device boot AB manage is not marked as boot success.
*/
boolean is_device_boot_ab_mark_success(void)
{
	if((REG_READ32(DEVICE_AB_MARK_SUCCESS_NOTIFY_REG_ADDR) & DEVICE_AB_MARK_SUCCESS_NOTIFY_REG_MASK) == DEVICE_AB_MARK_SUCCESS) {
		return TRUE;
	} else {
		return FALSE;
	}
}

#define MCALLIB_STOP_SEC_CODE
#include "McalLib_MemMap.h"

#ifdef __cplusplus
}
#endif
