/*-------------------------------------------------------------------*/
/* ft.c                                                              */
/* Author: Vikram Kakaria and Saurish Srivastava '27                 */
/*-------------------------------------------------------------------*/

/*
  A File Tree is a representation of a hierarchy of directories and
  files: the File Tree is rooted at a directory, directories
  may be internal nodes or leaves, and files are always leaves.
*/

#include <stddef.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "dynarray.h"
#include "path.h"
#include "nodeFT.h"
#include "ft.h"

/* 1. a flag for being in an initialized state (TRUE) or not (FALSE) */
static boolean bIsInitialized;
/* 2. a pointer to the root node in the hierarchy */
static Node_T oNRoot;
/* 3. a counter of the number of nodes in the hierarchy */
static size_t ulCount;

/* --------------------------------------------------------------------

  The FT_traversePath and FT_findNode functions modularize the common
  functionality of going as far as possible down an FT towards a path
  and returning either the node of however far was reached or the
  node if the full path was reached, respectively.
*/

/*
  Traverses the FT starting at the root as far as possible towards
  absolute path oPPath. If able to traverse, returns an int SUCCESS
  status and sets *poNFurthest to the furthest node reached (which may
  be only a prefix of oPPath, or even NULL if the root is NULL).
  Otherwise, sets *poNFurthest to NULL and returns with status:
  * CONFLICTING_PATH if the root's path is not a prefix of oPPath
  * MEMORY_ERROR if memory could not be allocated to complete request
*/
static int FT_traversePath(Path_T oPPath, Node_T *poNFurthest)
{
   int iStatus;
   Path_T oPPrefix = NULL;
   Node_T oNCurr;
   Node_T oNChild = NULL;
   size_t ulDepth;
   size_t i;
   size_t ulChildID = 0;

   assert(oPPath != NULL);
   assert(poNFurthest != NULL);

   /* root is NULL -> won't find anything */
   if (oNRoot == NULL)
   {
      *poNFurthest = NULL;
      return SUCCESS;
   }

   iStatus = Path_prefix(oPPath, 1, &oPPrefix);
   if (iStatus != SUCCESS)
   {
      *poNFurthest = NULL;
      return iStatus;
   }

   if (Path_comparePath(Node_getPath(oNRoot), oPPrefix))
   {
      Path_free(oPPrefix);
      *poNFurthest = NULL;
      return CONFLICTING_PATH;
   }
   Path_free(oPPrefix);
   oPPrefix = NULL;

   oNCurr = oNRoot;
   ulDepth = Path_getDepth(oPPath);
   for (i = 2; i <= ulDepth; i++)
   {
      iStatus = Path_prefix(oPPath, i, &oPPrefix);
      if (iStatus != SUCCESS)
      {
         *poNFurthest = NULL;
         return iStatus;
      }
      if (Node_hasChild(oNCurr, oPPrefix, &ulChildID))
      {
         /* go to that child and continue with next prefix */
         Path_free(oPPrefix);
         oPPrefix = NULL;
         iStatus = Node_getChild(oNCurr, ulChildID, &oNChild);
         if (iStatus != SUCCESS)
         {
            *poNFurthest = NULL;
            return iStatus;
         }
         oNCurr = oNChild;
      }
      else
      {
         /* oNCurr doesn't have child with path oPPrefix:
            this is as far as we can go */
         break;
      }
   }

   Path_free(oPPrefix);
   *poNFurthest = oNCurr;
   return SUCCESS;
}

/*
  Traverses the FT to find a node with absolute path pcPath. Returns a
  int SUCCESS status and sets *poNResult to be the node, if found.
  Otherwise, sets *poNResult to NULL and returns with status:
  * INITIALIZATION_ERROR if the FT is not in an initialized state
  * BAD_PATH if pcPath does not represent a well-formatted path
  * CONFLICTING_PATH if the root's path is not a prefix of pcPath
  * NO_SUCH_PATH if no node with pcPath exists in the hierarchy
  * MEMORY_ERROR if memory could not be allocated to complete request
 */
