/*!
 * @file M57_FCU.h
 * @version 1.0
 * @date 2024-06-12
 * @brief Peripheral Access Layer for M57_FCU
 *
 * This file contains register definitions and macros for easy access to their
 * bit fields.
 *
 * This file assumes LITTLE endian system.
 */

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section [global]
* Violates MISRA 2012 Advisory Rule 2.3, local typedef not referenced
* The SoC header defines typedef for all modules.
*
* @section [global]
* Violates MISRA 2012 Advisory Rule 2.5, local macro not referenced
* The SoC header defines macros for all modules and registers.
*
* @section [global]
* Violates MISRA 2012 Advisory Directive 4.9, Function-like macro
* These are generated macros used for accessing the bit-fields from registers.
*
* @section [global]
* Violates MISRA 2012 Required Rule 5.1, identifier clash
* The supported compilers use more than 31 significant characters for identifiers.
*
* @section [global]
* Violates MISRA 2012 Required Rule 5.2, identifier clash
* The supported compilers use more than 31 significant characters for identifiers.
*
* @section [global]
* Violates MISRA 2012 Required Rule 5.4, identifier clash
* The supported compilers use more than 31 significant characters for identifiers.
*
* @section [global]
* Violates MISRA 2012 Required Rule 5.5, identifier clash
* The supported compilers use more than 31 significant characters for identifiers.
*
* @section [global]
* Violates MISRA 2012 Required Rule 21.1, defined macro '__I' is reserved to the compiler
* This type qualifier is needed to ensure correct I/O access and addressing.
*/

/* Prevention from multiple including the same memory map */
#if !defined(M57_FCU_H_)  /* Check if memory map has not been already included */
#define M57_FCU_H_

#define ABORT_FOSU_EN_OFFSET 8
#define ABORT_FCU_EN_OFFSET 9

// Register : sw_data0

#define SW_DATA0__ADDR      0x0
#define SW_DATA0__RSTVAL    0x0
#define SW_DATA0__ALL1      0xFFFFFFFF
#define SW_DATA0__ALL0      0x0
#define SW_DATA0__ALL5A     0x5A5A5A5A
#define SW_DATA0__ALLA5     0xA5A5A5A5

// Field in register : sw_data0

#define SW_DATA0__SW_DATA0__POS      0
#define SW_DATA0__SW_DATA0__LEN      32
#define SW_DATA0__SW_DATA0__MASK     0xFFFFFFFF
#define SW_DATA0__SW_DATA0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA0__SW_DATA0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA0__SW_DATA0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data0_set

#define SW_DATA0_SET__ADDR      0x4
#define SW_DATA0_SET__RSTVAL    0x0
#define SW_DATA0_SET__ALL1      0x0
#define SW_DATA0_SET__ALL0      0x0
#define SW_DATA0_SET__ALL5A     0x0
#define SW_DATA0_SET__ALLA5     0x0

// Field in register : sw_data0_set

#define SW_DATA0_SET__SW_DATA0_SET__POS      0
#define SW_DATA0_SET__SW_DATA0_SET__LEN      32
#define SW_DATA0_SET__SW_DATA0_SET__MASK     0xFFFFFFFF
#define SW_DATA0_SET__SW_DATA0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA0_SET__SW_DATA0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA0_SET__SW_DATA0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data0_clr

#define SW_DATA0_CLR__ADDR      0x8
#define SW_DATA0_CLR__RSTVAL    0x0
#define SW_DATA0_CLR__ALL1      0x0
#define SW_DATA0_CLR__ALL0      0x0
#define SW_DATA0_CLR__ALL5A     0x0
#define SW_DATA0_CLR__ALLA5     0x0

// Field in register : sw_data0_clr

#define SW_DATA0_CLR__SW_DATA0_CLR__POS      0
#define SW_DATA0_CLR__SW_DATA0_CLR__LEN      32
#define SW_DATA0_CLR__SW_DATA0_CLR__MASK     0xFFFFFFFF
#define SW_DATA0_CLR__SW_DATA0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA0_CLR__SW_DATA0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA0_CLR__SW_DATA0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data1

#define SW_DATA1__ADDR      0xC
#define SW_DATA1__RSTVAL    0x0
#define SW_DATA1__ALL1      0xFFFFFFFF
#define SW_DATA1__ALL0      0x0
#define SW_DATA1__ALL5A     0x5A5A5A5A
#define SW_DATA1__ALLA5     0xA5A5A5A5

// Field in register : sw_data1

#define SW_DATA1__SW_DATA1__POS      0
#define SW_DATA1__SW_DATA1__LEN      32
#define SW_DATA1__SW_DATA1__MASK     0xFFFFFFFF
#define SW_DATA1__SW_DATA1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA1__SW_DATA1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA1__SW_DATA1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data1_set

#define SW_DATA1_SET__ADDR      0x10
#define SW_DATA1_SET__RSTVAL    0x0
#define SW_DATA1_SET__ALL1      0x0
#define SW_DATA1_SET__ALL0      0x0
#define SW_DATA1_SET__ALL5A     0x0
#define SW_DATA1_SET__ALLA5     0x0

// Field in register : sw_data1_set

#define SW_DATA1_SET__SW_DATA1_SET__POS      0
#define SW_DATA1_SET__SW_DATA1_SET__LEN      32
#define SW_DATA1_SET__SW_DATA1_SET__MASK     0xFFFFFFFF
#define SW_DATA1_SET__SW_DATA1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA1_SET__SW_DATA1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA1_SET__SW_DATA1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data1_clr

#define SW_DATA1_CLR__ADDR      0x14
#define SW_DATA1_CLR__RSTVAL    0x0
#define SW_DATA1_CLR__ALL1      0x0
#define SW_DATA1_CLR__ALL0      0x0
#define SW_DATA1_CLR__ALL5A     0x0
#define SW_DATA1_CLR__ALLA5     0x0

// Field in register : sw_data1_clr

#define SW_DATA1_CLR__SW_DATA1_CLR__POS      0
#define SW_DATA1_CLR__SW_DATA1_CLR__LEN      32
#define SW_DATA1_CLR__SW_DATA1_CLR__MASK     0xFFFFFFFF
#define SW_DATA1_CLR__SW_DATA1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA1_CLR__SW_DATA1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA1_CLR__SW_DATA1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data2

#define SW_DATA2__ADDR      0x18
#define SW_DATA2__RSTVAL    0x0
#define SW_DATA2__ALL1      0xFFFFFFFF
#define SW_DATA2__ALL0      0x0
#define SW_DATA2__ALL5A     0x5A5A5A5A
#define SW_DATA2__ALLA5     0xA5A5A5A5

// Field in register : sw_data2

#define SW_DATA2__SW_DATA2__POS      0
#define SW_DATA2__SW_DATA2__LEN      32
#define SW_DATA2__SW_DATA2__MASK     0xFFFFFFFF
#define SW_DATA2__SW_DATA2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA2__SW_DATA2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA2__SW_DATA2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data2_set

#define SW_DATA2_SET__ADDR      0x1C
#define SW_DATA2_SET__RSTVAL    0x0
#define SW_DATA2_SET__ALL1      0x0
#define SW_DATA2_SET__ALL0      0x0
#define SW_DATA2_SET__ALL5A     0x0
#define SW_DATA2_SET__ALLA5     0x0

// Field in register : sw_data2_set

#define SW_DATA2_SET__SW_DATA2_SET__POS      0
#define SW_DATA2_SET__SW_DATA2_SET__LEN      32
#define SW_DATA2_SET__SW_DATA2_SET__MASK     0xFFFFFFFF
#define SW_DATA2_SET__SW_DATA2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA2_SET__SW_DATA2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA2_SET__SW_DATA2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data2_clr

#define SW_DATA2_CLR__ADDR      0x20
#define SW_DATA2_CLR__RSTVAL    0x0
#define SW_DATA2_CLR__ALL1      0x0
#define SW_DATA2_CLR__ALL0      0x0
#define SW_DATA2_CLR__ALL5A     0x0
#define SW_DATA2_CLR__ALLA5     0x0

// Field in register : sw_data2_clr

#define SW_DATA2_CLR__SW_DATA2_CLR__POS      0
#define SW_DATA2_CLR__SW_DATA2_CLR__LEN      32
#define SW_DATA2_CLR__SW_DATA2_CLR__MASK     0xFFFFFFFF
#define SW_DATA2_CLR__SW_DATA2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA2_CLR__SW_DATA2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA2_CLR__SW_DATA2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data3

#define SW_DATA3__ADDR      0x24
#define SW_DATA3__RSTVAL    0x0
#define SW_DATA3__ALL1      0xFFFFFFFF
#define SW_DATA3__ALL0      0x0
#define SW_DATA3__ALL5A     0x5A5A5A5A
#define SW_DATA3__ALLA5     0xA5A5A5A5

// Field in register : sw_data3

#define SW_DATA3__SW_DATA3__POS      0
#define SW_DATA3__SW_DATA3__LEN      32
#define SW_DATA3__SW_DATA3__MASK     0xFFFFFFFF
#define SW_DATA3__SW_DATA3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA3__SW_DATA3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA3__SW_DATA3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data3_set

#define SW_DATA3_SET__ADDR      0x28
#define SW_DATA3_SET__RSTVAL    0x0
#define SW_DATA3_SET__ALL1      0x0
#define SW_DATA3_SET__ALL0      0x0
#define SW_DATA3_SET__ALL5A     0x0
#define SW_DATA3_SET__ALLA5     0x0

// Field in register : sw_data3_set

#define SW_DATA3_SET__SW_DATA3_SET__POS      0
#define SW_DATA3_SET__SW_DATA3_SET__LEN      32
#define SW_DATA3_SET__SW_DATA3_SET__MASK     0xFFFFFFFF
#define SW_DATA3_SET__SW_DATA3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA3_SET__SW_DATA3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA3_SET__SW_DATA3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data3_clr

#define SW_DATA3_CLR__ADDR      0x2C
#define SW_DATA3_CLR__RSTVAL    0x0
#define SW_DATA3_CLR__ALL1      0x0
#define SW_DATA3_CLR__ALL0      0x0
#define SW_DATA3_CLR__ALL5A     0x0
#define SW_DATA3_CLR__ALLA5     0x0

// Field in register : sw_data3_clr

#define SW_DATA3_CLR__SW_DATA3_CLR__POS      0
#define SW_DATA3_CLR__SW_DATA3_CLR__LEN      32
#define SW_DATA3_CLR__SW_DATA3_CLR__MASK     0xFFFFFFFF
#define SW_DATA3_CLR__SW_DATA3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA3_CLR__SW_DATA3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA3_CLR__SW_DATA3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data4

#define SW_DATA4__ADDR      0x30
#define SW_DATA4__RSTVAL    0x0
#define SW_DATA4__ALL1      0xFFFFFFFF
#define SW_DATA4__ALL0      0x0
#define SW_DATA4__ALL5A     0x5A5A5A5A
#define SW_DATA4__ALLA5     0xA5A5A5A5

// Field in register : sw_data4

#define SW_DATA4__SW_DATA4__POS      0
#define SW_DATA4__SW_DATA4__LEN      32
#define SW_DATA4__SW_DATA4__MASK     0xFFFFFFFF
#define SW_DATA4__SW_DATA4__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA4__SW_DATA4__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA4__SW_DATA4__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data4_set

#define SW_DATA4_SET__ADDR      0x34
#define SW_DATA4_SET__RSTVAL    0x0
#define SW_DATA4_SET__ALL1      0x0
#define SW_DATA4_SET__ALL0      0x0
#define SW_DATA4_SET__ALL5A     0x0
#define SW_DATA4_SET__ALLA5     0x0

// Field in register : sw_data4_set

#define SW_DATA4_SET__SW_DATA4_SET__POS      0
#define SW_DATA4_SET__SW_DATA4_SET__LEN      32
#define SW_DATA4_SET__SW_DATA4_SET__MASK     0xFFFFFFFF
#define SW_DATA4_SET__SW_DATA4_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA4_SET__SW_DATA4_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA4_SET__SW_DATA4_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data4_clr

#define SW_DATA4_CLR__ADDR      0x38
#define SW_DATA4_CLR__RSTVAL    0x0
#define SW_DATA4_CLR__ALL1      0x0
#define SW_DATA4_CLR__ALL0      0x0
#define SW_DATA4_CLR__ALL5A     0x0
#define SW_DATA4_CLR__ALLA5     0x0

// Field in register : sw_data4_clr

#define SW_DATA4_CLR__SW_DATA4_CLR__POS      0
#define SW_DATA4_CLR__SW_DATA4_CLR__LEN      32
#define SW_DATA4_CLR__SW_DATA4_CLR__MASK     0xFFFFFFFF
#define SW_DATA4_CLR__SW_DATA4_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA4_CLR__SW_DATA4_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA4_CLR__SW_DATA4_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data5

#define SW_DATA5__ADDR      0x3C
#define SW_DATA5__RSTVAL    0x0
#define SW_DATA5__ALL1      0xFFFFFFFF
#define SW_DATA5__ALL0      0x0
#define SW_DATA5__ALL5A     0x5A5A5A5A
#define SW_DATA5__ALLA5     0xA5A5A5A5

// Field in register : sw_data5

#define SW_DATA5__SW_DATA5__POS      0
#define SW_DATA5__SW_DATA5__LEN      32
#define SW_DATA5__SW_DATA5__MASK     0xFFFFFFFF
#define SW_DATA5__SW_DATA5__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA5__SW_DATA5__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA5__SW_DATA5__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data5_set

#define SW_DATA5_SET__ADDR      0x40
#define SW_DATA5_SET__RSTVAL    0x0
#define SW_DATA5_SET__ALL1      0x0
#define SW_DATA5_SET__ALL0      0x0
#define SW_DATA5_SET__ALL5A     0x0
#define SW_DATA5_SET__ALLA5     0x0

// Field in register : sw_data5_set

#define SW_DATA5_SET__SW_DATA5_SET__POS      0
#define SW_DATA5_SET__SW_DATA5_SET__LEN      32
#define SW_DATA5_SET__SW_DATA5_SET__MASK     0xFFFFFFFF
#define SW_DATA5_SET__SW_DATA5_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA5_SET__SW_DATA5_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA5_SET__SW_DATA5_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data5_clr

#define SW_DATA5_CLR__ADDR      0x44
#define SW_DATA5_CLR__RSTVAL    0x0
#define SW_DATA5_CLR__ALL1      0x0
#define SW_DATA5_CLR__ALL0      0x0
#define SW_DATA5_CLR__ALL5A     0x0
#define SW_DATA5_CLR__ALLA5     0x0

// Field in register : sw_data5_clr

#define SW_DATA5_CLR__SW_DATA5_CLR__POS      0
#define SW_DATA5_CLR__SW_DATA5_CLR__LEN      32
#define SW_DATA5_CLR__SW_DATA5_CLR__MASK     0xFFFFFFFF
#define SW_DATA5_CLR__SW_DATA5_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA5_CLR__SW_DATA5_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA5_CLR__SW_DATA5_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data6

#define SW_DATA6__ADDR      0x48
#define SW_DATA6__RSTVAL    0x0
#define SW_DATA6__ALL1      0xFFFFFFFF
#define SW_DATA6__ALL0      0x0
#define SW_DATA6__ALL5A     0x5A5A5A5A
#define SW_DATA6__ALLA5     0xA5A5A5A5

// Field in register : sw_data6

#define SW_DATA6__SW_DATA6__POS      0
#define SW_DATA6__SW_DATA6__LEN      32
#define SW_DATA6__SW_DATA6__MASK     0xFFFFFFFF
#define SW_DATA6__SW_DATA6__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA6__SW_DATA6__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA6__SW_DATA6__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data6_set

#define SW_DATA6_SET__ADDR      0x4C
#define SW_DATA6_SET__RSTVAL    0x0
#define SW_DATA6_SET__ALL1      0x0
#define SW_DATA6_SET__ALL0      0x0
#define SW_DATA6_SET__ALL5A     0x0
#define SW_DATA6_SET__ALLA5     0x0

// Field in register : sw_data6_set

#define SW_DATA6_SET__SW_DATA6_SET__POS      0
#define SW_DATA6_SET__SW_DATA6_SET__LEN      32
#define SW_DATA6_SET__SW_DATA6_SET__MASK     0xFFFFFFFF
#define SW_DATA6_SET__SW_DATA6_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA6_SET__SW_DATA6_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA6_SET__SW_DATA6_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data6_clr

