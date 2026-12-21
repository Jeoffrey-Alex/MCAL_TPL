
/**
 *  \file Adc_Utils.h
 *
 *  \brief ADC utility functions header file
 *  This file declares the functions required to create, add and remove nodes.
 *
 */

#ifndef ADC_UTILS_H_
#define ADC_UTILS_H_

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                         Structure Declarations                             */
/* ========================================================================== */

/**< \brief Typedef for Node structure. */
typedef struct Adc_UtilsNode_t Adc_UtilsNode;

/**
 *  struct Adc_UtilsNode_t
 *  \brief Self referential structure for double link list.
 */
struct Adc_UtilsNode_t
{
    Adc_UtilsNode        *next;
    /**< Pointer to the next node. */
    Adc_UtilsNode        *prev;
    /**< Pointer to the previous node. */
    void                 *data;
    /**< Node data pointer. */
    Adc_GroupPriorityType priority;
    /**< Priority of the node. Used for priority based linked list. */
};

/**
 *  struct Adc_UtilsLinkListObj
 *  \brief Structure to the link list object information.
 */
typedef struct
{
    Adc_UtilsNode *headNode;
    /**< Head node reference pointer */
    Adc_UtilsNode *tailNode;
    /**< Tail node reference pointer */
} Adc_UtilsLinkListObj;

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

/**
 *  \brief Init a link list object.
 *
 *  \param llobj            Link list object.
 */
void Adc_utilsInitLinkList(Adc_UtilsLinkListObj *llobj);

/**
 *  \brief De-init a link list object.
 *
 *  \param llobj            Link list object.
 */
void Adc_utilsDeInitLinkList(Adc_UtilsLinkListObj *llobj);

/**
 *  \brief Links a node to the linked list.
 *  The memory to the node object should be allocated by the caller. This
 *  is used for link list with priority.
 *
 *  \param llobj            Link list object.
 *  \param node             Node object pointer used for linking.
 *  \param data             Data pointer to add to node.
 *  \param priority         Priority of the node used for priority based
 *                          addition of nodes. Priority is in ascending order
 *                          of the value. So 0 is the lowest priority and is
 *                          added to the bottom of the node.
 *                          Nodes with the same priority are always added to
 *                          the bottom of the existing nodes with same
 *                          priority.
 *                          For non-priority based modes, this parameter
 *                          is ignored and could be set to 0.
 */
void Adc_utilsLinkNodePri(Adc_UtilsLinkListObj *llobj,
                          Adc_UtilsNode        *node,
                          void                 *data,
                          Adc_GroupPriorityType priority);

/**
 *  \brief Unlinks the node from the list. Used for the priority link lists.
 *
 *  \param llobj            Link list object.
 *  \param node             Node pointer to be unlinked from the list.
 */
void Adc_utilsUnLinkNodePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node);

/**
 *  \brief Initialize the node object with default value.
 *
 *  \param node             Node pointer to initialize.
 */
void Adc_utilsInitNodeObject(Adc_UtilsNode *node);

/**
 *  \brief                  Returns the reference to the head node. This does
 *                          not remove the node from the head.
 *
 *  \param llobj            Link list object.
 */
Adc_UtilsNode *Adc_utilsGetHeadNode(const Adc_UtilsLinkListObj *llobj);

/* ========================================================================== */
/*                       Static Function Definitions                          */
/* ========================================================================== */

/* None */

#ifdef __cplusplus
}
#endif

#endif  /* #ifndef ADC_UTILS_H_ */