static int FT_findNode(const char *pcPath, Node_T *poNResult)
{
   Path_T oPPath = NULL;
   Node_T oNFound = NULL;
   int iStatus;

   assert(pcPath != NULL);
   assert(poNResult != NULL);

   if (!bIsInitialized)
   {
      *poNResult = NULL;
      return INITIALIZATION_ERROR;
   }

   iStatus = Path_new(pcPath, &oPPath);
   if (iStatus != SUCCESS)
   {
      *poNResult = NULL;
      return iStatus;
   }

   iStatus = FT_traversePath(oPPath, &oNFound);
   if (iStatus != SUCCESS)
   {
      Path_free(oPPath);
      *poNResult = NULL;
      return iStatus;
   }

   if (oNFound == NULL)
   {
      Path_free(oPPath);
      *poNResult = NULL;
      return NO_SUCH_PATH;
   }

   if (Path_comparePath(Node_getPath(oNFound), oPPath) != 0)
   {
      Path_free(oPPath);
      *poNResult = NULL;
      return NO_SUCH_PATH;
   }

   Path_free(oPPath);
   *poNResult = oNFound;
   return SUCCESS;
}
/*-------------------------------------------------------------------*/

/*
   Inserts a new directory into the FT with absolute path pcPath.
   Returns SUCCESS if the new directory is inserted successfully.
   Otherwise, returns:
   * INITIALIZATION_ERROR if the FT is not in an initialized state
   * BAD_PATH if pcPath does not represent a well-formatted path
   * CONFLICTING_PATH if the root exists but is not a prefix of pcPath
   * NOT_A_DIRECTORY if a proper prefix of pcPath exists as a file
   * ALREADY_IN_TREE if pcPath is already in the FT (as dir or file)
   * MEMORY_ERROR if memory could not be allocated to complete request
*/
int FT_insertDir(const char *pcPath)
{
   int iStatus;
   Path_T oPPath = NULL;
   Node_T oNFirstNew = NULL;
   Node_T oNCurr = NULL;
   size_t ulDepth, ulIndex;
   size_t ulNewNodes = 0;

   assert(pcPath != NULL);

   if (!bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   iStatus = Path_new(pcPath, &oPPath);
   if (iStatus != SUCCESS)
   {
      return iStatus;
   }

   /* find closest ancestor of oPPath in tree */
   iStatus = FT_traversePath(oPPath, &oNCurr);
   if (iStatus != SUCCESS)
   {
      Path_free(oPPath);
      return iStatus;
   }

   /* if there is no ancestor node and the root exists, then pcPath isn't root */
   if (oNCurr == NULL && oNRoot != NULL)
   {
      Path_free(oPPath);
      return CONFLICTING_PATH;
   }

   ulDepth = Path_getDepth(oPPath);

   if (oNCurr == NULL)
   {
      ulIndex = 1;
   }
   else
   {
      ulIndex = Path_getDepth(Node_getPath(oNCurr)) + 1;

      /* if trying to insert a path that already exists in the tree */
      if (ulIndex == ulDepth + 1 && !Path_comparePath(oPPath, Node_getPath(oNCurr)))
      {
         Path_free(oPPath);
         return ALREADY_IN_TREE;
      }
   }

   /* build the directory path one level at a time starting from oNCurr */
   while (ulIndex <= ulDepth)
   {
      Path_T oPPrefix = NULL;
      Node_T oNNewNode = NULL;

      iStatus = Path_prefix(oPPath, ulIndex, &oPPrefix);
      if (iStatus != SUCCESS)
      {
         Path_free(oPPath);
         if (oNFirstNew != NULL)
         {
            (void)Node_free(oNFirstNew);
         }
         return iStatus;
      }
      /* Corrected call to Node_new:
         The expected order is:
            Node_new(boolean isFile, Path_T oPPath, Node_T oNParent,
                     Node_T *poNResult, void *nodeContents, size_t contentsLength)
      */
      iStatus = Node_new(FALSE, oPPrefix, oNCurr, &oNNewNode, NULL, 0);
      if (iStatus != SUCCESS)
      {
         Path_free(oPPath);
         Path_free(oPPrefix);
         if (oNFirstNew != NULL)
         {
            (void)Node_free(oNFirstNew);
         }
         if (oNNewNode != NULL)
         {
            (void)Node_free(oNNewNode);
         }
         return iStatus;
      }

      Path_free(oPPrefix);
      oNCurr = oNNewNode;
      ulNewNodes++;
      if (oNFirstNew == NULL)
      {
         oNFirstNew = oNCurr;
      }
      ulIndex++;
   }

   Path_free(oPPath);

   if (oNRoot == NULL)
   {
      oNRoot = oNFirstNew;
   }
   ulCount += ulNewNodes;

   return SUCCESS;
}

/*
  Returns TRUE if the FT contains a directory with absolute path
  pcPath and FALSE if not or if there is an error while checking.
*/
boolean FT_containsDir(const char *pcPath)
{
   Node_T oNFound = NULL;
   int iStatus;

   assert(pcPath != NULL);

   iStatus = FT_findNode(pcPath, &oNFound);

   if (iStatus != SUCCESS || oNFound == NULL)
   {
      return FALSE;
   }

   if (Node_isFile(oNFound))
   {
      return FALSE;
   }

   return TRUE;
}

/*
  Removes the FT hierarchy (subtree) at the directory with absolute
  path pcPath. Returns SUCCESS if found and removed.
  Otherwise, returns:
  * INITIALIZATION_ERROR if the FT is not in an initialized state
  * BAD_PATH if pcPath does not represent a well-formatted path
  * CONFLICTING_PATH if the root exists but is not a prefix of pcPath
  * NO_SUCH_PATH if absolute path pcPath does not exist in the FT
  * NOT_A_DIRECTORY if pcPath is in the FT as a file not a directory
  * MEMORY_ERROR if memory could not be allocated to complete request
*/
int FT_rmDir(const char *pcPath)
{
   int iStatus;
   Node_T oNFound = NULL;
   Node_T oNParent = NULL;
   size_t ulFreedCount;

   assert(pcPath != NULL);

   if (!bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   iStatus = FT_findNode(pcPath, &oNFound);
   if (iStatus != SUCCESS)
   {
      return iStatus;
   }

   if (Node_isFile(oNFound))
   {
      return NOT_A_DIRECTORY;
   }

   oNParent = Node_getParent(oNFound);
   if (oNParent == NULL)
   {
      /* make sure it's actually the root */
      if (oNFound != oNRoot)
      {
         return NO_SUCH_PATH;
      }
      ulFreedCount = Node_free(oNRoot);
      oNRoot = NULL;
      ulCount -= ulFreedCount;
   }
   else
   {
      /* free node & then update the total count */
      ulFreedCount = Node_free(oNFound);
      ulCount -= ulFreedCount;
   }
   return SUCCESS;
}

/*
   Inserts a new file into the FT with absolute path pcPath, with
   file contents pvContents of size ulLength bytes.
   Returns SUCCESS if the new file is inserted successfully.
   Otherwise, returns:
   * INITIALIZATION_ERROR if the FT is not in an initialized state
   * BAD_PATH if pcPath does not represent a well-formatted path
   * CONFLICTING_PATH if the root exists but is not a prefix of pcPath,
                      or if the new file would be the FT root
   * NOT_A_DIRECTORY if a proper prefix of pcPath exists as a file
   * ALREADY_IN_TREE if pcPath is already in the FT (as dir or file)
   * MEMORY_ERROR if memory could not be allocated to complete request
*/
int FT_insertFile(const char *pcPath, void *pvContents,
                  size_t ulLength)
{
   int iStatus;
   Path_T oPPath = NULL;
   Node_T oNCurr = NULL;
   Node_T oNFirstNew = NULL;
   size_t ulDepth, ulIndex;
   size_t ulNewNodes = 0;

   assert(pcPath != NULL);

   /* must be initialized before inserting */
   if (!bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   /* convert the string path to a Path_T */
   iStatus = Path_new(pcPath, &oPPath);
   if (iStatus != SUCCESS)
   {
      return iStatus;
   }

   /* find the closest ancestor node that matches part of oPPath */
   iStatus = FT_traversePath(oPPath, &oNCurr);
   if (iStatus != SUCCESS)
   {
      Path_free(oPPath);
      return iStatus;
   }

   /* if no ancestor but rooth, has to be conflict */
   if (oNCurr == NULL && oNRoot != NULL)
   {
      Path_free(oPPath);
      return CONFLICTING_PATH;
   }

   /* file as the root or a path of depth <= 1 */
   ulDepth = Path_getDepth(oPPath);
   if (ulDepth <= 1)
   {
      Path_free(oPPath);
      return CONFLICTING_PATH;
   }

   /* figure out where to start creating new nodes */
   if (oNCurr == NULL)
   {
      ulIndex = 1;
   }
   else
   {
      /* some portion of the path already exists */
      ulIndex = Path_getDepth(Node_getPath(oNCurr)) + 1;

      /* if the entire path already exists in the tree, can't insert again */
      if (ulIndex == ulDepth + 1 &&
          !Path_comparePath(oPPath, Node_getPath(oNCurr)))
      {
         Path_free(oPPath);
         return ALREADY_IN_TREE;
      }
   }

   /*
      create all missing intermediate paths as directories until we
      get to second last
   */
   while (ulIndex < ulDepth)
   {
      Path_T oPPrefix = NULL;
      Node_T oNNewNode = NULL;

      /* build the path prefix of length ulIndex */
      iStatus = Path_prefix(oPPath, ulIndex, &oPPrefix);
      if (iStatus != SUCCESS)
      {
         Path_free(oPPath);
         if (oNFirstNew != NULL)
            (void)Node_free(oNFirstNew);
         return iStatus;
      }

      /* create a new directory node for this path level */
      iStatus = Node_new(FALSE, oPPrefix, oNCurr, &oNNewNode,
                         /* contents = */ NULL, /* length = */ 0);
      if (iStatus != SUCCESS)
      {
         Path_free(oPPrefix);
         Path_free(oPPath);
         if (oNFirstNew != NULL)
            (void)Node_free(oNFirstNew);
         if (oNNewNode != NULL)
            (void)Node_free(oNNewNode);
         return iStatus;
      }

      Path_free(oPPrefix);

      /* update counters and pointers */
      oNCurr = oNNewNode;
      ulNewNodes++;
      if (oNFirstNew == NULL)
         oNFirstNew = oNCurr;

      ulIndex++;
   }

   /* create the actual file node */
   {
      Node_T oNFileNode = NULL;
      iStatus = Node_new(TRUE, oPPath, oNCurr, &oNFileNode,
                         pvContents, ulLength);
      if (iStatus != SUCCESS)
      {
         if (oNFirstNew != NULL)
            (void)Node_free(oNFirstNew);
         if (oNFileNode != NULL)
            (void)Node_free(oNFileNode);
         Path_free(oPPath);
         return iStatus;
      }
      ulNewNodes++;
      if (oNFirstNew == NULL)
         oNFirstNew = oNFileNode;
   }

   Path_free(oPPath);

   /* if the tree was empty, our first newly-created node becomes root */
   if (oNRoot == NULL)
   {
      oNRoot = oNFirstNew;
   }

   /* update total node count to reflect newly created nodes */
   ulCount += ulNewNodes;

   return SUCCESS;
}

/*
  TRUE if the FT contains a file with absolute path
  pcPath - false otherwise
*/
boolean FT_containsFile(const char *pcPath)
{
   Node_T oNFound = NULL;
   int iStatus;

   assert(pcPath != NULL);

   iStatus = FT_findNode(pcPath, &oNFound);

   if (iStatus != SUCCESS || oNFound == NULL)
   {
      return FALSE;
   }

   if (!Node_isFile(oNFound))
   {
      return FALSE;
   }

   return TRUE;
}

/*
  Removes the FT file with absolute path pcPath.
  Returns SUCCESS if found and removed.
  Otherwise, returns:
  * INITIALIZATION_ERROR if the FT is not in an initialized state
  * BAD_PATH if pcPath does not represent a well-formatted path
  * CONFLICTING_PATH if the root exists but is not a prefix of pcPath
  * NO_SUCH_PATH if absolute path pcPath does not exist in the FT
  * NOT_A_FILE if pcPath is in the FT as a directory not a file
  * MEMORY_ERROR if memory could not be allocated to complete request
*/
int FT_rmFile(const char *pcPath)
{
   int iStatus;
   Node_T oNFound = NULL;
   Node_T oNParent = NULL;
   size_t ulFreedCount;

   assert(pcPath != NULL);

   if (!bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   /* find the node to remove */
   iStatus = FT_findNode(pcPath, &oNFound);
   if (iStatus != SUCCESS)
   {
      return iStatus;
   }

   /* check if it's a file */
   if (!Node_isFile(oNFound))
   {
      return NOT_A_FILE;
   }

   /* get parent */
   oNParent = Node_getParent(oNFound);
   if (oNParent == NULL)
   {
      return NO_SUCH_PATH;
   }

   /* free the file node */
   ulFreedCount = Node_free(oNFound);

   assert(ulFreedCount == 1);

   /* update the total count */
   ulCount -= ulFreedCount;

   return SUCCESS;
}

/*
  Returns the contents of the file with absolute path pcPath.
  Returns NULL if unable to complete the request for any reason.

  Note: checking for a non-NULL return is not an appropriate
  contains check, because the contents of a file may be NULL.
*/
void *FT_getFileContents(const char *pcPath)
{
   int iStatus;
   Node_T oNFound = NULL;

   assert(pcPath != NULL);

   iStatus = FT_findNode(pcPath, &oNFound);

   if (iStatus != SUCCESS)
   {
      return NULL;
   }

   if (!Node_isFile(oNFound))
   {
      return NULL;
   }

   return Node_getContents(oNFound);
}

/*
  Replaces current contents of the file with absolute path pcPath with
  the parameter pvNewContents of size ulNewLength bytes.
  Returns the old contents if successful. (Note: contents may be NULL.)
  Returns NULL if unable to complete the request for any reason.
*/
void *FT_replaceFileContents(const char *pcPath, void *pvNewContents,
                             size_t ulNewLength)
{
   int iStatus;
   Node_T oNFound = NULL;

   assert(pcPath != NULL);

   iStatus = FT_findNode(pcPath, &oNFound);

   if (iStatus != SUCCESS)
   {
      return NULL;
   }

   if (!Node_isFile(oNFound))
   {
      return NULL;
   }

   return Node_setContents(oNFound, pvNewContents, ulNewLength);
}

/*
  Returns SUCCESS if pcPath exists in the hierarchy,
  Otherwise, returns:
  * INITIALIZATION_ERROR if the FT is not in an initialized state
  * BAD_PATH if pcPath does not represent a well-formatted path
  * CONFLICTING_PATH if the root's path is not a prefix of pcPath
  * NO_SUCH_PATH if absolute path pcPath does not exist in the FT
  * MEMORY_ERROR if memory could not be allocated to complete request

  When returning SUCCESS,
  if path is a directory: sets *pbIsFile to FALSE, *pulSize unchanged
  if path is a file: sets *pbIsFile to TRUE, and
                     sets *pulSize to the length of file's contents

  When returning another status, *pbIsFile and *pulSize are unchanged.
*/
int FT_stat(const char *pcPath, boolean *pbIsFile, size_t *pulSize)
{
   int iStatus;
   boolean isFile;
   Node_T oNFound = NULL;

   assert(pcPath != NULL);
   assert(pbIsFile != NULL);
   assert(pulSize != NULL);

   iStatus = FT_findNode(pcPath, &oNFound);

   if (iStatus != SUCCESS)
   {
      return iStatus;
   }

   isFile = Node_isFile(oNFound);
   if (isFile)
   {
      *pbIsFile = TRUE;
      *pulSize = Node_getContentsLength(oNFound);
   }
   else
   {
      *pbIsFile = FALSE;
   }

   return iStatus;
}

/*
  Sets the FT data structure to an initialized state.
  The data structure is initially empty.
  Returns INITIALIZATION_ERROR if already initialized,
  and SUCCESS otherwise.
*/
int FT_init(void)
{
   if (bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   bIsInitialized = TRUE;
   oNRoot = NULL;
   ulCount = 0;
   return SUCCESS;
}

/*
  Removes all contents of the data structure and
  returns it to an uninitialized state.
  Returns INITIALIZATION_ERROR if not already initialized,
  and SUCCESS otherwise.
*/
int FT_destroy(void)
{
   if (!bIsInitialized)
   {
      return INITIALIZATION_ERROR;
   }

   /* if tree not empty, free all */
   if (oNRoot != NULL)
   {
      (void)Node_free(oNRoot);
   }

   oNRoot = NULL;
   ulCount = 0;
   bIsInitialized = FALSE;

   return SUCCESS;
}

/* --------------------------------------------------------------------

  The following auxiliary functions are used for generating the
  string representation of the FT.
*/

/*
  Performs a pre-order traversal of the tree rooted at n,
  inserting each payload to DynArray_T d beginning at index i.
  Returns the next unused index in d after the insertion(s).
*/
static size_t FT_preOrderTraversal(Node_T n, DynArray_T d, size_t i)
{
   size_t c;

   assert(d != NULL);

   if (n != NULL)
   {
      (void)DynArray_set(d, i, n);
      i++;
      for (c = 0; c < Node_getNumChildren(n); c++)
      {
         int iStatus;
         Node_T oNChild = NULL;
         iStatus = Node_getChild(n, c, &oNChild);
         assert(iStatus == SUCCESS);
         i = FT_preOrderTraversal(oNChild, d, i);
      }
   }
   return i;
}

/*
  Alternate version of strlen that uses pulAcc as an in-out parameter
  to accumulate a string length, rather than returning the length of
  oNNode's path, and also always adds one addition byte to the sum.
*/
static void FT_strlenAccumulate(Node_T oNNode, size_t *pulAcc)
{
   assert(pulAcc != NULL);

   if (oNNode != NULL)
      *pulAcc += (Path_getStrLength(Node_getPath(oNNode)) + 1);
}

/*
  Alternate version of strcat that inverts the typical argument
  order, appending oNNode's path onto pcAcc, and also always adds one
  newline at the end of the concatenated string.
*/
static void FT_strcatAccumulate(Node_T oNNode, char *pcAcc)
{
   assert(pcAcc != NULL);

   if (oNNode != NULL)
   {
      strcat(pcAcc, Path_getPathname(Node_getPath(oNNode)));
      strcat(pcAcc, "\n");
   }
}
/*-------------------------------------------------------------------*/

/*
  Returns a string representation of the
  data structure, or NULL if the structure is
  not initialized or there is an allocation error.

  The representation is depth-first with files
  before directories at any given level, and nodes
  of the same type ordered lexicographically.

  Allocates memory for the returned string,
  which is then owned by client!
*/
char *FT_toString(void)
{
   DynArray_T nodes;
   size_t totalStrlen = 1;
   char *result = NULL;

   if (!bIsInitialized)
      return NULL;

   nodes = DynArray_new(ulCount);
   (void)FT_preOrderTraversal(oNRoot, nodes, 0);

   DynArray_map(nodes, (void (*)(void *, void *))FT_strlenAccumulate,
                (void *)&totalStrlen);

   result = malloc(totalStrlen);
   if (result == NULL)
   {
      DynArray_free(nodes);
      return NULL;
   }
   *result = '\0';

   DynArray_map(nodes, (void (*)(void *, void *))FT_strcatAccumulate,
                (void *)result);

   DynArray_free(nodes);

   return result;
}