#define SW_DATA6_CLR__ADDR      0x50
#define SW_DATA6_CLR__RSTVAL    0x0
#define SW_DATA6_CLR__ALL1      0x0
#define SW_DATA6_CLR__ALL0      0x0
#define SW_DATA6_CLR__ALL5A     0x0
#define SW_DATA6_CLR__ALLA5     0x0

// Field in register : sw_data6_clr

#define SW_DATA6_CLR__SW_DATA6_CLR__POS      0
#define SW_DATA6_CLR__SW_DATA6_CLR__LEN      32
#define SW_DATA6_CLR__SW_DATA6_CLR__MASK     0xFFFFFFFF
#define SW_DATA6_CLR__SW_DATA6_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA6_CLR__SW_DATA6_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA6_CLR__SW_DATA6_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data7

#define SW_DATA7__ADDR      0x54
#define SW_DATA7__RSTVAL    0x0
#define SW_DATA7__ALL1      0xFFFFFFFF
#define SW_DATA7__ALL0      0x0
#define SW_DATA7__ALL5A     0x5A5A5A5A
#define SW_DATA7__ALLA5     0xA5A5A5A5

// Field in register : sw_data7

#define SW_DATA7__SW_DATA7__POS      0
#define SW_DATA7__SW_DATA7__LEN      32
#define SW_DATA7__SW_DATA7__MASK     0xFFFFFFFF
#define SW_DATA7__SW_DATA7__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA7__SW_DATA7__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA7__SW_DATA7__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data7_set

#define SW_DATA7_SET__ADDR      0x58
#define SW_DATA7_SET__RSTVAL    0x0
#define SW_DATA7_SET__ALL1      0x0
#define SW_DATA7_SET__ALL0      0x0
#define SW_DATA7_SET__ALL5A     0x0
#define SW_DATA7_SET__ALLA5     0x0

// Field in register : sw_data7_set

#define SW_DATA7_SET__SW_DATA7_SET__POS      0
#define SW_DATA7_SET__SW_DATA7_SET__LEN      32
#define SW_DATA7_SET__SW_DATA7_SET__MASK     0xFFFFFFFF
#define SW_DATA7_SET__SW_DATA7_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA7_SET__SW_DATA7_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA7_SET__SW_DATA7_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_data7_clr

#define SW_DATA7_CLR__ADDR      0x5C
#define SW_DATA7_CLR__RSTVAL    0x0
#define SW_DATA7_CLR__ALL1      0x0
#define SW_DATA7_CLR__ALL0      0x0
#define SW_DATA7_CLR__ALL5A     0x0
#define SW_DATA7_CLR__ALLA5     0x0

// Field in register : sw_data7_clr

#define SW_DATA7_CLR__SW_DATA7_CLR__POS      0
#define SW_DATA7_CLR__SW_DATA7_CLR__LEN      32
#define SW_DATA7_CLR__SW_DATA7_CLR__MASK     0xFFFFFFFF
#define SW_DATA7_CLR__SW_DATA7_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_DATA7_CLR__SW_DATA7_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_DATA7_CLR__SW_DATA7_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_ctrl

#define SW_CTRL__ADDR      0x60
#define SW_CTRL__RSTVAL    0x0
#define SW_CTRL__ALL1      0xFFFFFFFF
#define SW_CTRL__ALL0      0x0
#define SW_CTRL__ALL5A     0x5A5A5A5A
#define SW_CTRL__ALLA5     0xA5A5A5A5

// Field in register : sw_ctrl

#define SW_CTRL__SW_CTRL__POS      0
#define SW_CTRL__SW_CTRL__LEN      32
#define SW_CTRL__SW_CTRL__MASK     0xFFFFFFFF
#define SW_CTRL__SW_CTRL__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_CTRL__SW_CTRL__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_CTRL__SW_CTRL__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_ctrl_set

#define SW_CTRL_SET__ADDR      0x64
#define SW_CTRL_SET__RSTVAL    0x0
#define SW_CTRL_SET__ALL1      0x0
#define SW_CTRL_SET__ALL0      0x0
#define SW_CTRL_SET__ALL5A     0x0
#define SW_CTRL_SET__ALLA5     0x0

// Field in register : sw_ctrl_set

#define SW_CTRL_SET__SW_CTRL_SET__POS      0
#define SW_CTRL_SET__SW_CTRL_SET__LEN      32
#define SW_CTRL_SET__SW_CTRL_SET__MASK     0xFFFFFFFF
#define SW_CTRL_SET__SW_CTRL_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_CTRL_SET__SW_CTRL_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_CTRL_SET__SW_CTRL_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : sw_ctrl_clr

#define SW_CTRL_CLR__ADDR      0x68
#define SW_CTRL_CLR__RSTVAL    0x0
#define SW_CTRL_CLR__ALL1      0x0
#define SW_CTRL_CLR__ALL0      0x0
#define SW_CTRL_CLR__ALL5A     0x0
#define SW_CTRL_CLR__ALLA5     0x0

// Field in register : sw_ctrl_clr

#define SW_CTRL_CLR__SW_CTRL_CLR__POS      0
#define SW_CTRL_CLR__SW_CTRL_CLR__LEN      32
#define SW_CTRL_CLR__SW_CTRL_CLR__MASK     0xFFFFFFFF
#define SW_CTRL_CLR__SW_CTRL_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define SW_CTRL_CLR__SW_CTRL_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define SW_CTRL_CLR__SW_CTRL_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : debug_auth

#define DEBUG_AUTH__ADDR      0x6C
#define DEBUG_AUTH__RSTVAL    0x0
#define DEBUG_AUTH__ALL1      0xFF
#define DEBUG_AUTH__ALL0      0x0
#define DEBUG_AUTH__ALL5A     0x5A
#define DEBUG_AUTH__ALLA5     0xA5

// Field in register : debug_auth

#define DEBUG_AUTH__DEBUG_AUTH__POS      0
#define DEBUG_AUTH__DEBUG_AUTH__LEN      8
#define DEBUG_AUTH__DEBUG_AUTH__MASK     0x000000FF
#define DEBUG_AUTH__DEBUG_AUTH__VAL(w)   (((w) & 0x000000FF) >> 0)
#define DEBUG_AUTH__DEBUG_AUTH__SET(w)   w |= ( 0xFF << 0)
#define DEBUG_AUTH__DEBUG_AUTH__CLR(w)   w &= ~( 0xFF << 0)

// Register : debug_auth_set

#define DEBUG_AUTH_SET__ADDR      0x70
#define DEBUG_AUTH_SET__RSTVAL    0x0
#define DEBUG_AUTH_SET__ALL1      0x0
#define DEBUG_AUTH_SET__ALL0      0x0
#define DEBUG_AUTH_SET__ALL5A     0x0
#define DEBUG_AUTH_SET__ALLA5     0x0

// Field in register : debug_auth_set

#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__POS      0
#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__LEN      8
#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__MASK     0x000000FF
#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__VAL(w)   (((w) & 0x000000FF) >> 0)
#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__SET(w)   w |= ( 0xFF << 0)
#define DEBUG_AUTH_SET__DEBUG_AUTH_SET__CLR(w)   w &= ~( 0xFF << 0)

// Register : debug_auth_clr

#define DEBUG_AUTH_CLR__ADDR      0x74
#define DEBUG_AUTH_CLR__RSTVAL    0x0
#define DEBUG_AUTH_CLR__ALL1      0x0
#define DEBUG_AUTH_CLR__ALL0      0x0
#define DEBUG_AUTH_CLR__ALL5A     0x0
#define DEBUG_AUTH_CLR__ALLA5     0x0

// Field in register : debug_auth_clr

#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__POS      0
#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__LEN      8
#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__MASK     0x000000FF
#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__VAL(w)   (((w) & 0x000000FF) >> 0)
#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__SET(w)   w |= ( 0xFF << 0)
#define DEBUG_AUTH_CLR__DEBUG_AUTH_CLR__CLR(w)   w &= ~( 0xFF << 0)

// Register : fosu

#define FOSU__ADDR      0x78
#define FOSU__RSTVAL    0x0
#define FOSU__ALL1      0x1
#define FOSU__ALL0      0x0
#define FOSU__ALL5A     0x0
#define FOSU__ALLA5     0x1

// Field in register : fosu

#define FOSU__FOSU_OPEN__POS      0
#define FOSU__FOSU_OPEN__LEN      1
#define FOSU__FOSU_OPEN__MASK     0x00000001
#define FOSU__FOSU_OPEN__VAL(w)   (((w) & 0x00000001) >> 0)
#define FOSU__FOSU_OPEN__SET(w)   w |= ( 0x1 << 0)
#define FOSU__FOSU_OPEN__CLR(w)   w &= ~( 0x1 << 0)

// Register : fosu_set

#define FOSU_SET__ADDR      0x7C
#define FOSU_SET__RSTVAL    0x0
#define FOSU_SET__ALL1      0x0
#define FOSU_SET__ALL0      0x0
#define FOSU_SET__ALL5A     0x0
#define FOSU_SET__ALLA5     0x0

// Field in register : fosu_set

#define FOSU_SET__FOSU_OPEN_SET__POS      0
#define FOSU_SET__FOSU_OPEN_SET__LEN      1
#define FOSU_SET__FOSU_OPEN_SET__MASK     0x00000001
#define FOSU_SET__FOSU_OPEN_SET__VAL(w)   (((w) & 0x00000001) >> 0)
#define FOSU_SET__FOSU_OPEN_SET__SET(w)   w |= ( 0x1 << 0)
#define FOSU_SET__FOSU_OPEN_SET__CLR(w)   w &= ~( 0x1 << 0)

// Register : fosu_clr

#define FOSU_CLR__ADDR      0x80
#define FOSU_CLR__RSTVAL    0x0
#define FOSU_CLR__ALL1      0x0
#define FOSU_CLR__ALL0      0x0
#define FOSU_CLR__ALL5A     0x0
#define FOSU_CLR__ALLA5     0x0

// Field in register : fosu_clr

#define FOSU_CLR__FOSU_OPEN_CLR__POS      0
#define FOSU_CLR__FOSU_OPEN_CLR__LEN      1
#define FOSU_CLR__FOSU_OPEN_CLR__MASK     0x00000001
#define FOSU_CLR__FOSU_OPEN_CLR__VAL(w)   (((w) & 0x00000001) >> 0)
#define FOSU_CLR__FOSU_OPEN_CLR__SET(w)   w |= ( 0x1 << 0)
#define FOSU_CLR__FOSU_OPEN_CLR__CLR(w)   w &= ~( 0x1 << 0)

// Register : op

#define OP__ADDR      0x84
#define OP__RSTVAL    0x0
#define OP__ALL1      0x0
#define OP__ALL0      0x0
#define OP__ALL5A     0x0
#define OP__ALLA5     0x0

// Field in register : op

#define OP__OP_NORMAL_TO_CONFIG__POS      1
#define OP__OP_NORMAL_TO_CONFIG__LEN      1
#define OP__OP_NORMAL_TO_CONFIG__MASK     0x00000002
#define OP__OP_NORMAL_TO_CONFIG__VAL(w)   (((w) & 0x00000002) >> 1)
#define OP__OP_NORMAL_TO_CONFIG__SET(w)   w |= ( 0x1 << 1)
#define OP__OP_NORMAL_TO_CONFIG__CLR(w)   w &= ~( 0x1 << 1)

#define OP__OP_CONFIG_TO_NORMAL__POS      0
#define OP__OP_CONFIG_TO_NORMAL__LEN      1
#define OP__OP_CONFIG_TO_NORMAL__MASK     0x00000001
#define OP__OP_CONFIG_TO_NORMAL__VAL(w)   (((w) & 0x00000001) >> 0)
#define OP__OP_CONFIG_TO_NORMAL__SET(w)   w |= ( 0x1 << 0)
#define OP__OP_CONFIG_TO_NORMAL__CLR(w)   w &= ~( 0x1 << 0)

// Register : op_set

#define OP_SET__ADDR      0x88
#define OP_SET__RSTVAL    0x0
#define OP_SET__ALL1      0x0
#define OP_SET__ALL0      0x0
#define OP_SET__ALL5A     0x0
#define OP_SET__ALLA5     0x0

// Field in register : op_set

#define OP_SET__OP_NORMAL_TO_CONFIG_SET__POS      1
#define OP_SET__OP_NORMAL_TO_CONFIG_SET__LEN      1
#define OP_SET__OP_NORMAL_TO_CONFIG_SET__MASK     0x00000002
#define OP_SET__OP_NORMAL_TO_CONFIG_SET__VAL(w)   (((w) & 0x00000002) >> 1)
#define OP_SET__OP_NORMAL_TO_CONFIG_SET__SET(w)   w |= ( 0x1 << 1)
#define OP_SET__OP_NORMAL_TO_CONFIG_SET__CLR(w)   w &= ~( 0x1 << 1)

#define OP_SET__OP_CONFIG_TO_NORMAL_SET__POS      0
#define OP_SET__OP_CONFIG_TO_NORMAL_SET__LEN      1
#define OP_SET__OP_CONFIG_TO_NORMAL_SET__MASK     0x00000001
#define OP_SET__OP_CONFIG_TO_NORMAL_SET__VAL(w)   (((w) & 0x00000001) >> 0)
#define OP_SET__OP_CONFIG_TO_NORMAL_SET__SET(w)   w |= ( 0x1 << 0)
#define OP_SET__OP_CONFIG_TO_NORMAL_SET__CLR(w)   w &= ~( 0x1 << 0)

// Register : op_clr

#define OP_CLR__ADDR      0x8C
#define OP_CLR__RSTVAL    0x0
#define OP_CLR__ALL1      0x0
#define OP_CLR__ALL0      0x0
#define OP_CLR__ALL5A     0x0
#define OP_CLR__ALLA5     0x0

// Field in register : op_clr

#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__POS      1
#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__LEN      1
#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__MASK     0x00000002
#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__VAL(w)   (((w) & 0x00000002) >> 1)
#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__SET(w)   w |= ( 0x1 << 1)
#define OP_CLR__OP_NORMAL_TO_CONFIG_CLR__CLR(w)   w &= ~( 0x1 << 1)

#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__POS      0
#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__LEN      1
#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__MASK     0x00000001
#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__VAL(w)   (((w) & 0x00000001) >> 0)
#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__SET(w)   w |= ( 0x1 << 0)
#define OP_CLR__OP_CONFIG_TO_NORMAL_CLR__CLR(w)   w &= ~( 0x1 << 0)

// Register : trans_lock

#define TRANS_LOCK__ADDR      0x90
#define TRANS_LOCK__RSTVAL    0xB
#define TRANS_LOCK__ALL1      0xF
#define TRANS_LOCK__ALL0      0x0
#define TRANS_LOCK__ALL5A     0xA
#define TRANS_LOCK__ALLA5     0x5

// Field in register : trans_lock

#define TRANS_LOCK__TRANS_LOCK__POS      0
#define TRANS_LOCK__TRANS_LOCK__LEN      4
#define TRANS_LOCK__TRANS_LOCK__MASK     0x0000000F
#define TRANS_LOCK__TRANS_LOCK__VAL(w)   (((w) & 0x0000000F) >> 0)
#define TRANS_LOCK__TRANS_LOCK__SET(w)   w |= ( 0xF << 0)
#define TRANS_LOCK__TRANS_LOCK__CLR(w)   w &= ~( 0xF << 0)

// Register : trans_lock_set

#define TRANS_LOCK_SET__ADDR      0x94
#define TRANS_LOCK_SET__RSTVAL    0x0
#define TRANS_LOCK_SET__ALL1      0x0
#define TRANS_LOCK_SET__ALL0      0x0
#define TRANS_LOCK_SET__ALL5A     0x0
#define TRANS_LOCK_SET__ALLA5     0x0

// Field in register : trans_lock_set

#define TRANS_LOCK_SET__TRANS_LOCK_SET__POS      0
#define TRANS_LOCK_SET__TRANS_LOCK_SET__LEN      4
#define TRANS_LOCK_SET__TRANS_LOCK_SET__MASK     0x0000000F
#define TRANS_LOCK_SET__TRANS_LOCK_SET__VAL(w)   (((w) & 0x0000000F) >> 0)
#define TRANS_LOCK_SET__TRANS_LOCK_SET__SET(w)   w |= ( 0xF << 0)
#define TRANS_LOCK_SET__TRANS_LOCK_SET__CLR(w)   w &= ~( 0xF << 0)

