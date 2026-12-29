#include <stddef.h>
struct mNode {

    short m;
    struct mNode* ptr;

};

typedef struct mNode moveNode;

moveNode* InsertNode(moveNode* CurNode, moveNode* NextNode) {

    CurNode->ptr = NextNode;
    return NextNode;

}

moveNode* PopNodeAhead(moveNode* CurNode, moveNode* NodeAhead) {

    CurNode->ptr = NodeAhead->ptr;
    return NodeAhead;

}

moveNode GenerateNewNode() {

    moveNode NewNode;

    NewNode.m = 0; NewNode.ptr = NULL;

    return NewNode;
}

moveNode GetFinalNode(moveNode* CurNode) {

    while (CurNode->ptr != NULL) {CurNode = CurNode->ptr;}

}