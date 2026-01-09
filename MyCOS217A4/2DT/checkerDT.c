/*--------------------------------------------------------------------*/
/* checkerDT.c                                                        */
/* Author: Saurish Srivastava, Vikram Kakaria                         */
/*--------------------------------------------------------------------*/

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "checkerDT.h"
#include "dynarray.h"
#include "path.h"

/* checkerDT.h has all the details for declarations */
boolean CheckerDT_Node_isValid(Node_T oNNode)
{
   Node_T oNParent;
   Path_T oPNPath;
   Path_T oPPPath;

   /* a NULL pointer is not a valid node */
   if (oNNode == NULL)
   {
      fprintf(stderr, "A node is a NULL pointer\n");
      return FALSE;
   }

   /* get the node's path and check validness */
   oPNPath = Node_getPath(oNNode);
   if (oPNPath == NULL)
   {
      fprintf(stderr, "NULL path for node path\n");
      return FALSE;
   }

   /* parent's path must be the longest possible
      proper prefix of the node's path */
   oNParent = Node_getParent(oNNode);
   if (oNParent != NULL)
   {
      oPPPath = Node_getPath(oNParent);

      if (Path_getSharedPrefixDepth(oPNPath, oPPPath) !=
          Path_getDepth(oPNPath) - 1)
      {
         fprintf(stderr, "P-C nodes don't have P-C paths: (%s) (%s)\n",
                 Path_getPathname(oPPPath), Path_getPathname(oPNPath));
         return FALSE;
      }
   }
   else
   {
      /* for a root node, its path's depth should be 1 */
      if (Path_getDepth(oPNPath) != 1)
      {
         fprintf(stderr, "Root node has invalid path depth\n");
         return FALSE;
      }
   }

   return TRUE;
}

/*
   Performs a pre-order traversal of the tree rooted at oNNode.
   Returns FALSE if a broken invariant is found and
   returns TRUE otherwise. For each node visited, the function
   validates that the node's invariants hold and increments
   the count of nodes via the pNumNodes pointer.

   You may want to change this function's return type or
   parameter list to facilitate constructing your checks.
   If you do, you should update this function comment.
*/
static boolean CheckerDT_treeCheck(Node_T oNNode, size_t *pNumNodes)
{
   size_t ulIndex;

   assert(pNumNodes != NULL);

   if (oNNode != NULL)
   {
      (*pNumNodes)++;
      /* check current node is valid */
      if (!CheckerDT_Node_isValid(oNNode))
         return FALSE;

      /* every child of oNNode */
      for (ulIndex = 0; ulIndex < Node_getNumChildren(oNNode); ulIndex++)
      {
         Node_T oNChild = NULL;
         int iStatus = Node_getChild(oNNode, ulIndex, &oNChild);

         if (iStatus != SUCCESS)
         {
            fprintf(stderr, "getNumChildren claims more children than getChild returns\n");
            return FALSE;
         }

         if (!CheckerDT_treeCheck(oNChild, pNumNodes))
            return FALSE;
      }
   }
   return TRUE;
}

/* checkerDT.h has all the details for declarations */
boolean CheckerDT_isValid(boolean bIsInitialized, Node_T oNRoot, size_t ulCount)
{
   size_t numNodes = 0;
   boolean checkTree;

   /* if the DT is not initialized, its count should be 0 */
   if (!bIsInitialized)
   {
      if (ulCount != 0)
      {
         fprintf(stderr, "Not initialized, but count is not 0\n");
         return FALSE;
      }
   }

   /* check invariants recursively starting from the root */
   checkTree = CheckerDT_treeCheck(oNRoot, &numNodes);

   if (checkTree == TRUE)
   {
      if (ulCount != numNodes)
      {
         fprintf(stderr, "ulCount doesn't have correct # of nodes in DT\n");
         return FALSE;
      }
      return TRUE;
   }
   else
   {
      return FALSE;
   }
}