// Register : trans_lock_clr

#define TRANS_LOCK_CLR__ADDR      0x98
#define TRANS_LOCK_CLR__RSTVAL    0x0
#define TRANS_LOCK_CLR__ALL1      0x0
#define TRANS_LOCK_CLR__ALL0      0x0
#define TRANS_LOCK_CLR__ALL5A     0x0
#define TRANS_LOCK_CLR__ALLA5     0x0

// Field in register : trans_lock_clr

#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__POS      0
#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__LEN      4
#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__MASK     0x0000000F
#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__VAL(w)   (((w) & 0x0000000F) >> 0)
#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__SET(w)   w |= ( 0xF << 0)
#define TRANS_LOCK_CLR__TRANS_LOCK_CLR__CLR(w)   w &= ~( 0xF << 0)

// Register : fault_sw_safety

#define FAULT_SW_SAFETY__ADDR      0x9C
#define FAULT_SW_SAFETY__RSTVAL    0x0
#define FAULT_SW_SAFETY__ALL1      0xFF
#define FAULT_SW_SAFETY__ALL0      0x0
#define FAULT_SW_SAFETY__ALL5A     0x5A
#define FAULT_SW_SAFETY__ALLA5     0xA5

// Field in register : fault_sw_safety

#define FAULT_SW_SAFETY__FAULT_SW__POS      0
#define FAULT_SW_SAFETY__FAULT_SW__LEN      8
#define FAULT_SW_SAFETY__FAULT_SW__MASK     0x000000FF
#define FAULT_SW_SAFETY__FAULT_SW__VAL(w)   (((w) & 0x000000FF) >> 0)
#define FAULT_SW_SAFETY__FAULT_SW__SET(w)   w |= ( 0xFF << 0)
#define FAULT_SW_SAFETY__FAULT_SW__CLR(w)   w &= ~( 0xFF << 0)

// Register : fault_sw_safety_set

#define FAULT_SW_SAFETY_SET__ADDR      0xA0
#define FAULT_SW_SAFETY_SET__RSTVAL    0x0
#define FAULT_SW_SAFETY_SET__ALL1      0x0
#define FAULT_SW_SAFETY_SET__ALL0      0x0
#define FAULT_SW_SAFETY_SET__ALL5A     0x0
#define FAULT_SW_SAFETY_SET__ALLA5     0x0

// Field in register : fault_sw_safety_set

#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__POS      0
#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__LEN      8
#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__MASK     0x000000FF
#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__VAL(w)   (((w) & 0x000000FF) >> 0)
#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__SET(w)   w |= ( 0xFF << 0)
#define FAULT_SW_SAFETY_SET__FAULT_SW_SET__CLR(w)   w &= ~( 0xFF << 0)

// Register : fault_sw_safety_clr

#define FAULT_SW_SAFETY_CLR__ADDR      0xA4
#define FAULT_SW_SAFETY_CLR__RSTVAL    0x0
#define FAULT_SW_SAFETY_CLR__ALL1      0x0
#define FAULT_SW_SAFETY_CLR__ALL0      0x0
#define FAULT_SW_SAFETY_CLR__ALL5A     0x0
#define FAULT_SW_SAFETY_CLR__ALLA5     0x0

// Field in register : fault_sw_safety_clr

#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__POS      0
#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__LEN      8
#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__MASK     0x000000FF
#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__VAL(w)   (((w) & 0x000000FF) >> 0)
#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__SET(w)   w |= ( 0xFF << 0)
#define FAULT_SW_SAFETY_CLR__FAULT_SW_CLR__CLR(w)   w &= ~( 0xFF << 0)

// Register : inj_err

#define INJ_ERR__ADDR      0xA8
#define INJ_ERR__RSTVAL    0x0
#define INJ_ERR__ALL1      0xFFFFFF
#define INJ_ERR__ALL0      0x0
#define INJ_ERR__ALL5A     0x5A5A5A
#define INJ_ERR__ALLA5     0xA5A5A5

// Field in register : inj_err

#define INJ_ERR__FAULT_INJ_ERR__POS      0
#define INJ_ERR__FAULT_INJ_ERR__LEN      24
#define INJ_ERR__FAULT_INJ_ERR__MASK     0x00FFFFFF
#define INJ_ERR__FAULT_INJ_ERR__VAL(w)   (((w) & 0x00FFFFFF) >> 0)
#define INJ_ERR__FAULT_INJ_ERR__SET(w)   w |= ( 0xFFFFFF << 0)
#define INJ_ERR__FAULT_INJ_ERR__CLR(w)   w &= ~( 0xFFFFFF << 0)

// Register : inj_err_set

#define INJ_ERR_SET__ADDR      0xAC
#define INJ_ERR_SET__RSTVAL    0x0
#define INJ_ERR_SET__ALL1      0x0
#define INJ_ERR_SET__ALL0      0x0
#define INJ_ERR_SET__ALL5A     0x0
#define INJ_ERR_SET__ALLA5     0x0

// Field in register : inj_err_set

#define INJ_ERR_SET__FAULT_INJ_ERR_SET__POS      0
#define INJ_ERR_SET__FAULT_INJ_ERR_SET__LEN      24
#define INJ_ERR_SET__FAULT_INJ_ERR_SET__MASK     0x00FFFFFF
#define INJ_ERR_SET__FAULT_INJ_ERR_SET__VAL(w)   (((w) & 0x00FFFFFF) >> 0)
#define INJ_ERR_SET__FAULT_INJ_ERR_SET__SET(w)   w |= ( 0xFFFFFF << 0)
#define INJ_ERR_SET__FAULT_INJ_ERR_SET__CLR(w)   w &= ~( 0xFFFFFF << 0)

// Register : inj_err_clr

#define INJ_ERR_CLR__ADDR      0xB0
#define INJ_ERR_CLR__RSTVAL    0x0
#define INJ_ERR_CLR__ALL1      0x0
#define INJ_ERR_CLR__ALL0      0x0
#define INJ_ERR_CLR__ALL5A     0x0
#define INJ_ERR_CLR__ALLA5     0x0

// Field in register : inj_err_clr

#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__POS      0
#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__LEN      24
#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__MASK     0x00FFFFFF
#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__VAL(w)   (((w) & 0x00FFFFFF) >> 0)
#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__SET(w)   w |= ( 0xFFFFFF << 0)
#define INJ_ERR_CLR__FAULT_INJ_ERR_CLR__CLR(w)   w &= ~( 0xFFFFFF << 0)

// Register : fault_mask0

#define FAULT_MASK0__ADDR      0xB4
#define FAULT_MASK0__RSTVAL    0xFFFFFFFF
#define FAULT_MASK0__ALL1      0xFFFFFFFF
#define FAULT_MASK0__ALL0      0x0
#define FAULT_MASK0__ALL5A     0x5A5A5A5A
#define FAULT_MASK0__ALLA5     0xA5A5A5A5

// Field in register : fault_mask0

#define FAULT_MASK0__FAULT_MASK0__POS      0
#define FAULT_MASK0__FAULT_MASK0__LEN      32
#define FAULT_MASK0__FAULT_MASK0__MASK     0xFFFFFFFF
#define FAULT_MASK0__FAULT_MASK0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK0__FAULT_MASK0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK0__FAULT_MASK0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask0_set

#define FAULT_MASK0_SET__ADDR      0xB8
#define FAULT_MASK0_SET__RSTVAL    0x0
#define FAULT_MASK0_SET__ALL1      0x0
#define FAULT_MASK0_SET__ALL0      0x0
#define FAULT_MASK0_SET__ALL5A     0x0
#define FAULT_MASK0_SET__ALLA5     0x0

// Field in register : fault_mask0_set

#define FAULT_MASK0_SET__FAULT_MASK0_SET__POS      0
#define FAULT_MASK0_SET__FAULT_MASK0_SET__LEN      32
#define FAULT_MASK0_SET__FAULT_MASK0_SET__MASK     0xFFFFFFFF
#define FAULT_MASK0_SET__FAULT_MASK0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK0_SET__FAULT_MASK0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK0_SET__FAULT_MASK0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask0_clr

#define FAULT_MASK0_CLR__ADDR      0xBC
#define FAULT_MASK0_CLR__RSTVAL    0x0
#define FAULT_MASK0_CLR__ALL1      0x0
#define FAULT_MASK0_CLR__ALL0      0x0
#define FAULT_MASK0_CLR__ALL5A     0x0
#define FAULT_MASK0_CLR__ALLA5     0x0

// Field in register : fault_mask0_clr

#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__POS      0
#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__LEN      32
#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__MASK     0xFFFFFFFF
#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK0_CLR__FAULT_MASK0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask1

#define FAULT_MASK1__ADDR      0xC0
#define FAULT_MASK1__RSTVAL    0xFFFFFFFF
#define FAULT_MASK1__ALL1      0xFFFFFFFF
#define FAULT_MASK1__ALL0      0x0
#define FAULT_MASK1__ALL5A     0x5A5A5A5A
#define FAULT_MASK1__ALLA5     0xA5A5A5A5

// Field in register : fault_mask1

#define FAULT_MASK1__FAULT_MASK1__POS      0
#define FAULT_MASK1__FAULT_MASK1__LEN      32
#define FAULT_MASK1__FAULT_MASK1__MASK     0xFFFFFFFF
#define FAULT_MASK1__FAULT_MASK1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK1__FAULT_MASK1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK1__FAULT_MASK1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask1_set

#define FAULT_MASK1_SET__ADDR      0xC4
#define FAULT_MASK1_SET__RSTVAL    0x0
#define FAULT_MASK1_SET__ALL1      0x0
#define FAULT_MASK1_SET__ALL0      0x0
#define FAULT_MASK1_SET__ALL5A     0x0
#define FAULT_MASK1_SET__ALLA5     0x0

// Field in register : fault_mask1_set

#define FAULT_MASK1_SET__FAULT_MASK1_SET__POS      0
#define FAULT_MASK1_SET__FAULT_MASK1_SET__LEN      32
#define FAULT_MASK1_SET__FAULT_MASK1_SET__MASK     0xFFFFFFFF
#define FAULT_MASK1_SET__FAULT_MASK1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK1_SET__FAULT_MASK1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK1_SET__FAULT_MASK1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask1_clr

#define FAULT_MASK1_CLR__ADDR      0xC8
#define FAULT_MASK1_CLR__RSTVAL    0x0
#define FAULT_MASK1_CLR__ALL1      0x0
#define FAULT_MASK1_CLR__ALL0      0x0
#define FAULT_MASK1_CLR__ALL5A     0x0
#define FAULT_MASK1_CLR__ALLA5     0x0

// Field in register : fault_mask1_clr

#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__POS      0
#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__LEN      32
#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__MASK     0xFFFFFFFF
#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK1_CLR__FAULT_MASK1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask2

#define FAULT_MASK2__ADDR      0xCC
#define FAULT_MASK2__RSTVAL    0xFFFFFFFF
#define FAULT_MASK2__ALL1      0xFFFFFFFF
#define FAULT_MASK2__ALL0      0x0
#define FAULT_MASK2__ALL5A     0x5A5A5A5A
#define FAULT_MASK2__ALLA5     0xA5A5A5A5

// Field in register : fault_mask2

#define FAULT_MASK2__FAULT_MASK2__POS      0
#define FAULT_MASK2__FAULT_MASK2__LEN      32
#define FAULT_MASK2__FAULT_MASK2__MASK     0xFFFFFFFF
#define FAULT_MASK2__FAULT_MASK2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK2__FAULT_MASK2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK2__FAULT_MASK2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask2_set

#define FAULT_MASK2_SET__ADDR      0xD0
#define FAULT_MASK2_SET__RSTVAL    0x0
#define FAULT_MASK2_SET__ALL1      0x0
#define FAULT_MASK2_SET__ALL0      0x0
#define FAULT_MASK2_SET__ALL5A     0x0
#define FAULT_MASK2_SET__ALLA5     0x0

// Field in register : fault_mask2_set

#define FAULT_MASK2_SET__FAULT_MASK2_SET__POS      0
#define FAULT_MASK2_SET__FAULT_MASK2_SET__LEN      32
#define FAULT_MASK2_SET__FAULT_MASK2_SET__MASK     0xFFFFFFFF
#define FAULT_MASK2_SET__FAULT_MASK2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK2_SET__FAULT_MASK2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK2_SET__FAULT_MASK2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask2_clr

#define FAULT_MASK2_CLR__ADDR      0xD4
#define FAULT_MASK2_CLR__RSTVAL    0x0
#define FAULT_MASK2_CLR__ALL1      0x0
#define FAULT_MASK2_CLR__ALL0      0x0
#define FAULT_MASK2_CLR__ALL5A     0x0
#define FAULT_MASK2_CLR__ALLA5     0x0

// Field in register : fault_mask2_clr

#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__POS      0
#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__LEN      32
#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__MASK     0xFFFFFFFF
#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK2_CLR__FAULT_MASK2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask3

#define FAULT_MASK3__ADDR      0xD8
#define FAULT_MASK3__RSTVAL    0xFFFFFFFF
#define FAULT_MASK3__ALL1      0xFFFFFFFF
#define FAULT_MASK3__ALL0      0x0
#define FAULT_MASK3__ALL5A     0x5A5A5A5A
#define FAULT_MASK3__ALLA5     0xA5A5A5A5

// Field in register : fault_mask3

#define FAULT_MASK3__FAULT_MASK3__POS      0
#define FAULT_MASK3__FAULT_MASK3__LEN      32
#define FAULT_MASK3__FAULT_MASK3__MASK     0xFFFFFFFF
#define FAULT_MASK3__FAULT_MASK3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK3__FAULT_MASK3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK3__FAULT_MASK3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask3_set

#define FAULT_MASK3_SET__ADDR      0xDC
#define FAULT_MASK3_SET__RSTVAL    0x0
#define FAULT_MASK3_SET__ALL1      0x0
#define FAULT_MASK3_SET__ALL0      0x0
#define FAULT_MASK3_SET__ALL5A     0x0
#define FAULT_MASK3_SET__ALLA5     0x0

// Field in register : fault_mask3_set

#define FAULT_MASK3_SET__FAULT_MASK3_SET__POS      0
#define FAULT_MASK3_SET__FAULT_MASK3_SET__LEN      32
#define FAULT_MASK3_SET__FAULT_MASK3_SET__MASK     0xFFFFFFFF
#define FAULT_MASK3_SET__FAULT_MASK3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK3_SET__FAULT_MASK3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK3_SET__FAULT_MASK3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_mask3_clr

#define FAULT_MASK3_CLR__ADDR      0xE0
#define FAULT_MASK3_CLR__RSTVAL    0x0
#define FAULT_MASK3_CLR__ALL1      0x0
#define FAULT_MASK3_CLR__ALL0      0x0
#define FAULT_MASK3_CLR__ALL5A     0x0
#define FAULT_MASK3_CLR__ALLA5     0x0

// Field in register : fault_mask3_clr

#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__POS      0
#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__LEN      32
#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__MASK     0xFFFFFFFF
#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_MASK3_CLR__FAULT_MASK3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear0

#define FAULT_CLEAR0__ADDR      0xE4
#define FAULT_CLEAR0__RSTVAL    0x0
#define FAULT_CLEAR0__ALL1      0x0
#define FAULT_CLEAR0__ALL0      0x0
#define FAULT_CLEAR0__ALL5A     0x0
#define FAULT_CLEAR0__ALLA5     0x0

// Field in register : fault_clear0

#define FAULT_CLEAR0__FAULT_CLEAR0__POS      0
#define FAULT_CLEAR0__FAULT_CLEAR0__LEN      32
#define FAULT_CLEAR0__FAULT_CLEAR0__MASK     0xFFFFFFFF
#define FAULT_CLEAR0__FAULT_CLEAR0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR0__FAULT_CLEAR0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR0__FAULT_CLEAR0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear0_set

#define FAULT_CLEAR0_SET__ADDR      0xE8
#define FAULT_CLEAR0_SET__RSTVAL    0x0
#define FAULT_CLEAR0_SET__ALL1      0x0
#define FAULT_CLEAR0_SET__ALL0      0x0
#define FAULT_CLEAR0_SET__ALL5A     0x0
#define FAULT_CLEAR0_SET__ALLA5     0x0

