#include "./head.h"
/*
定义
    平衡二叉树简称AVL树 树上任一节点的左子树和右子树的高度之差不超过1
    --AVL的由来:
        平衡二叉树是由两个人发明的 G.M.Adelson-Velsky和E.M.Landis 取的两个人的首字母
    节点的平衡因子 = 左子树高-右子树高
    一颗平衡二叉树的平衡因子 只可能是0，1，-1
插入操作
    在插入操作中，只要将最小不平衡子树调整为平衡，则其他祖先节点都会恢复平衡
**插入新节点后如何调整“不平衡”问题** 选择题
  调整最小不平衡子树A
    LL - 在A的左孩子的左子树中插入导致不平衡
    RR - 在A的右孩子的右子树中插入导致不平衡
    LR - 在A的左孩子的右子树中插入导致不平衡
    RL - 在A的有孩子的左子树中插入导致不平衡
查找效率分析
*/
typedef struct AVLNode{
    ElemType key;
    int balance;  //平衡因子
    struct AVLNode *lchild,*rchild;
}AVLNode,*AVLTree;