
/**
 *  \file Adc_Utils.c
 *
 *  \brief Utility functions implementation file.
 *  This file defines the helper functions like create, add and remove nodes
 *
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "string.h"
#include "Adc.h"
#include "Adc_Priv.h"

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                         Structure Declarations                             */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

static void Adc_utilsLinkDoublePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node, void *data, Adc_GroupPriorityType priority);
static void Adc_utilsUnLinkDoublePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node);
static boolean Adc_utilsFindLinkDoublePri(const Adc_UtilsLinkListObj *llobj, const Adc_UtilsNode *node);

/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */

/* None */

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define ADC_START_SEC_CODE
#include "Adc_MemMap.h"

void Adc_utilsInitLinkList(Adc_UtilsLinkListObj *llobj)
{
	/* Initialize the variables */
	llobj->headNode = NULL_PTR;
	llobj->tailNode = NULL_PTR;

	return;
}

void Adc_utilsDeInitLinkList(Adc_UtilsLinkListObj *llobj)
{
	llobj->headNode = NULL_PTR;
	llobj->tailNode = NULL_PTR;

	return;
}

void Adc_utilsLinkNodePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node, void *data, Adc_GroupPriorityType priority)
{
	Adc_utilsLinkDoublePri(llobj, node, data, priority);

	return;
}

void Adc_utilsUnLinkNodePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node)
{
	Adc_utilsUnLinkDoublePri(llobj, node);

	return;
}

void Adc_utilsInitNodeObject(Adc_UtilsNode *node)
{
	node->next = NULL_PTR;
	node->prev = NULL_PTR;
	node->data = NULL_PTR;
	node->priority = 0U;

	return;
}

Adc_UtilsNode *Adc_utilsGetHeadNode(const Adc_UtilsLinkListObj *llobj)
{
	return (llobj->headNode);
}

/**
 *  Adc_utilsLinkDoublePri
 *  \brief Links a node to a double link list based on priority.
 *  For nodes with same priority, the new node will be added to the last.
 */
static void Adc_utilsLinkDoublePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node, void *data, Adc_GroupPriorityType priority)
{
	Adc_UtilsNode *curNode, *prevNode;

	node->data     = data;
	node->priority = priority;

	prevNode = (Adc_UtilsNode *) NULL_PTR;
	/* Add to the list based on priority */
	curNode = llobj->headNode;
	while (NULL_PTR != curNode)
	{
		/* Move to next node */
		prevNode = curNode;
		curNode  = curNode->next;
	}

	/* Add the node between current and previous nodes */
	node->next = curNode;
	node->prev = prevNode;
	if (NULL_PTR != prevNode)
	{
		prevNode->next = node;
	}
	else
	{
		/* Adding to the top of the list */
		llobj->headNode = node;
	}

	return;
}

static boolean Adc_utilsFindLinkDoublePri(const Adc_UtilsLinkListObj *llobj, const Adc_UtilsNode *node)
{
	Adc_UtilsNode *curNode;
	boolean retVal = (unsigned char)FALSE;

	curNode = llobj->headNode;
	while (NULL_PTR != curNode)
	{
		if (curNode == node)
		{
			retVal = (unsigned char)TRUE;
			break;
		}
		curNode  = curNode->next;
	}

	return retVal;
}
/**
 *  Adc_utilsUnLinkDoublePri
 *  \brief Unlinks a node from a double link list.
 */
static void Adc_utilsUnLinkDoublePri(Adc_UtilsLinkListObj *llobj, Adc_UtilsNode *node)
{
	if (Adc_utilsFindLinkDoublePri(llobj, node) == (unsigned char)FALSE)
	{
		/* Node doesn't exist in the list */
	}
	else
	{
	if (NULL_PTR == node->prev)
	{
		/* Removing head node */
		llobj->headNode = node->next;
	}
	else
	{
		/* Removing non-head node */
		node->prev->next = node->next;
	}

	if (NULL_PTR != node->next)
	{
		node->next->prev = node->prev;
	}
	else
	{
		llobj->tailNode = node->prev;
	}

	/* Reset node memory */
	node->next = NULL_PTR;
	node->prev = NULL_PTR;
	}

	return;
}

#define ADC_STOP_SEC_CODE
#include "Adc_MemMap.h"