// Field in register : fault_clear0_set

#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__POS      0
#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__LEN      32
#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__MASK     0xFFFFFFFF
#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR0_SET__FAULT_CLEAR0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear0_clr

#define FAULT_CLEAR0_CLR__ADDR      0xEC
#define FAULT_CLEAR0_CLR__RSTVAL    0x0
#define FAULT_CLEAR0_CLR__ALL1      0x0
#define FAULT_CLEAR0_CLR__ALL0      0x0
#define FAULT_CLEAR0_CLR__ALL5A     0x0
#define FAULT_CLEAR0_CLR__ALLA5     0x0

// Field in register : fault_clear0_clr

#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__POS      0
#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__LEN      32
#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__MASK     0xFFFFFFFF
#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR0_CLR__FAULT_CLEAR0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear1

#define FAULT_CLEAR1__ADDR      0xF0
#define FAULT_CLEAR1__RSTVAL    0x0
#define FAULT_CLEAR1__ALL1      0x0
#define FAULT_CLEAR1__ALL0      0x0
#define FAULT_CLEAR1__ALL5A     0x0
#define FAULT_CLEAR1__ALLA5     0x0

// Field in register : fault_clear1

#define FAULT_CLEAR1__FAULT_CLEAR1__POS      0
#define FAULT_CLEAR1__FAULT_CLEAR1__LEN      32
#define FAULT_CLEAR1__FAULT_CLEAR1__MASK     0xFFFFFFFF
#define FAULT_CLEAR1__FAULT_CLEAR1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR1__FAULT_CLEAR1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR1__FAULT_CLEAR1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear1_set

#define FAULT_CLEAR1_SET__ADDR      0xF4
#define FAULT_CLEAR1_SET__RSTVAL    0x0
#define FAULT_CLEAR1_SET__ALL1      0x0
#define FAULT_CLEAR1_SET__ALL0      0x0
#define FAULT_CLEAR1_SET__ALL5A     0x0
#define FAULT_CLEAR1_SET__ALLA5     0x0

// Field in register : fault_clear1_set

#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__POS      0
#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__LEN      32
#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__MASK     0xFFFFFFFF
#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR1_SET__FAULT_CLEAR1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear1_clr

#define FAULT_CLEAR1_CLR__ADDR      0xF8
#define FAULT_CLEAR1_CLR__RSTVAL    0x0
#define FAULT_CLEAR1_CLR__ALL1      0x0
#define FAULT_CLEAR1_CLR__ALL0      0x0
#define FAULT_CLEAR1_CLR__ALL5A     0x0
#define FAULT_CLEAR1_CLR__ALLA5     0x0

// Field in register : fault_clear1_clr

#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__POS      0
#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__LEN      32
#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__MASK     0xFFFFFFFF
#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR1_CLR__FAULT_CLEAR1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear2

#define FAULT_CLEAR2__ADDR      0xFC
#define FAULT_CLEAR2__RSTVAL    0x0
#define FAULT_CLEAR2__ALL1      0x0
#define FAULT_CLEAR2__ALL0      0x0
#define FAULT_CLEAR2__ALL5A     0x0
#define FAULT_CLEAR2__ALLA5     0x0

// Field in register : fault_clear2

#define FAULT_CLEAR2__FAULT_CLEAR2__POS      0
#define FAULT_CLEAR2__FAULT_CLEAR2__LEN      32
#define FAULT_CLEAR2__FAULT_CLEAR2__MASK     0xFFFFFFFF
#define FAULT_CLEAR2__FAULT_CLEAR2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR2__FAULT_CLEAR2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR2__FAULT_CLEAR2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear2_set

#define FAULT_CLEAR2_SET__ADDR      0x100
#define FAULT_CLEAR2_SET__RSTVAL    0x0
#define FAULT_CLEAR2_SET__ALL1      0x0
#define FAULT_CLEAR2_SET__ALL0      0x0
#define FAULT_CLEAR2_SET__ALL5A     0x0
#define FAULT_CLEAR2_SET__ALLA5     0x0

// Field in register : fault_clear2_set

#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__POS      0
#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__LEN      32
#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__MASK     0xFFFFFFFF
#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR2_SET__FAULT_CLEAR2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear2_clr

#define FAULT_CLEAR2_CLR__ADDR      0x104
#define FAULT_CLEAR2_CLR__RSTVAL    0x0
#define FAULT_CLEAR2_CLR__ALL1      0x0
#define FAULT_CLEAR2_CLR__ALL0      0x0
#define FAULT_CLEAR2_CLR__ALL5A     0x0
#define FAULT_CLEAR2_CLR__ALLA5     0x0

// Field in register : fault_clear2_clr

#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__POS      0
#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__LEN      32
#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__MASK     0xFFFFFFFF
#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR2_CLR__FAULT_CLEAR2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear3

#define FAULT_CLEAR3__ADDR      0x108
#define FAULT_CLEAR3__RSTVAL    0x0
#define FAULT_CLEAR3__ALL1      0x0
#define FAULT_CLEAR3__ALL0      0x0
#define FAULT_CLEAR3__ALL5A     0x0
#define FAULT_CLEAR3__ALLA5     0x0

// Field in register : fault_clear3

#define FAULT_CLEAR3__FAULT_CLEAR3__POS      0
#define FAULT_CLEAR3__FAULT_CLEAR3__LEN      32
#define FAULT_CLEAR3__FAULT_CLEAR3__MASK     0xFFFFFFFF
#define FAULT_CLEAR3__FAULT_CLEAR3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR3__FAULT_CLEAR3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR3__FAULT_CLEAR3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear3_set

#define FAULT_CLEAR3_SET__ADDR      0x10C
#define FAULT_CLEAR3_SET__RSTVAL    0x0
#define FAULT_CLEAR3_SET__ALL1      0x0
#define FAULT_CLEAR3_SET__ALL0      0x0
#define FAULT_CLEAR3_SET__ALL5A     0x0
#define FAULT_CLEAR3_SET__ALLA5     0x0

// Field in register : fault_clear3_set

#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__POS      0
#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__LEN      32
#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__MASK     0xFFFFFFFF
#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR3_SET__FAULT_CLEAR3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_clear3_clr

#define FAULT_CLEAR3_CLR__ADDR      0x110
#define FAULT_CLEAR3_CLR__RSTVAL    0x0
#define FAULT_CLEAR3_CLR__ALL1      0x0
#define FAULT_CLEAR3_CLR__ALL0      0x0
#define FAULT_CLEAR3_CLR__ALL5A     0x0
#define FAULT_CLEAR3_CLR__ALLA5     0x0

// Field in register : fault_clear3_clr

#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__POS      0
#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__LEN      32
#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__MASK     0xFFFFFFFF
#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_CLEAR3_CLR__FAULT_CLEAR3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : timer_reset

#define TIMER_RESET__ADDR      0x114
#define TIMER_RESET__RSTVAL    0x0
#define TIMER_RESET__ALL1      0x0
#define TIMER_RESET__ALL0      0x0
#define TIMER_RESET__ALL5A     0x0
#define TIMER_RESET__ALLA5     0x0

// Field in register : timer_reset

#define TIMER_RESET__ALARM_TIMER_RESET__POS      0
#define TIMER_RESET__ALARM_TIMER_RESET__LEN      1
#define TIMER_RESET__ALARM_TIMER_RESET__MASK     0x00000001
#define TIMER_RESET__ALARM_TIMER_RESET__VAL(w)   (((w) & 0x00000001) >> 0)
#define TIMER_RESET__ALARM_TIMER_RESET__SET(w)   w |= ( 0x1 << 0)
#define TIMER_RESET__ALARM_TIMER_RESET__CLR(w)   w &= ~( 0x1 << 0)

// Register : timer_reset_set

#define TIMER_RESET_SET__ADDR      0x118
#define TIMER_RESET_SET__RSTVAL    0x0
#define TIMER_RESET_SET__ALL1      0x0
#define TIMER_RESET_SET__ALL0      0x0
#define TIMER_RESET_SET__ALL5A     0x0
#define TIMER_RESET_SET__ALLA5     0x0

// Field in register : timer_reset_set

#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__POS      0
#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__LEN      1
#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__MASK     0x00000001
#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__VAL(w)   (((w) & 0x00000001) >> 0)
#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__SET(w)   w |= ( 0x1 << 0)
#define TIMER_RESET_SET__ALARM_TIMER_RESET_SET__CLR(w)   w &= ~( 0x1 << 0)

// Register : timer_reset_clr

#define TIMER_RESET_CLR__ADDR      0x11C
#define TIMER_RESET_CLR__RSTVAL    0x0
#define TIMER_RESET_CLR__ALL1      0x0
#define TIMER_RESET_CLR__ALL0      0x0
#define TIMER_RESET_CLR__ALL5A     0x0
#define TIMER_RESET_CLR__ALLA5     0x0

// Field in register : timer_reset_clr

#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__POS      0
#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__LEN      1
#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__MASK     0x00000001
#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__VAL(w)   (((w) & 0x00000001) >> 0)
#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__SET(w)   w |= ( 0x1 << 0)
#define TIMER_RESET_CLR__ALARM_TIMER_RESET_CLR__CLR(w)   w &= ~( 0x1 << 0)

// Register : fault_info0

#define FAULT_INFO0__ADDR      0x120
#define FAULT_INFO0__RSTVAL    0x0
#define FAULT_INFO0__ALL1      0xFFFFFFFF
#define FAULT_INFO0__ALL0      0x0
#define FAULT_INFO0__ALL5A     0x5A5A5A5A
#define FAULT_INFO0__ALLA5     0xA5A5A5A5

// Field in register : fault_info0

#define FAULT_INFO0__FAULT_INFO0__POS      0
#define FAULT_INFO0__FAULT_INFO0__LEN      32
#define FAULT_INFO0__FAULT_INFO0__MASK     0xFFFFFFFF
#define FAULT_INFO0__FAULT_INFO0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_INFO0__FAULT_INFO0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_INFO0__FAULT_INFO0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_info1

#define FAULT_INFO1__ADDR      0x124
#define FAULT_INFO1__RSTVAL    0x0
#define FAULT_INFO1__ALL1      0xFFFFFFFF
#define FAULT_INFO1__ALL0      0x0
#define FAULT_INFO1__ALL5A     0x5A5A5A5A
#define FAULT_INFO1__ALLA5     0xA5A5A5A5

// Field in register : fault_info1

#define FAULT_INFO1__FAULT_INFO1__POS      0
#define FAULT_INFO1__FAULT_INFO1__LEN      32
#define FAULT_INFO1__FAULT_INFO1__MASK     0xFFFFFFFF
#define FAULT_INFO1__FAULT_INFO1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_INFO1__FAULT_INFO1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_INFO1__FAULT_INFO1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_info2

#define FAULT_INFO2__ADDR      0x128
#define FAULT_INFO2__RSTVAL    0x0
#define FAULT_INFO2__ALL1      0xFFFFFFFF
#define FAULT_INFO2__ALL0      0x0
#define FAULT_INFO2__ALL5A     0x5A5A5A5A
#define FAULT_INFO2__ALLA5     0xA5A5A5A5

// Field in register : fault_info2

#define FAULT_INFO2__FAULT_INFO2__POS      0
#define FAULT_INFO2__FAULT_INFO2__LEN      32
#define FAULT_INFO2__FAULT_INFO2__MASK     0xFFFFFFFF
#define FAULT_INFO2__FAULT_INFO2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_INFO2__FAULT_INFO2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_INFO2__FAULT_INFO2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_info3

#define FAULT_INFO3__ADDR      0x12C
#define FAULT_INFO3__RSTVAL    0x0
#define FAULT_INFO3__ALL1      0xFFFFFFFF
#define FAULT_INFO3__ALL0      0x0
#define FAULT_INFO3__ALL5A     0x5A5A5A5A
#define FAULT_INFO3__ALLA5     0xA5A5A5A5

// Field in register : fault_info3

#define FAULT_INFO3__FAULT_INFO3__POS      0
#define FAULT_INFO3__FAULT_INFO3__LEN      32
#define FAULT_INFO3__FAULT_INFO3__MASK     0xFFFFFFFF
#define FAULT_INFO3__FAULT_INFO3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_INFO3__FAULT_INFO3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_INFO3__FAULT_INFO3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_fsm

#define FAULT_FSM__ADDR      0x130
#define FAULT_FSM__RSTVAL    0x0
#define FAULT_FSM__ALL1      0xF
#define FAULT_FSM__ALL0      0x0
#define FAULT_FSM__ALL5A     0xA
#define FAULT_FSM__ALLA5     0x5

// Field in register : fault_fsm

#define FAULT_FSM__FSM_STATE__POS      0
#define FAULT_FSM__FSM_STATE__LEN      4
#define FAULT_FSM__FSM_STATE__MASK     0x0000000F
#define FAULT_FSM__FSM_STATE__VAL(w)   (((w) & 0x0000000F) >> 0)
#define FAULT_FSM__FSM_STATE__SET(w)   w |= ( 0xF << 0)
#define FAULT_FSM__FSM_STATE__CLR(w)   w &= ~( 0xF << 0)

// Register : fosu_fsm

#define FOSU_FSM__ADDR      0x134
#define FOSU_FSM__RSTVAL    0x0
#define FOSU_FSM__ALL1      0xF
#define FOSU_FSM__ALL0      0x0
#define FOSU_FSM__ALL5A     0xA
#define FOSU_FSM__ALLA5     0x5

// Field in register : fosu_fsm

#define FOSU_FSM__FOSU_STATUS__POS      0
#define FOSU_FSM__FOSU_STATUS__LEN      4
#define FOSU_FSM__FOSU_STATUS__MASK     0x0000000F
#define FOSU_FSM__FOSU_STATUS__VAL(w)   (((w) & 0x0000000F) >> 0)
#define FOSU_FSM__FOSU_STATUS__SET(w)   w |= ( 0xF << 0)
#define FOSU_FSM__FOSU_STATUS__CLR(w)   w &= ~( 0xF << 0)

// Register : debug

#define DEBUG__ADDR      0x138
#define DEBUG__RSTVAL    0x0
#define DEBUG__ALL1      0x1F
#define DEBUG__ALL0      0x0
#define DEBUG__ALL5A     0x1A
#define DEBUG__ALLA5     0x5

// Field in register : debug

#define DEBUG__EOUT_REQ__POS      4
#define DEBUG__EOUT_REQ__LEN      1
#define DEBUG__EOUT_REQ__MASK     0x00000010
#define DEBUG__EOUT_REQ__VAL(w)   (((w) & 0x00000010) >> 4)
#define DEBUG__EOUT_REQ__SET(w)   w |= ( 0x1 << 4)
#define DEBUG__EOUT_REQ__CLR(w)   w &= ~( 0x1 << 4)

#define DEBUG__RESET_REQ__POS      3
#define DEBUG__RESET_REQ__LEN      1
#define DEBUG__RESET_REQ__MASK     0x00000008
#define DEBUG__RESET_REQ__VAL(w)   (((w) & 0x00000008) >> 3)
#define DEBUG__RESET_REQ__SET(w)   w |= ( 0x1 << 3)
#define DEBUG__RESET_REQ__CLR(w)   w &= ~( 0x1 << 3)

#define DEBUG__NMI__POS      2
#define DEBUG__NMI__LEN      1
#define DEBUG__NMI__MASK     0x00000004
#define DEBUG__NMI__VAL(w)   (((w) & 0x00000004) >> 2)
#define DEBUG__NMI__SET(w)   w |= ( 0x1 << 2)
#define DEBUG__NMI__CLR(w)   w &= ~( 0x1 << 2)

#define DEBUG__INTR__POS      1
#define DEBUG__INTR__LEN      1
#define DEBUG__INTR__MASK     0x00000002
#define DEBUG__INTR__VAL(w)   (((w) & 0x00000002) >> 1)
#define DEBUG__INTR__SET(w)   w |= ( 0x1 << 1)
#define DEBUG__INTR__CLR(w)   w &= ~( 0x1 << 1)

#define DEBUG__TRICK_FAULT_FROM_ALARM__POS      0
#define DEBUG__TRICK_FAULT_FROM_ALARM__LEN      1
#define DEBUG__TRICK_FAULT_FROM_ALARM__MASK     0x00000001
#define DEBUG__TRICK_FAULT_FROM_ALARM__VAL(w)   (((w) & 0x00000001) >> 0)
#define DEBUG__TRICK_FAULT_FROM_ALARM__SET(w)   w |= ( 0x1 << 0)
#define DEBUG__TRICK_FAULT_FROM_ALARM__CLR(w)   w &= ~( 0x1 << 0)

