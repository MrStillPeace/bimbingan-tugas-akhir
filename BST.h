#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"

typedef struct NodeBST *adrBST;

struct NodeBST{
    adrMahasiswa info;
    adrBST left;
    adrBST right;
};


#endif // BST_H_INCLUDED
