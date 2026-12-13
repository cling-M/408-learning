#include "./head.h"
#define MaxVertexNum 100
typedef struct{
    char Vex[MaxVertexNum]; //用来存储数据元素
    int Edge[MaxVertexNum][MaxVertexNum]; //邻接矩阵
    int vexnum,arcnum //图当前的顶点数和边数
}MGraph;

/*
对于无向图
   第i个节点的度 = 第i行（或第i列）的非零元素的个数 

对于无向图：
    第i个节点的出度 = 第i行的非零元素的个数 
    第i个节点的入度 = 第i列的非零元素的个数 
    第i个节点的第 = 第i行 + 第i列 的非零元素个数之和 

如果是带权图 那么就可以给邻接矩阵当中的数值 从0和1 改成权值 
那么 这个时候 就需要对 “0值” 进行修改 可以声明一个 int的上限值 表示无穷♾️来代替
这个方法适用于 非常稠密的图   
无向图 是对称的  可以用压缩矩阵来节约空间 

 