// Register : fosu_timer_low

#define FOSU_TIMER_LOW__ADDR      0x13C
#define FOSU_TIMER_LOW__RSTVAL    0x0
#define FOSU_TIMER_LOW__ALL1      0xFFFFFFFF
#define FOSU_TIMER_LOW__ALL0      0x0
#define FOSU_TIMER_LOW__ALL5A     0x5A5A5A5A
#define FOSU_TIMER_LOW__ALLA5     0xA5A5A5A5

// Field in register : fosu_timer_low

#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__POS      0
#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__LEN      32
#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__MASK     0xFFFFFFFF
#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_LOW__FOSU_TIMER_LOW__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_high

#define FOSU_TIMER_HIGH__ADDR      0x140
#define FOSU_TIMER_HIGH__RSTVAL    0x0
#define FOSU_TIMER_HIGH__ALL1      0xFFFFFFFF
#define FOSU_TIMER_HIGH__ALL0      0x0
#define FOSU_TIMER_HIGH__ALL5A     0x5A5A5A5A
#define FOSU_TIMER_HIGH__ALLA5     0xA5A5A5A5

// Field in register : fosu_timer_high

#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__POS      0
#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__LEN      32
#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__MASK     0xFFFFFFFF
#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_HIGH__FOSU_TIMER_HIGH__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : permnt_lock

#define PERMNT_LOCK__ADDR      0x144
#define PERMNT_LOCK__RSTVAL    0x0
#define PERMNT_LOCK__ALL1      0xFFFFFFFF
#define PERMNT_LOCK__ALL0      0x0
#define PERMNT_LOCK__ALL5A     0x5A5A5A5A
#define PERMNT_LOCK__ALLA5     0xA5A5A5A5

// Field in register : permnt_lock

#define PERMNT_LOCK__PERMNT_LOCK__POS      0
#define PERMNT_LOCK__PERMNT_LOCK__LEN      32
#define PERMNT_LOCK__PERMNT_LOCK__MASK     0xFFFFFFFF
#define PERMNT_LOCK__PERMNT_LOCK__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define PERMNT_LOCK__PERMNT_LOCK__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define PERMNT_LOCK__PERMNT_LOCK__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : permnt_lock_set

#define PERMNT_LOCK_SET__ADDR      0x148
#define PERMNT_LOCK_SET__RSTVAL    0x0
#define PERMNT_LOCK_SET__ALL1      0x0
#define PERMNT_LOCK_SET__ALL0      0x0
#define PERMNT_LOCK_SET__ALL5A     0x0
#define PERMNT_LOCK_SET__ALLA5     0x0

// Field in register : permnt_lock_set

#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__POS      0
#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__LEN      32
#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__MASK     0xFFFFFFFF
#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define PERMNT_LOCK_SET__PERMNT_LOCK_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : permnt_lock_clr

#define PERMNT_LOCK_CLR__ADDR      0x14C
#define PERMNT_LOCK_CLR__RSTVAL    0x0
#define PERMNT_LOCK_CLR__ALL1      0x0
#define PERMNT_LOCK_CLR__ALL0      0x0
#define PERMNT_LOCK_CLR__ALL5A     0x0
#define PERMNT_LOCK_CLR__ALLA5     0x0

// Field in register : permnt_lock_clr

#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__POS      0
#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__LEN      32
#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__MASK     0xFFFFFFFF
#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define PERMNT_LOCK_CLR__PERMNT_LOCK_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f0

#define CONFIG_TO_F0__ADDR      0x150
#define CONFIG_TO_F0__RSTVAL    0x2
#define CONFIG_TO_F0__ALL1      0xFFFFFFFF
#define CONFIG_TO_F0__ALL0      0x0
#define CONFIG_TO_F0__ALL5A     0x5A5A5A5A
#define CONFIG_TO_F0__ALLA5     0xA5A5A5A5

// Field in register : config_to_f0

#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__POS      0
#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__LEN      32
#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__MASK     0xFFFFFFFF
#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F0__CONFIG_TIMEOUT_VALUE_LOW__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f0_set

#define CONFIG_TO_F0_SET__ADDR      0x154
#define CONFIG_TO_F0_SET__RSTVAL    0x0
#define CONFIG_TO_F0_SET__ALL1      0x0
#define CONFIG_TO_F0_SET__ALL0      0x0
#define CONFIG_TO_F0_SET__ALL5A     0x0
#define CONFIG_TO_F0_SET__ALLA5     0x0

// Field in register : config_to_f0_set

#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__POS      0
#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__LEN      32
#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__MASK     0xFFFFFFFF
#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F0_SET__CONFIG_TIMEOUT_VALUE_LOW_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f0_clr

#define CONFIG_TO_F0_CLR__ADDR      0x158
#define CONFIG_TO_F0_CLR__RSTVAL    0x0
#define CONFIG_TO_F0_CLR__ALL1      0x0
#define CONFIG_TO_F0_CLR__ALL0      0x0
#define CONFIG_TO_F0_CLR__ALL5A     0x0
#define CONFIG_TO_F0_CLR__ALLA5     0x0

// Field in register : config_to_f0_clr

#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__POS      0
#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__LEN      32
#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__MASK     0xFFFFFFFF
#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F0_CLR__CONFIG_TIMEOUT_VALUE_LOW_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f1

#define CONFIG_TO_F1__ADDR      0x15C
#define CONFIG_TO_F1__RSTVAL    0x0
#define CONFIG_TO_F1__ALL1      0xFFFFFFFF
#define CONFIG_TO_F1__ALL0      0x0
#define CONFIG_TO_F1__ALL5A     0x5A5A5A5A
#define CONFIG_TO_F1__ALLA5     0xA5A5A5A5

// Field in register : config_to_f1

#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__POS      0
#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__LEN      32
#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__MASK     0xFFFFFFFF
#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F1__CONFIG_TIMEOUT_VALUE_HIGH__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f1_set

#define CONFIG_TO_F1_SET__ADDR      0x160
#define CONFIG_TO_F1_SET__RSTVAL    0x0
#define CONFIG_TO_F1_SET__ALL1      0x0
#define CONFIG_TO_F1_SET__ALL0      0x0
#define CONFIG_TO_F1_SET__ALL5A     0x0
#define CONFIG_TO_F1_SET__ALLA5     0x0

// Field in register : config_to_f1_set

#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__POS      0
#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__LEN      32
#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__MASK     0xFFFFFFFF
#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F1_SET__CONFIG_TIMEOUT_VALUE_HIGH_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : config_to_f1_clr

#define CONFIG_TO_F1_CLR__ADDR      0x164
#define CONFIG_TO_F1_CLR__RSTVAL    0x0
#define CONFIG_TO_F1_CLR__ALL1      0x0
#define CONFIG_TO_F1_CLR__ALL0      0x0
#define CONFIG_TO_F1_CLR__ALL5A     0x0
#define CONFIG_TO_F1_CLR__ALLA5     0x0

// Field in register : config_to_f1_clr

#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__POS      0
#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__LEN      32
#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__MASK     0xFFFFFFFF
#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define CONFIG_TO_F1_CLR__CONFIG_TIMEOUT_VALUE_HIGH_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm0

#define FAULT_ALARM0__ADDR      0x168
#define FAULT_ALARM0__RSTVAL    0x0
#define FAULT_ALARM0__ALL1      0xFFFFFFFF
#define FAULT_ALARM0__ALL0      0x0
#define FAULT_ALARM0__ALL5A     0x5A5A5A5A
#define FAULT_ALARM0__ALLA5     0xA5A5A5A5

// Field in register : fault_alarm0

#define FAULT_ALARM0__FAULT_ALARM0__POS      0
#define FAULT_ALARM0__FAULT_ALARM0__LEN      32
#define FAULT_ALARM0__FAULT_ALARM0__MASK     0xFFFFFFFF
#define FAULT_ALARM0__FAULT_ALARM0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM0__FAULT_ALARM0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM0__FAULT_ALARM0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm0_set

#define FAULT_ALARM0_SET__ADDR      0x16C
#define FAULT_ALARM0_SET__RSTVAL    0x0
#define FAULT_ALARM0_SET__ALL1      0x0
#define FAULT_ALARM0_SET__ALL0      0x0
#define FAULT_ALARM0_SET__ALL5A     0x0
#define FAULT_ALARM0_SET__ALLA5     0x0

// Field in register : fault_alarm0_set

#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__POS      0
#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__LEN      32
#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__MASK     0xFFFFFFFF
#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM0_SET__FAULT_ALARM0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm0_clr

#define FAULT_ALARM0_CLR__ADDR      0x170
#define FAULT_ALARM0_CLR__RSTVAL    0x0
#define FAULT_ALARM0_CLR__ALL1      0x0
#define FAULT_ALARM0_CLR__ALL0      0x0
#define FAULT_ALARM0_CLR__ALL5A     0x0
#define FAULT_ALARM0_CLR__ALLA5     0x0

// Field in register : fault_alarm0_clr

#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__POS      0
#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__LEN      32
#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__MASK     0xFFFFFFFF
#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM0_CLR__FAULT_ALARM0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm1

#define FAULT_ALARM1__ADDR      0x174
#define FAULT_ALARM1__RSTVAL    0x0
#define FAULT_ALARM1__ALL1      0xFFFFFFFF
#define FAULT_ALARM1__ALL0      0x0
#define FAULT_ALARM1__ALL5A     0x5A5A5A5A
#define FAULT_ALARM1__ALLA5     0xA5A5A5A5

// Field in register : fault_alarm1

#define FAULT_ALARM1__FAULT_ALARM1__POS      0
#define FAULT_ALARM1__FAULT_ALARM1__LEN      32
#define FAULT_ALARM1__FAULT_ALARM1__MASK     0xFFFFFFFF
#define FAULT_ALARM1__FAULT_ALARM1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM1__FAULT_ALARM1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM1__FAULT_ALARM1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm1_set

#define FAULT_ALARM1_SET__ADDR      0x178
#define FAULT_ALARM1_SET__RSTVAL    0x0
#define FAULT_ALARM1_SET__ALL1      0x0
#define FAULT_ALARM1_SET__ALL0      0x0
#define FAULT_ALARM1_SET__ALL5A     0x0
#define FAULT_ALARM1_SET__ALLA5     0x0

// Field in register : fault_alarm1_set

#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__POS      0
#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__LEN      32
#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__MASK     0xFFFFFFFF
#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM1_SET__FAULT_ALARM1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm1_clr

#define FAULT_ALARM1_CLR__ADDR      0x17C
#define FAULT_ALARM1_CLR__RSTVAL    0x0
#define FAULT_ALARM1_CLR__ALL1      0x0
#define FAULT_ALARM1_CLR__ALL0      0x0
#define FAULT_ALARM1_CLR__ALL5A     0x0
#define FAULT_ALARM1_CLR__ALLA5     0x0

// Field in register : fault_alarm1_clr

#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__POS      0
#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__LEN      32
#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__MASK     0xFFFFFFFF
#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM1_CLR__FAULT_ALARM1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm2

#define FAULT_ALARM2__ADDR      0x180
#define FAULT_ALARM2__RSTVAL    0x0
#define FAULT_ALARM2__ALL1      0xFFFFFFFF
#define FAULT_ALARM2__ALL0      0x0
#define FAULT_ALARM2__ALL5A     0x5A5A5A5A
#define FAULT_ALARM2__ALLA5     0xA5A5A5A5

// Field in register : fault_alarm2

#define FAULT_ALARM2__FAULT_ALARM2__POS      0
#define FAULT_ALARM2__FAULT_ALARM2__LEN      32
#define FAULT_ALARM2__FAULT_ALARM2__MASK     0xFFFFFFFF
#define FAULT_ALARM2__FAULT_ALARM2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM2__FAULT_ALARM2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM2__FAULT_ALARM2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm2_set

#define FAULT_ALARM2_SET__ADDR      0x184
#define FAULT_ALARM2_SET__RSTVAL    0x0
#define FAULT_ALARM2_SET__ALL1      0x0
#define FAULT_ALARM2_SET__ALL0      0x0
#define FAULT_ALARM2_SET__ALL5A     0x0
#define FAULT_ALARM2_SET__ALLA5     0x0

// Field in register : fault_alarm2_set

#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__POS      0
#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__LEN      32
#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__MASK     0xFFFFFFFF
#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM2_SET__FAULT_ALARM2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm2_clr

#define FAULT_ALARM2_CLR__ADDR      0x188
#define FAULT_ALARM2_CLR__RSTVAL    0x0
#define FAULT_ALARM2_CLR__ALL1      0x0
#define FAULT_ALARM2_CLR__ALL0      0x0
#define FAULT_ALARM2_CLR__ALL5A     0x0
#define FAULT_ALARM2_CLR__ALLA5     0x0

// Field in register : fault_alarm2_clr

#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__POS      0
#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__LEN      32
#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__MASK     0xFFFFFFFF
#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM2_CLR__FAULT_ALARM2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm3

#define FAULT_ALARM3__ADDR      0x18C
#define FAULT_ALARM3__RSTVAL    0x0
#define FAULT_ALARM3__ALL1      0xFFFFFFFF
#define FAULT_ALARM3__ALL0      0x0
#define FAULT_ALARM3__ALL5A     0x5A5A5A5A
#define FAULT_ALARM3__ALLA5     0xA5A5A5A5

// Field in register : fault_alarm3

#define FAULT_ALARM3__FAULT_ALARM3__POS      0
#define FAULT_ALARM3__FAULT_ALARM3__LEN      32
#define FAULT_ALARM3__FAULT_ALARM3__MASK     0xFFFFFFFF
#define FAULT_ALARM3__FAULT_ALARM3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM3__FAULT_ALARM3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM3__FAULT_ALARM3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm3_set

#define FAULT_ALARM3_SET__ADDR      0x190
#define FAULT_ALARM3_SET__RSTVAL    0x0
#define FAULT_ALARM3_SET__ALL1      0x0
#define FAULT_ALARM3_SET__ALL0      0x0
#define FAULT_ALARM3_SET__ALL5A     0x0
#define FAULT_ALARM3_SET__ALLA5     0x0

// Field in register : fault_alarm3_set

#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__POS      0
#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__LEN      32
#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__MASK     0xFFFFFFFF
#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM3_SET__FAULT_ALARM3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_alarm3_clr

#define FAULT_ALARM3_CLR__ADDR      0x194
#define FAULT_ALARM3_CLR__RSTVAL    0x0
#define FAULT_ALARM3_CLR__ALL1      0x0
#define FAULT_ALARM3_CLR__ALL0      0x0
#define FAULT_ALARM3_CLR__ALL5A     0x0
#define FAULT_ALARM3_CLR__ALLA5     0x0

// Field in register : fault_alarm3_clr

#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__POS      0
#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__LEN      32
#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__MASK     0xFFFFFFFF
#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_ALARM3_CLR__FAULT_ALARM3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable0

#define FAULT_DISABLE0__ADDR      0x198
#define FAULT_DISABLE0__RSTVAL    0xFFFFFFFF
#define FAULT_DISABLE0__ALL1      0xFFFFFFFF
#define FAULT_DISABLE0__ALL0      0x0
#define FAULT_DISABLE0__ALL5A     0x5A5A5A5A
#define FAULT_DISABLE0__ALLA5     0xA5A5A5A5

// Field in register : fault_disable0

#define FAULT_DISABLE0__FAULT_DISABLE0__POS      0
#define FAULT_DISABLE0__FAULT_DISABLE0__LEN      32
#define FAULT_DISABLE0__FAULT_DISABLE0__MASK     0xFFFFFFFF
#define FAULT_DISABLE0__FAULT_DISABLE0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE0__FAULT_DISABLE0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE0__FAULT_DISABLE0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable0_set

#define FAULT_DISABLE0_SET__ADDR      0x19C
#define FAULT_DISABLE0_SET__RSTVAL    0x0
#define FAULT_DISABLE0_SET__ALL1      0x0
#define FAULT_DISABLE0_SET__ALL0      0x0
#define FAULT_DISABLE0_SET__ALL5A     0x0
#define FAULT_DISABLE0_SET__ALLA5     0x0

