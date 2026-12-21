
/**
 *  \file     Adc_Priv.h
 *
 *  \brief    This file contains the common declarations and macros used across
 *            all the ADC MCAL driver files.
 *
 */

#ifndef ADC_PRIV_H_
#define ADC_PRIV_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "SchM_Adc.h"
#include "Adc_Utils.h"
#include "Det.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/** \brief Pre-declaration for HW unit object */
typedef struct Adc_HwUnitObjType_t Adc_HwUnitObjType;

/* ========================================================================== */
/*                         Structures and Enums                               */
/* ========================================================================== */

/**
 *  \brief ADC Channel object structure.
 */
typedef struct
{
    Adc_ValueGroupType     *chResultBufPtr;
    /**< Result buffer pointer - fixed for a channel */
    Adc_ValueGroupType     *curResultBufPtr;
    /**< Current result buffer pointer */
    Adc_StreamNumSampleType curNumSamples;
    /**< Current number of samples read */
} Adc_ChannelObjType;

/**
 *  \brief ADC Group object structure.
 */
typedef struct
{
    Adc_GroupConfigType groupCfg;
    /**< ADC group config passed during init */
    Adc_StatusType      groupStatus;
    /**< ADC group result/status */
    uint32              isExplicitStopMode;
    /**< Determines whether the group stops implicitly or has to be stopped
     *   by the user */
    uint32              isNotifyOn;
    /**< Flag to enable or disable group notify function */
    const Adc_ValueGroupType *resultBufPtr;
    /**< Result buffer pointer - fixed for a group */
    Adc_HwUnitObjType  *hwUnitObj;
    /**< ADC HW unit object as ID and array index may not be same.
     *   This is used for easy de-referencing */

    Adc_UtilsNode       nodeObj;
    /**< Node object used for node memory to be used in link list */

    uint32              validSampleCount;
    /**< Number of valid samples - incremented after conversion of all
     *   channels in the group */
    uint32              curCh;
    /**< Current channel to read and store the converted value */
    Adc_ChannelObjType  chObj[ADC_NUM_CHANNEL];
    /**< Channel specific parameters */
} Adc_GroupObjType;

/**
 *  \brief ADC Hardware unit object structure.
 */
struct Adc_HwUnitObjType_t
{
    Adc_HwUnitConfigType hwUnitCfg;
    /**< ADC HW unit config passed during init */
    Adc_UtilsLinkListObj groupList;
    /**< Group link list per hardware */
    Adc_GroupObjType    *curGroupObj;
    /**< When hardware is busy, this points to the current group that is in
     *   progress. When hardware is idle, this will be NULL */
};

/**
 *  \brief ADC driver object structure.
 */
typedef struct
{
    uint8             maxGroup;
    /**< Maximum number of group
     *   Should not be more than ADC_MAX_GROUP */
    uint8             maxHwUnit;
    /**< Maximum number of HW unit
     *   Should not be more than ADC_MAX_HW_UNIT */
    /**< ADC group objects */
    Adc_HwUnitObjType hwUnitObj[ADC_MAX_HW_UNIT];
    Adc_GroupObjType  groupObj[ADC_MAX_GROUP];
    /**< ADC hw unit objects */
} Adc_DriverObjType;

extern Adc_DriverObjType Adc_DrvObj;

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

void Adc_hwUnitInit(Adc_HwUnitObjType *hwUnitObj);
void Adc_hwUnitDeInit(Adc_HwUnitObjType *hwUnitObj);

Std_ReturnType Adc_startGroup(Adc_GroupObjType *groupObj);
void Adc_stopGroup(Adc_GroupObjType *groupObj);
void Adc_UpdateGroup(Adc_GroupObjType *groupObj, Adc_ValueGroupType * DataBufferPtr);

Adc_HwUnitObjType *Adc_getHwUnitObj(Adc_HWUnitType HWUnit);
void Adc_resetDrvObj(Adc_DriverObjType *drvObj);
void Adc_copyConfig(Adc_DriverObjType *drvObj, const Adc_ConfigType *cfgPtr);
uint32 Adc_checkHwUnitObj(const Adc_ConfigType *cfgPtr);

#if (STD_ON == ADC_DEV_ERROR_DETECT)
void Adc_reportDetError(uint8 apiId, uint8 errorId);
#endif  /* #if (STD_ON == ADC_DEV_ERROR_DETECT) */
void Adc_reportDetRuntimeError(uint8 apiId, uint8 errorId);

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef ADC_PRIV_H_ */
