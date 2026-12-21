
#ifndef AXDMA_STL_H_
#define AXDMA_STL_H_

#ifdef __cplusplus
extern "C"
{
#endif



/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief Initializes the AXDMA self-test library (STL).
 *
 * This function registers the periodic readback functions with the diagnostic module.
 * It also enables and registers the lockstep and fault irq of AXDMA.
 *
 * @return Std_ReturnType
 *		   - E_OK: Initialization successful.
 *		   - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Axdma_Stl_Init(void);

/**
 * @brief Deinitializes the AXDMA self-test library (STL).
 *
 * This function disable lockstep and fault irq of AXDMA.
 *
 * @return none
 */
void Axdma_Stl_DeInit(void);

/**
 * @brief This function dma module Write-Rback check implementation.
 *
 * @param set_addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Axdma_Stl_Wrback_Check(uint32 set_addr, uint32 set_val);
void Axdma_Stl_Irq_Error(uint32 irq_status);

#ifdef __cplusplus
}
#endif
#endif  /* AXDMA_STL_H_ */