// Field in register : fault_disable0_set

#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__POS      0
#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__LEN      32
#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__MASK     0xFFFFFFFF
#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE0_SET__FAULT_DISABLE0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable0_clr

#define FAULT_DISABLE0_CLR__ADDR      0x1A0
#define FAULT_DISABLE0_CLR__RSTVAL    0x0
#define FAULT_DISABLE0_CLR__ALL1      0x0
#define FAULT_DISABLE0_CLR__ALL0      0x0
#define FAULT_DISABLE0_CLR__ALL5A     0x0
#define FAULT_DISABLE0_CLR__ALLA5     0x0

// Field in register : fault_disable0_clr

#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__POS      0
#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__LEN      32
#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__MASK     0xFFFFFFFF
#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE0_CLR__FAULT_DISABLE0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable1

#define FAULT_DISABLE1__ADDR      0x1A4
#define FAULT_DISABLE1__RSTVAL    0xFFFFFFFF
#define FAULT_DISABLE1__ALL1      0xFFFFFFFF
#define FAULT_DISABLE1__ALL0      0x0
#define FAULT_DISABLE1__ALL5A     0x5A5A5A5A
#define FAULT_DISABLE1__ALLA5     0xA5A5A5A5

// Field in register : fault_disable1

#define FAULT_DISABLE1__FAULT_DISABLE1__POS      0
#define FAULT_DISABLE1__FAULT_DISABLE1__LEN      32
#define FAULT_DISABLE1__FAULT_DISABLE1__MASK     0xFFFFFFFF
#define FAULT_DISABLE1__FAULT_DISABLE1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE1__FAULT_DISABLE1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE1__FAULT_DISABLE1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable1_set

#define FAULT_DISABLE1_SET__ADDR      0x1A8
#define FAULT_DISABLE1_SET__RSTVAL    0x0
#define FAULT_DISABLE1_SET__ALL1      0x0
#define FAULT_DISABLE1_SET__ALL0      0x0
#define FAULT_DISABLE1_SET__ALL5A     0x0
#define FAULT_DISABLE1_SET__ALLA5     0x0

// Field in register : fault_disable1_set

#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__POS      0
#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__LEN      32
#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__MASK     0xFFFFFFFF
#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE1_SET__FAULT_DISABLE1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable1_clr

#define FAULT_DISABLE1_CLR__ADDR      0x1AC
#define FAULT_DISABLE1_CLR__RSTVAL    0x0
#define FAULT_DISABLE1_CLR__ALL1      0x0
#define FAULT_DISABLE1_CLR__ALL0      0x0
#define FAULT_DISABLE1_CLR__ALL5A     0x0
#define FAULT_DISABLE1_CLR__ALLA5     0x0

// Field in register : fault_disable1_clr

#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__POS      0
#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__LEN      32
#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__MASK     0xFFFFFFFF
#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE1_CLR__FAULT_DISABLE1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable2

#define FAULT_DISABLE2__ADDR      0x1B0
#define FAULT_DISABLE2__RSTVAL    0xFFFFFFFF
#define FAULT_DISABLE2__ALL1      0xFFFFFFFF
#define FAULT_DISABLE2__ALL0      0x0
#define FAULT_DISABLE2__ALL5A     0x5A5A5A5A
#define FAULT_DISABLE2__ALLA5     0xA5A5A5A5

// Field in register : fault_disable2

#define FAULT_DISABLE2__FAULT_DISABLE2__POS      0
#define FAULT_DISABLE2__FAULT_DISABLE2__LEN      32
#define FAULT_DISABLE2__FAULT_DISABLE2__MASK     0xFFFFFFFF
#define FAULT_DISABLE2__FAULT_DISABLE2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE2__FAULT_DISABLE2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE2__FAULT_DISABLE2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable2_set

#define FAULT_DISABLE2_SET__ADDR      0x1B4
#define FAULT_DISABLE2_SET__RSTVAL    0x0
#define FAULT_DISABLE2_SET__ALL1      0x0
#define FAULT_DISABLE2_SET__ALL0      0x0
#define FAULT_DISABLE2_SET__ALL5A     0x0
#define FAULT_DISABLE2_SET__ALLA5     0x0

// Field in register : fault_disable2_set

#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__POS      0
#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__LEN      32
#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__MASK     0xFFFFFFFF
#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE2_SET__FAULT_DISABLE2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable2_clr

#define FAULT_DISABLE2_CLR__ADDR      0x1B8
#define FAULT_DISABLE2_CLR__RSTVAL    0x0
#define FAULT_DISABLE2_CLR__ALL1      0x0
#define FAULT_DISABLE2_CLR__ALL0      0x0
#define FAULT_DISABLE2_CLR__ALL5A     0x0
#define FAULT_DISABLE2_CLR__ALLA5     0x0

// Field in register : fault_disable2_clr

#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__POS      0
#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__LEN      32
#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__MASK     0xFFFFFFFF
#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE2_CLR__FAULT_DISABLE2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable3

#define FAULT_DISABLE3__ADDR      0x1BC
#define FAULT_DISABLE3__RSTVAL    0xFFFFFFFF
#define FAULT_DISABLE3__ALL1      0xFFFFFFFF
#define FAULT_DISABLE3__ALL0      0x0
#define FAULT_DISABLE3__ALL5A     0x5A5A5A5A
#define FAULT_DISABLE3__ALLA5     0xA5A5A5A5

// Field in register : fault_disable3

#define FAULT_DISABLE3__FAULT_DISABLE3__POS      0
#define FAULT_DISABLE3__FAULT_DISABLE3__LEN      32
#define FAULT_DISABLE3__FAULT_DISABLE3__MASK     0xFFFFFFFF
#define FAULT_DISABLE3__FAULT_DISABLE3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE3__FAULT_DISABLE3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE3__FAULT_DISABLE3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable3_set

#define FAULT_DISABLE3_SET__ADDR      0x1C0
#define FAULT_DISABLE3_SET__RSTVAL    0x0
#define FAULT_DISABLE3_SET__ALL1      0x0
#define FAULT_DISABLE3_SET__ALL0      0x0
#define FAULT_DISABLE3_SET__ALL5A     0x0
#define FAULT_DISABLE3_SET__ALLA5     0x0

// Field in register : fault_disable3_set

#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__POS      0
#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__LEN      32
#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__MASK     0xFFFFFFFF
#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE3_SET__FAULT_DISABLE3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_disable3_clr

#define FAULT_DISABLE3_CLR__ADDR      0x1C4
#define FAULT_DISABLE3_CLR__RSTVAL    0x0
#define FAULT_DISABLE3_CLR__ALL1      0x0
#define FAULT_DISABLE3_CLR__ALL0      0x0
#define FAULT_DISABLE3_CLR__ALL5A     0x0
#define FAULT_DISABLE3_CLR__ALLA5     0x0

// Field in register : fault_disable3_clr

#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__POS      0
#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__LEN      32
#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__MASK     0xFFFFFFFF
#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_DISABLE3_CLR__FAULT_DISABLE3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout0

#define FAULT_EOUT0__ADDR      0x1C8
#define FAULT_EOUT0__RSTVAL    0x0
#define FAULT_EOUT0__ALL1      0xFFFFFFFF
#define FAULT_EOUT0__ALL0      0x0
#define FAULT_EOUT0__ALL5A     0x5A5A5A5A
#define FAULT_EOUT0__ALLA5     0xA5A5A5A5

// Field in register : fault_eout0

#define FAULT_EOUT0__FAULT_EOUT0__POS      0
#define FAULT_EOUT0__FAULT_EOUT0__LEN      32
#define FAULT_EOUT0__FAULT_EOUT0__MASK     0xFFFFFFFF
#define FAULT_EOUT0__FAULT_EOUT0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT0__FAULT_EOUT0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT0__FAULT_EOUT0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout0_set

#define FAULT_EOUT0_SET__ADDR      0x1CC
#define FAULT_EOUT0_SET__RSTVAL    0x0
#define FAULT_EOUT0_SET__ALL1      0x0
#define FAULT_EOUT0_SET__ALL0      0x0
#define FAULT_EOUT0_SET__ALL5A     0x0
#define FAULT_EOUT0_SET__ALLA5     0x0

// Field in register : fault_eout0_set

#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__POS      0
#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__LEN      32
#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__MASK     0xFFFFFFFF
#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT0_SET__FAULT_EOUT0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout0_clr

#define FAULT_EOUT0_CLR__ADDR      0x1D0
#define FAULT_EOUT0_CLR__RSTVAL    0x0
#define FAULT_EOUT0_CLR__ALL1      0x0
#define FAULT_EOUT0_CLR__ALL0      0x0
#define FAULT_EOUT0_CLR__ALL5A     0x0
#define FAULT_EOUT0_CLR__ALLA5     0x0

// Field in register : fault_eout0_clr

#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__POS      0
#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__LEN      32
#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__MASK     0xFFFFFFFF
#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT0_CLR__FAULT_EOUT0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout1

#define FAULT_EOUT1__ADDR      0x1D4
#define FAULT_EOUT1__RSTVAL    0x0
#define FAULT_EOUT1__ALL1      0xFFFFFFFF
#define FAULT_EOUT1__ALL0      0x0
#define FAULT_EOUT1__ALL5A     0x5A5A5A5A
#define FAULT_EOUT1__ALLA5     0xA5A5A5A5

// Field in register : fault_eout1

#define FAULT_EOUT1__FAULT_EOUT1__POS      0
#define FAULT_EOUT1__FAULT_EOUT1__LEN      32
#define FAULT_EOUT1__FAULT_EOUT1__MASK     0xFFFFFFFF
#define FAULT_EOUT1__FAULT_EOUT1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT1__FAULT_EOUT1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT1__FAULT_EOUT1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout1_set

#define FAULT_EOUT1_SET__ADDR      0x1D8
#define FAULT_EOUT1_SET__RSTVAL    0x0
#define FAULT_EOUT1_SET__ALL1      0x0
#define FAULT_EOUT1_SET__ALL0      0x0
#define FAULT_EOUT1_SET__ALL5A     0x0
#define FAULT_EOUT1_SET__ALLA5     0x0

// Field in register : fault_eout1_set

#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__POS      0
#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__LEN      32
#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__MASK     0xFFFFFFFF
#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT1_SET__FAULT_EOUT1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout1_clr

#define FAULT_EOUT1_CLR__ADDR      0x1DC
#define FAULT_EOUT1_CLR__RSTVAL    0x0
#define FAULT_EOUT1_CLR__ALL1      0x0
#define FAULT_EOUT1_CLR__ALL0      0x0
#define FAULT_EOUT1_CLR__ALL5A     0x0
#define FAULT_EOUT1_CLR__ALLA5     0x0

// Field in register : fault_eout1_clr

#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__POS      0
#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__LEN      32
#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__MASK     0xFFFFFFFF
#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT1_CLR__FAULT_EOUT1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout2

#define FAULT_EOUT2__ADDR      0x1E0
#define FAULT_EOUT2__RSTVAL    0x0
#define FAULT_EOUT2__ALL1      0xFFFFFFFF
#define FAULT_EOUT2__ALL0      0x0
#define FAULT_EOUT2__ALL5A     0x5A5A5A5A
#define FAULT_EOUT2__ALLA5     0xA5A5A5A5

// Field in register : fault_eout2

#define FAULT_EOUT2__FAULT_EOUT2__POS      0
#define FAULT_EOUT2__FAULT_EOUT2__LEN      32
#define FAULT_EOUT2__FAULT_EOUT2__MASK     0xFFFFFFFF
#define FAULT_EOUT2__FAULT_EOUT2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT2__FAULT_EOUT2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT2__FAULT_EOUT2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout2_set

#define FAULT_EOUT2_SET__ADDR      0x1E4
#define FAULT_EOUT2_SET__RSTVAL    0x0
#define FAULT_EOUT2_SET__ALL1      0x0
#define FAULT_EOUT2_SET__ALL0      0x0
#define FAULT_EOUT2_SET__ALL5A     0x0
#define FAULT_EOUT2_SET__ALLA5     0x0

// Field in register : fault_eout2_set

#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__POS      0
#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__LEN      32
#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__MASK     0xFFFFFFFF
#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT2_SET__FAULT_EOUT2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout2_clr

#define FAULT_EOUT2_CLR__ADDR      0x1E8
#define FAULT_EOUT2_CLR__RSTVAL    0x0
#define FAULT_EOUT2_CLR__ALL1      0x0
#define FAULT_EOUT2_CLR__ALL0      0x0
#define FAULT_EOUT2_CLR__ALL5A     0x0
#define FAULT_EOUT2_CLR__ALLA5     0x0

// Field in register : fault_eout2_clr

#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__POS      0
#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__LEN      32
#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__MASK     0xFFFFFFFF
#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT2_CLR__FAULT_EOUT2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout3

#define FAULT_EOUT3__ADDR      0x1EC
#define FAULT_EOUT3__RSTVAL    0x0
#define FAULT_EOUT3__ALL1      0xFFFFFFFF
#define FAULT_EOUT3__ALL0      0x0
#define FAULT_EOUT3__ALL5A     0x5A5A5A5A
#define FAULT_EOUT3__ALLA5     0xA5A5A5A5

// Field in register : fault_eout3

#define FAULT_EOUT3__FAULT_EOUT3__POS      0
#define FAULT_EOUT3__FAULT_EOUT3__LEN      32
#define FAULT_EOUT3__FAULT_EOUT3__MASK     0xFFFFFFFF
#define FAULT_EOUT3__FAULT_EOUT3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT3__FAULT_EOUT3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT3__FAULT_EOUT3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout3_set

#define FAULT_EOUT3_SET__ADDR      0x1F0
#define FAULT_EOUT3_SET__RSTVAL    0x0
#define FAULT_EOUT3_SET__ALL1      0x0
#define FAULT_EOUT3_SET__ALL0      0x0
#define FAULT_EOUT3_SET__ALL5A     0x0
#define FAULT_EOUT3_SET__ALLA5     0x0

// Field in register : fault_eout3_set

#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__POS      0
#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__LEN      32
#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__MASK     0xFFFFFFFF
#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT3_SET__FAULT_EOUT3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_eout3_clr

#define FAULT_EOUT3_CLR__ADDR      0x1F4
#define FAULT_EOUT3_CLR__RSTVAL    0x0
#define FAULT_EOUT3_CLR__ALL1      0x0
#define FAULT_EOUT3_CLR__ALL0      0x0
#define FAULT_EOUT3_CLR__ALL5A     0x0
#define FAULT_EOUT3_CLR__ALLA5     0x0

// Field in register : fault_eout3_clr

#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__POS      0
#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__LEN      32
#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__MASK     0xFFFFFFFF
#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_EOUT3_CLR__FAULT_EOUT3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi0

#define FAULT_NMI0__ADDR      0x1F8
#define FAULT_NMI0__RSTVAL    0x0
#define FAULT_NMI0__ALL1      0xFFFFFFFF
#define FAULT_NMI0__ALL0      0x0
#define FAULT_NMI0__ALL5A     0x5A5A5A5A
#define FAULT_NMI0__ALLA5     0xA5A5A5A5

// Field in register : fault_nmi0

#define FAULT_NMI0__FAULT_NMI0__POS      0
#define FAULT_NMI0__FAULT_NMI0__LEN      32
#define FAULT_NMI0__FAULT_NMI0__MASK     0xFFFFFFFF
#define FAULT_NMI0__FAULT_NMI0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI0__FAULT_NMI0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI0__FAULT_NMI0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi0_set

#define FAULT_NMI0_SET__ADDR      0x1FC
#define FAULT_NMI0_SET__RSTVAL    0x0
#define FAULT_NMI0_SET__ALL1      0x0
#define FAULT_NMI0_SET__ALL0      0x0
#define FAULT_NMI0_SET__ALL5A     0x0
#define FAULT_NMI0_SET__ALLA5     0x0

// Field in register : fault_nmi0_set

#define FAULT_NMI0_SET__FAULT_NMI0_SET__POS      0
#define FAULT_NMI0_SET__FAULT_NMI0_SET__LEN      32
#define FAULT_NMI0_SET__FAULT_NMI0_SET__MASK     0xFFFFFFFF
#define FAULT_NMI0_SET__FAULT_NMI0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI0_SET__FAULT_NMI0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI0_SET__FAULT_NMI0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi0_clr

