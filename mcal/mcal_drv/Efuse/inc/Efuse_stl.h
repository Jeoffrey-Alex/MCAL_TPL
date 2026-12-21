
#ifndef EFUSE_STL_H_
#define EFUSE_STL_H_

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
 * @brief Initializes the EFUSE self-test library (STL).
 *
 * This function registers the Efuse FCU 
 *
 * @return null
 */
void Efuse_StlInit(void);

#ifdef __cplusplus
}
#endif
#endif  /* EFUSE_STL_H_ */
