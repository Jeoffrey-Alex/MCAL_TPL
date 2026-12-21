
#ifndef DMA_STL_H_
#define DMA_STL_H_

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
 * @brief Initializes the DMA self-test library (STL).
 *
 * This function registers the periodic readback functions with the diagnostic module.
 * It also enables and registers the lockstep and fault irq of DMA.
 *
 * @return Std_ReturnType
 *		   - E_OK: Initialization successful.
 *		   - E_NOT_OK: Initialization failed.
 */
Std_ReturnType Dma_Stl_Init(void);

/**
 * @brief Deinitializes the DMA self-test library (STL).
 *
 * This function disable lockstep and fault irq of DMA.
 *
 * @return none
 */
void Dma_Stl_DeInit(void);

/**
 * @brief This function dma module Write-Rback check implementation.
 *
 * @param set_addr The address to which the value should be written.
 * @param set_val The value to be written to the specified address.
 *
 */
void Dma_Stl_Wrback_Check(uint32 set_addr, uint32 set_val);
void Dma_Stl_Startup_Error(uint32 status);
void Dma_Stl_Chan_HSK_Timeout(uint32 chn_status);
void Dma_Stl_Resp_Error(uint32 resp_err_status);

#ifdef __cplusplus
}
#endif
#endif  /* DMA_STL_H_ */