#define FAULT_NMI0_CLR__ADDR      0x200
#define FAULT_NMI0_CLR__RSTVAL    0x0
#define FAULT_NMI0_CLR__ALL1      0x0
#define FAULT_NMI0_CLR__ALL0      0x0
#define FAULT_NMI0_CLR__ALL5A     0x0
#define FAULT_NMI0_CLR__ALLA5     0x0

// Field in register : fault_nmi0_clr

#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__POS      0
#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__LEN      32
#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__MASK     0xFFFFFFFF
#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI0_CLR__FAULT_NMI0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi1

#define FAULT_NMI1__ADDR      0x204
#define FAULT_NMI1__RSTVAL    0x0
#define FAULT_NMI1__ALL1      0xFFFFFFFF
#define FAULT_NMI1__ALL0      0x0
#define FAULT_NMI1__ALL5A     0x5A5A5A5A
#define FAULT_NMI1__ALLA5     0xA5A5A5A5

// Field in register : fault_nmi1

#define FAULT_NMI1__FAULT_NMI1__POS      0
#define FAULT_NMI1__FAULT_NMI1__LEN      32
#define FAULT_NMI1__FAULT_NMI1__MASK     0xFFFFFFFF
#define FAULT_NMI1__FAULT_NMI1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI1__FAULT_NMI1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI1__FAULT_NMI1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi1_set

#define FAULT_NMI1_SET__ADDR      0x208
#define FAULT_NMI1_SET__RSTVAL    0x0
#define FAULT_NMI1_SET__ALL1      0x0
#define FAULT_NMI1_SET__ALL0      0x0
#define FAULT_NMI1_SET__ALL5A     0x0
#define FAULT_NMI1_SET__ALLA5     0x0

// Field in register : fault_nmi1_set

#define FAULT_NMI1_SET__FAULT_NMI1_SET__POS      0
#define FAULT_NMI1_SET__FAULT_NMI1_SET__LEN      32
#define FAULT_NMI1_SET__FAULT_NMI1_SET__MASK     0xFFFFFFFF
#define FAULT_NMI1_SET__FAULT_NMI1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI1_SET__FAULT_NMI1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI1_SET__FAULT_NMI1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi1_clr

#define FAULT_NMI1_CLR__ADDR      0x20C
#define FAULT_NMI1_CLR__RSTVAL    0x0
#define FAULT_NMI1_CLR__ALL1      0x0
#define FAULT_NMI1_CLR__ALL0      0x0
#define FAULT_NMI1_CLR__ALL5A     0x0
#define FAULT_NMI1_CLR__ALLA5     0x0

// Field in register : fault_nmi1_clr

#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__POS      0
#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__LEN      32
#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__MASK     0xFFFFFFFF
#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI1_CLR__FAULT_NMI1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi2

#define FAULT_NMI2__ADDR      0x210
#define FAULT_NMI2__RSTVAL    0x0
#define FAULT_NMI2__ALL1      0xFFFFFFFF
#define FAULT_NMI2__ALL0      0x0
#define FAULT_NMI2__ALL5A     0x5A5A5A5A
#define FAULT_NMI2__ALLA5     0xA5A5A5A5

// Field in register : fault_nmi2

#define FAULT_NMI2__FAULT_NMI2__POS      0
#define FAULT_NMI2__FAULT_NMI2__LEN      32
#define FAULT_NMI2__FAULT_NMI2__MASK     0xFFFFFFFF
#define FAULT_NMI2__FAULT_NMI2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI2__FAULT_NMI2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI2__FAULT_NMI2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi2_set

#define FAULT_NMI2_SET__ADDR      0x214
#define FAULT_NMI2_SET__RSTVAL    0x0
#define FAULT_NMI2_SET__ALL1      0x0
#define FAULT_NMI2_SET__ALL0      0x0
#define FAULT_NMI2_SET__ALL5A     0x0
#define FAULT_NMI2_SET__ALLA5     0x0

// Field in register : fault_nmi2_set

#define FAULT_NMI2_SET__FAULT_NMI2_SET__POS      0
#define FAULT_NMI2_SET__FAULT_NMI2_SET__LEN      32
#define FAULT_NMI2_SET__FAULT_NMI2_SET__MASK     0xFFFFFFFF
#define FAULT_NMI2_SET__FAULT_NMI2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI2_SET__FAULT_NMI2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI2_SET__FAULT_NMI2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi2_clr

#define FAULT_NMI2_CLR__ADDR      0x218
#define FAULT_NMI2_CLR__RSTVAL    0x0
#define FAULT_NMI2_CLR__ALL1      0x0
#define FAULT_NMI2_CLR__ALL0      0x0
#define FAULT_NMI2_CLR__ALL5A     0x0
#define FAULT_NMI2_CLR__ALLA5     0x0

// Field in register : fault_nmi2_clr

#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__POS      0
#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__LEN      32
#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__MASK     0xFFFFFFFF
#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI2_CLR__FAULT_NMI2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi3

#define FAULT_NMI3__ADDR      0x21C
#define FAULT_NMI3__RSTVAL    0x0
#define FAULT_NMI3__ALL1      0xFFFFFFFF
#define FAULT_NMI3__ALL0      0x0
#define FAULT_NMI3__ALL5A     0x5A5A5A5A
#define FAULT_NMI3__ALLA5     0xA5A5A5A5

// Field in register : fault_nmi3

#define FAULT_NMI3__FAULT_NMI3__POS      0
#define FAULT_NMI3__FAULT_NMI3__LEN      32
#define FAULT_NMI3__FAULT_NMI3__MASK     0xFFFFFFFF
#define FAULT_NMI3__FAULT_NMI3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI3__FAULT_NMI3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI3__FAULT_NMI3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi3_set

#define FAULT_NMI3_SET__ADDR      0x220
#define FAULT_NMI3_SET__RSTVAL    0x0
#define FAULT_NMI3_SET__ALL1      0x0
#define FAULT_NMI3_SET__ALL0      0x0
#define FAULT_NMI3_SET__ALL5A     0x0
#define FAULT_NMI3_SET__ALLA5     0x0

// Field in register : fault_nmi3_set

#define FAULT_NMI3_SET__FAULT_NMI3_SET__POS      0
#define FAULT_NMI3_SET__FAULT_NMI3_SET__LEN      32
#define FAULT_NMI3_SET__FAULT_NMI3_SET__MASK     0xFFFFFFFF
#define FAULT_NMI3_SET__FAULT_NMI3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI3_SET__FAULT_NMI3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI3_SET__FAULT_NMI3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_nmi3_clr

#define FAULT_NMI3_CLR__ADDR      0x224
#define FAULT_NMI3_CLR__RSTVAL    0x0
#define FAULT_NMI3_CLR__ALL1      0x0
#define FAULT_NMI3_CLR__ALL0      0x0
#define FAULT_NMI3_CLR__ALL5A     0x0
#define FAULT_NMI3_CLR__ALLA5     0x0

// Field in register : fault_nmi3_clr

#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__POS      0
#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__LEN      32
#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__MASK     0xFFFFFFFF
#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_NMI3_CLR__FAULT_NMI3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq0

#define FAULT_RSTQ0__ADDR      0x228
#define FAULT_RSTQ0__RSTVAL    0x0
#define FAULT_RSTQ0__ALL1      0xFFFFFFFF
#define FAULT_RSTQ0__ALL0      0x0
#define FAULT_RSTQ0__ALL5A     0x5A5A5A5A
#define FAULT_RSTQ0__ALLA5     0xA5A5A5A5

// Field in register : fault_rstq0

#define FAULT_RSTQ0__FAULT_RSTQ0__POS      0
#define FAULT_RSTQ0__FAULT_RSTQ0__LEN      32
#define FAULT_RSTQ0__FAULT_RSTQ0__MASK     0xFFFFFFFF
#define FAULT_RSTQ0__FAULT_RSTQ0__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ0__FAULT_RSTQ0__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ0__FAULT_RSTQ0__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq0_set

#define FAULT_RSTQ0_SET__ADDR      0x22C
#define FAULT_RSTQ0_SET__RSTVAL    0x0
#define FAULT_RSTQ0_SET__ALL1      0x0
#define FAULT_RSTQ0_SET__ALL0      0x0
#define FAULT_RSTQ0_SET__ALL5A     0x0
#define FAULT_RSTQ0_SET__ALLA5     0x0

// Field in register : fault_rstq0_set

#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__POS      0
#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__LEN      32
#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__MASK     0xFFFFFFFF
#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ0_SET__FAULT_RSTQ0_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq0_clr

#define FAULT_RSTQ0_CLR__ADDR      0x230
#define FAULT_RSTQ0_CLR__RSTVAL    0x0
#define FAULT_RSTQ0_CLR__ALL1      0x0
#define FAULT_RSTQ0_CLR__ALL0      0x0
#define FAULT_RSTQ0_CLR__ALL5A     0x0
#define FAULT_RSTQ0_CLR__ALLA5     0x0

// Field in register : fault_rstq0_clr

#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__POS      0
#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__LEN      32
#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__MASK     0xFFFFFFFF
#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ0_CLR__FAULT_RSTQ0_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq1

#define FAULT_RSTQ1__ADDR      0x234
#define FAULT_RSTQ1__RSTVAL    0x0
#define FAULT_RSTQ1__ALL1      0xFFFFFFFF
#define FAULT_RSTQ1__ALL0      0x0
#define FAULT_RSTQ1__ALL5A     0x5A5A5A5A
#define FAULT_RSTQ1__ALLA5     0xA5A5A5A5

// Field in register : fault_rstq1

#define FAULT_RSTQ1__FAULT_RSTQ1__POS      0
#define FAULT_RSTQ1__FAULT_RSTQ1__LEN      32
#define FAULT_RSTQ1__FAULT_RSTQ1__MASK     0xFFFFFFFF
#define FAULT_RSTQ1__FAULT_RSTQ1__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ1__FAULT_RSTQ1__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ1__FAULT_RSTQ1__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq1_set

#define FAULT_RSTQ1_SET__ADDR      0x238
#define FAULT_RSTQ1_SET__RSTVAL    0x0
#define FAULT_RSTQ1_SET__ALL1      0x0
#define FAULT_RSTQ1_SET__ALL0      0x0
#define FAULT_RSTQ1_SET__ALL5A     0x0
#define FAULT_RSTQ1_SET__ALLA5     0x0

// Field in register : fault_rstq1_set

#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__POS      0
#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__LEN      32
#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__MASK     0xFFFFFFFF
#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ1_SET__FAULT_RSTQ1_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq1_clr

#define FAULT_RSTQ1_CLR__ADDR      0x23C
#define FAULT_RSTQ1_CLR__RSTVAL    0x0
#define FAULT_RSTQ1_CLR__ALL1      0x0
#define FAULT_RSTQ1_CLR__ALL0      0x0
#define FAULT_RSTQ1_CLR__ALL5A     0x0
#define FAULT_RSTQ1_CLR__ALLA5     0x0

// Field in register : fault_rstq1_clr

#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__POS      0
#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__LEN      32
#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__MASK     0xFFFFFFFF
#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ1_CLR__FAULT_RSTQ1_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq2

#define FAULT_RSTQ2__ADDR      0x240
#define FAULT_RSTQ2__RSTVAL    0x0
#define FAULT_RSTQ2__ALL1      0xFFFFFFFF
#define FAULT_RSTQ2__ALL0      0x0
#define FAULT_RSTQ2__ALL5A     0x5A5A5A5A
#define FAULT_RSTQ2__ALLA5     0xA5A5A5A5

// Field in register : fault_rstq2

#define FAULT_RSTQ2__FAULT_RSTQ2__POS      0
#define FAULT_RSTQ2__FAULT_RSTQ2__LEN      32
#define FAULT_RSTQ2__FAULT_RSTQ2__MASK     0xFFFFFFFF
#define FAULT_RSTQ2__FAULT_RSTQ2__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ2__FAULT_RSTQ2__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ2__FAULT_RSTQ2__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq2_set

#define FAULT_RSTQ2_SET__ADDR      0x244
#define FAULT_RSTQ2_SET__RSTVAL    0x0
#define FAULT_RSTQ2_SET__ALL1      0x0
#define FAULT_RSTQ2_SET__ALL0      0x0
#define FAULT_RSTQ2_SET__ALL5A     0x0
#define FAULT_RSTQ2_SET__ALLA5     0x0

// Field in register : fault_rstq2_set

#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__POS      0
#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__LEN      32
#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__MASK     0xFFFFFFFF
#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ2_SET__FAULT_RSTQ2_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq2_clr

#define FAULT_RSTQ2_CLR__ADDR      0x248
#define FAULT_RSTQ2_CLR__RSTVAL    0x0
#define FAULT_RSTQ2_CLR__ALL1      0x0
#define FAULT_RSTQ2_CLR__ALL0      0x0
#define FAULT_RSTQ2_CLR__ALL5A     0x0
#define FAULT_RSTQ2_CLR__ALLA5     0x0

// Field in register : fault_rstq2_clr

#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__POS      0
#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__LEN      32
#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__MASK     0xFFFFFFFF
#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ2_CLR__FAULT_RSTQ2_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq3

#define FAULT_RSTQ3__ADDR      0x24C
#define FAULT_RSTQ3__RSTVAL    0x0
#define FAULT_RSTQ3__ALL1      0xFFFFFFFF
#define FAULT_RSTQ3__ALL0      0x0
#define FAULT_RSTQ3__ALL5A     0x5A5A5A5A
#define FAULT_RSTQ3__ALLA5     0xA5A5A5A5

// Field in register : fault_rstq3

#define FAULT_RSTQ3__FAULT_RSTQ3__POS      0
#define FAULT_RSTQ3__FAULT_RSTQ3__LEN      32
#define FAULT_RSTQ3__FAULT_RSTQ3__MASK     0xFFFFFFFF
#define FAULT_RSTQ3__FAULT_RSTQ3__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ3__FAULT_RSTQ3__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ3__FAULT_RSTQ3__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq3_set

#define FAULT_RSTQ3_SET__ADDR      0x250
#define FAULT_RSTQ3_SET__RSTVAL    0x0
#define FAULT_RSTQ3_SET__ALL1      0x0
#define FAULT_RSTQ3_SET__ALL0      0x0
#define FAULT_RSTQ3_SET__ALL5A     0x0
#define FAULT_RSTQ3_SET__ALLA5     0x0

// Field in register : fault_rstq3_set

#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__POS      0
#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__LEN      32
#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__MASK     0xFFFFFFFF
#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ3_SET__FAULT_RSTQ3_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fault_rstq3_clr

#define FAULT_RSTQ3_CLR__ADDR      0x254
#define FAULT_RSTQ3_CLR__RSTVAL    0x0
#define FAULT_RSTQ3_CLR__ALL1      0x0
#define FAULT_RSTQ3_CLR__ALL0      0x0
#define FAULT_RSTQ3_CLR__ALL5A     0x0
#define FAULT_RSTQ3_CLR__ALLA5     0x0

// Field in register : fault_rstq3_clr

#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__POS      0
#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__LEN      32
#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__MASK     0xFFFFFFFF
#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FAULT_RSTQ3_CLR__FAULT_RSTQ3_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : alarm_to

#define ALARM_TO__ADDR      0x258
#define ALARM_TO__RSTVAL    0x2
#define ALARM_TO__ALL1      0xFFFFFFFF
#define ALARM_TO__ALL0      0x0
#define ALARM_TO__ALL5A     0x5A5A5A5A
#define ALARM_TO__ALLA5     0xA5A5A5A5

// Field in register : alarm_to

#define ALARM_TO__ALARM_TIMEOUT_VALUE__POS      0
#define ALARM_TO__ALARM_TIMEOUT_VALUE__LEN      32
#define ALARM_TO__ALARM_TIMEOUT_VALUE__MASK     0xFFFFFFFF
#define ALARM_TO__ALARM_TIMEOUT_VALUE__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define ALARM_TO__ALARM_TIMEOUT_VALUE__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define ALARM_TO__ALARM_TIMEOUT_VALUE__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : alarm_to_set

#define ALARM_TO_SET__ADDR      0x25C
#define ALARM_TO_SET__RSTVAL    0x0
#define ALARM_TO_SET__ALL1      0x0
#define ALARM_TO_SET__ALL0      0x0
#define ALARM_TO_SET__ALL5A     0x0
#define ALARM_TO_SET__ALLA5     0x0

// Field in register : alarm_to_set

