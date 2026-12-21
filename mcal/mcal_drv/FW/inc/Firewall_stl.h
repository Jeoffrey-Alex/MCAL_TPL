
#ifndef FIREWALL_STL_H_
#define FIREWALL_STL_H_

#ifdef __cplusplus
extern "C"
{
#endif



/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
#define BIT_ILLEGAL_WR_ALARM                    (1U << 0)
#define BIT_ILLEGAL_RD_ALARM                    (1U << 1)
#define BIT_UNRECOGNIZED_MASTER_ID              (1U << 2)
#define BIT_DUPLICATED_SW_PROGRAM_MASTER_ID     (1U << 3)

/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief Initializes the Firewall self-test library (STL).
 *
 * This function registers the Firewall FCU 
 *
 * @return null
 */
void Firewall_StlInit(Firewall_CallbackType callback);
#ifdef __cplusplus
}
#endif
#endif  /* FIREWALL_STL_H_ */