#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__POS      0
#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__LEN      32
#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__MASK     0xFFFFFFFF
#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define ALARM_TO_SET__ALARM_TIMEOUT_VALUE_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : alarm_to_clr

#define ALARM_TO_CLR__ADDR      0x260
#define ALARM_TO_CLR__RSTVAL    0x0
#define ALARM_TO_CLR__ALL1      0x0
#define ALARM_TO_CLR__ALL0      0x0
#define ALARM_TO_CLR__ALL5A     0x0
#define ALARM_TO_CLR__ALLA5     0x0

// Field in register : alarm_to_clr

#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__POS      0
#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__LEN      32
#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__MASK     0xFFFFFFFF
#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define ALARM_TO_CLR__ALARM_TIMEOUT_VALUE_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : eout

#define EOUT__ADDR      0x264
#define EOUT__RSTVAL    0x140
#define EOUT__ALL1      0x3FFFFFF
#define EOUT__ALL0      0x0
#define EOUT__ALL5A     0x25A5A5A
#define EOUT__ALLA5     0x1A5A5A5

// Field in register : eout

#define EOUT__EOUT_TIMER_VAL__POS      6
#define EOUT__EOUT_TIMER_VAL__LEN      20
#define EOUT__EOUT_TIMER_VAL__MASK     0x03FFFFC0
#define EOUT__EOUT_TIMER_VAL__VAL(w)   (((w) & 0x03FFFFC0U) >> 6U)
#define EOUT__EOUT_TIMER_VAL__SET(w)   w |= ( 0xFFFFF << 6)
#define EOUT__EOUT_TIMER_VAL__CLR(w)   w &= ~( 0xFFFFF << 6)

#define EOUT__EOUT_FAST_LOW__POS      5
#define EOUT__EOUT_FAST_LOW__LEN      1
#define EOUT__EOUT_FAST_LOW__MASK     0x00000020
#define EOUT__EOUT_FAST_LOW__VAL(w)   (((w) & 0x00000020U) >> 5U)
#define EOUT__EOUT_FAST_LOW__SET(w)   w |= ( 0x1 << 5)
#define EOUT__EOUT_FAST_LOW__CLR(w)   w &= ~( 0x1 << 5)

#define EOUT__EOUT_ALL_LOW__POS      4
#define EOUT__EOUT_ALL_LOW__LEN      1
#define EOUT__EOUT_ALL_LOW__MASK     0x00000010
#define EOUT__EOUT_ALL_LOW__VAL(w)   (((w) & 0x00000010U) >> 4U)
#define EOUT__EOUT_ALL_LOW__SET(w)   w |= ( 0x1 << 4)
#define EOUT__EOUT_ALL_LOW__CLR(w)   w &= ~( 0x1 << 4)

#define EOUT__EOUT_REVERSAL__POS      3
#define EOUT__EOUT_REVERSAL__LEN      1
#define EOUT__EOUT_REVERSAL__MASK     0x00000008
#define EOUT__EOUT_REVERSAL__VAL(w)   (((w) & 0x00000008U) >> 3U)
#define EOUT__EOUT_REVERSAL__SET(w)   w |= ( 0x1 << 3)
#define EOUT__EOUT_REVERSAL__CLR(w)   w &= ~( 0x1 << 3)

#define EOUT__EOUT_PROT__POS      1
#define EOUT__EOUT_PROT__LEN      2
#define EOUT__EOUT_PROT__MASK     0x00000006
#define EOUT__EOUT_PROT__VAL(w)   (((w) & 0x00000006U) >> 1U)
#define EOUT__EOUT_PROT__SET(w)   w |= ( 0x3 << 1)
#define EOUT__EOUT_PROT__CLR(w)   w &= ~( 0x3 << 1)

#define EOUT__EOUT_OPEN__POS      0
#define EOUT__EOUT_OPEN__LEN      1
#define EOUT__EOUT_OPEN__MASK     0x00000001
#define EOUT__EOUT_OPEN__VAL(w)   (((w) & 0x00000001U) >> 0U)
#define EOUT__EOUT_OPEN__SET(w)   w |= ( 0x1 << 0)
#define EOUT__EOUT_OPEN__CLR(w)   w &= ~( 0x1 << 0)

// Register : eout_set

#define EOUT_SET__ADDR      0x268
#define EOUT_SET__RSTVAL    0x0
#define EOUT_SET__ALL1      0x0
#define EOUT_SET__ALL0      0x0
#define EOUT_SET__ALL5A     0x0
#define EOUT_SET__ALLA5     0x0

// Field in register : eout_set

#define EOUT_SET__EOUT_TIMER_VAL_SET__POS      6
#define EOUT_SET__EOUT_TIMER_VAL_SET__LEN      20
#define EOUT_SET__EOUT_TIMER_VAL_SET__MASK     0x03FFFFC0
#define EOUT_SET__EOUT_TIMER_VAL_SET__VAL(w)   (((w) & 0x03FFFFC0) >> 6)
#define EOUT_SET__EOUT_TIMER_VAL_SET__SET(w)   w |= ( 0xFFFFF << 6)
#define EOUT_SET__EOUT_TIMER_VAL_SET__CLR(w)   w &= ~( 0xFFFFF << 6)

#define EOUT_SET__EOUT_FAST_LOW_SET__POS      5
#define EOUT_SET__EOUT_FAST_LOW_SET__LEN      1
#define EOUT_SET__EOUT_FAST_LOW_SET__MASK     0x00000020
#define EOUT_SET__EOUT_FAST_LOW_SET__VAL(w)   (((w) & 0x00000020) >> 5)
#define EOUT_SET__EOUT_FAST_LOW_SET__SET(w)   w |= ( 0x1 << 5)
#define EOUT_SET__EOUT_FAST_LOW_SET__CLR(w)   w &= ~( 0x1 << 5)

#define EOUT_SET__EOUT_ALL_LOW_SET__POS      4
#define EOUT_SET__EOUT_ALL_LOW_SET__LEN      1
#define EOUT_SET__EOUT_ALL_LOW_SET__MASK     0x00000010
#define EOUT_SET__EOUT_ALL_LOW_SET__VAL(w)   (((w) & 0x00000010) >> 4)
#define EOUT_SET__EOUT_ALL_LOW_SET__SET(w)   w |= ( 0x1 << 4)
#define EOUT_SET__EOUT_ALL_LOW_SET__CLR(w)   w &= ~( 0x1 << 4)

#define EOUT_SET__EOUT_REVERSAL_SET__POS      3
#define EOUT_SET__EOUT_REVERSAL_SET__LEN      1
#define EOUT_SET__EOUT_REVERSAL_SET__MASK     0x00000008
#define EOUT_SET__EOUT_REVERSAL_SET__VAL(w)   (((w) & 0x00000008) >> 3)
#define EOUT_SET__EOUT_REVERSAL_SET__SET(w)   w |= ( 0x1 << 3)
#define EOUT_SET__EOUT_REVERSAL_SET__CLR(w)   w &= ~( 0x1 << 3)

#define EOUT_SET__EOUT_PROT_SET__POS      1
#define EOUT_SET__EOUT_PROT_SET__LEN      2
#define EOUT_SET__EOUT_PROT_SET__MASK     0x00000006
#define EOUT_SET__EOUT_PROT_SET__VAL(w)   (((w) & 0x00000006) >> 1)
#define EOUT_SET__EOUT_PROT_SET__SET(w)   w |= ( 0x3 << 1)
#define EOUT_SET__EOUT_PROT_SET__CLR(w)   w &= ~( 0x3 << 1)

#define EOUT_SET__EOUT_OPEN_SET__POS      0
#define EOUT_SET__EOUT_OPEN_SET__LEN      1
#define EOUT_SET__EOUT_OPEN_SET__MASK     0x00000001
#define EOUT_SET__EOUT_OPEN_SET__VAL(w)   (((w) & 0x00000001) >> 0)
#define EOUT_SET__EOUT_OPEN_SET__SET(w)   w |= ( 0x1 << 0)
#define EOUT_SET__EOUT_OPEN_SET__CLR(w)   w &= ~( 0x1 << 0)

// Register : eout_clr

#define EOUT_CLR__ADDR      0x26C
#define EOUT_CLR__RSTVAL    0x0
#define EOUT_CLR__ALL1      0x0
#define EOUT_CLR__ALL0      0x0
#define EOUT_CLR__ALL5A     0x0
#define EOUT_CLR__ALLA5     0x0

// Field in register : eout_clr

#define EOUT_CLR__EOUT_TIMER_VAL_CLR__POS      6
#define EOUT_CLR__EOUT_TIMER_VAL_CLR__LEN      20
#define EOUT_CLR__EOUT_TIMER_VAL_CLR__MASK     0x03FFFFC0
#define EOUT_CLR__EOUT_TIMER_VAL_CLR__VAL(w)   (((w) & 0x03FFFFC0) >> 6)
#define EOUT_CLR__EOUT_TIMER_VAL_CLR__SET(w)   w |= ( 0xFFFFF << 6)
#define EOUT_CLR__EOUT_TIMER_VAL_CLR__CLR(w)   w &= ~( 0xFFFFF << 6)

#define EOUT_CLR__EOUT_FAST_LOW_CLR__POS      5
#define EOUT_CLR__EOUT_FAST_LOW_CLR__LEN      1
#define EOUT_CLR__EOUT_FAST_LOW_CLR__MASK     0x00000020
#define EOUT_CLR__EOUT_FAST_LOW_CLR__VAL(w)   (((w) & 0x00000020) >> 5)
#define EOUT_CLR__EOUT_FAST_LOW_CLR__SET(w)   w |= ( 0x1 << 5)
#define EOUT_CLR__EOUT_FAST_LOW_CLR__CLR(w)   w &= ~( 0x1 << 5)

#define EOUT_CLR__EOUT_ALL_LOW_CLR__POS      4
#define EOUT_CLR__EOUT_ALL_LOW_CLR__LEN      1
#define EOUT_CLR__EOUT_ALL_LOW_CLR__MASK     0x00000010
#define EOUT_CLR__EOUT_ALL_LOW_CLR__VAL(w)   (((w) & 0x00000010) >> 4)
#define EOUT_CLR__EOUT_ALL_LOW_CLR__SET(w)   w |= ( 0x1 << 4)
#define EOUT_CLR__EOUT_ALL_LOW_CLR__CLR(w)   w &= ~( 0x1 << 4)

#define EOUT_CLR__EOUT_REVERSAL_CLR__POS      3
#define EOUT_CLR__EOUT_REVERSAL_CLR__LEN      1
#define EOUT_CLR__EOUT_REVERSAL_CLR__MASK     0x00000008
#define EOUT_CLR__EOUT_REVERSAL_CLR__VAL(w)   (((w) & 0x00000008) >> 3)
#define EOUT_CLR__EOUT_REVERSAL_CLR__SET(w)   w |= ( 0x1 << 3)
#define EOUT_CLR__EOUT_REVERSAL_CLR__CLR(w)   w &= ~( 0x1 << 3)

#define EOUT_CLR__EOUT_PROT_CLR__POS      1
#define EOUT_CLR__EOUT_PROT_CLR__LEN      2
#define EOUT_CLR__EOUT_PROT_CLR__MASK     0x00000006
#define EOUT_CLR__EOUT_PROT_CLR__VAL(w)   (((w) & 0x00000006) >> 1)
#define EOUT_CLR__EOUT_PROT_CLR__SET(w)   w |= ( 0x3 << 1)
#define EOUT_CLR__EOUT_PROT_CLR__CLR(w)   w &= ~( 0x3 << 1)

#define EOUT_CLR__EOUT_OPEN_CLR__POS      0
#define EOUT_CLR__EOUT_OPEN_CLR__LEN      1
#define EOUT_CLR__EOUT_OPEN_CLR__MASK     0x00000001
#define EOUT_CLR__EOUT_OPEN_CLR__VAL(w)   (((w) & 0x00000001) >> 0)
#define EOUT_CLR__EOUT_OPEN_CLR__SET(w)   w |= ( 0x1 << 0)
#define EOUT_CLR__EOUT_OPEN_CLR__CLR(w)   w &= ~( 0x1 << 0)

// Register : fosu_timer_max_f0

#define FOSU_TIMER_MAX_F0__ADDR      0x270
#define FOSU_TIMER_MAX_F0__RSTVAL    0x2
#define FOSU_TIMER_MAX_F0__ALL1      0xFFFFFFFF
#define FOSU_TIMER_MAX_F0__ALL0      0x0
#define FOSU_TIMER_MAX_F0__ALL5A     0x5A5A5A5A
#define FOSU_TIMER_MAX_F0__ALLA5     0xA5A5A5A5

// Field in register : fosu_timer_max_f0

#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__POS      0
#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__LEN      32
#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F0__TIMER_MAX_LOW__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_max_f0_set

#define FOSU_TIMER_MAX_F0_SET__ADDR      0x274
#define FOSU_TIMER_MAX_F0_SET__RSTVAL    0x0
#define FOSU_TIMER_MAX_F0_SET__ALL1      0x0
#define FOSU_TIMER_MAX_F0_SET__ALL0      0x0
#define FOSU_TIMER_MAX_F0_SET__ALL5A     0x0
#define FOSU_TIMER_MAX_F0_SET__ALLA5     0x0

// Field in register : fosu_timer_max_f0_set

#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__POS      0
#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__LEN      32
#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F0_SET__TIMER_MAX_LOW_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_max_f0_clr

#define FOSU_TIMER_MAX_F0_CLR__ADDR      0x278
#define FOSU_TIMER_MAX_F0_CLR__RSTVAL    0x0
#define FOSU_TIMER_MAX_F0_CLR__ALL1      0x0
#define FOSU_TIMER_MAX_F0_CLR__ALL0      0x0
#define FOSU_TIMER_MAX_F0_CLR__ALL5A     0x0
#define FOSU_TIMER_MAX_F0_CLR__ALLA5     0x0

// Field in register : fosu_timer_max_f0_clr

#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__POS      0
#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__LEN      32
#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F0_CLR__TIMER_MAX_LOW_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_max_f1

#define FOSU_TIMER_MAX_F1__ADDR      0x27C
#define FOSU_TIMER_MAX_F1__RSTVAL    0x0
#define FOSU_TIMER_MAX_F1__ALL1      0xFFFFFFFF
#define FOSU_TIMER_MAX_F1__ALL0      0x0
#define FOSU_TIMER_MAX_F1__ALL5A     0x5A5A5A5A
#define FOSU_TIMER_MAX_F1__ALLA5     0xA5A5A5A5

// Field in register : fosu_timer_max_f1

#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__POS      0
#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__LEN      32
#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F1__TIMER_MAX_HIGH__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_max_f1_set

#define FOSU_TIMER_MAX_F1_SET__ADDR      0x280
#define FOSU_TIMER_MAX_F1_SET__RSTVAL    0x0
#define FOSU_TIMER_MAX_F1_SET__ALL1      0x0
#define FOSU_TIMER_MAX_F1_SET__ALL0      0x0
#define FOSU_TIMER_MAX_F1_SET__ALL5A     0x0
#define FOSU_TIMER_MAX_F1_SET__ALLA5     0x0

// Field in register : fosu_timer_max_f1_set

#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__POS      0
#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__LEN      32
#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F1_SET__TIMER_MAX_HIGH_SET__CLR(w)   w &= ~( 0xFFFFFFFF << 0)

// Register : fosu_timer_max_f1_clr

#define FOSU_TIMER_MAX_F1_CLR__ADDR      0x284
#define FOSU_TIMER_MAX_F1_CLR__RSTVAL    0x0
#define FOSU_TIMER_MAX_F1_CLR__ALL1      0x0
#define FOSU_TIMER_MAX_F1_CLR__ALL0      0x0
#define FOSU_TIMER_MAX_F1_CLR__ALL5A     0x0
#define FOSU_TIMER_MAX_F1_CLR__ALLA5     0x0

// Field in register : fosu_timer_max_f1_clr

#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__POS      0
#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__LEN      32
#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__MASK     0xFFFFFFFF
#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__VAL(w)   (((w) & 0xFFFFFFFF) >> 0)
#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__SET(w)   w |= ( 0xFFFFFFFF << 0)
#define FOSU_TIMER_MAX_F1_CLR__TIMER_MAX_HIGH_CLR__CLR(w)   w &= ~( 0xFFFFFFFF << 0)


#endif  /* #if !defined(M57_FCU_H_) */
