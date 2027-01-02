#include <stddef.h>
struct mNode {

    short m;
    struct mNode* ptr;

};

typedef struct mNode moveNode;

typedef unsigned long long uint64;

uint64 State = 7459114088365490217ull;

uint64 Random_LLU() {

    uint64 num = State;

    num ^= num >> 13;
    num ^= num << 17;
    num ^= num >> 5;

    State = num;

    return num;

}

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

int GetFinalNode(moveNode* CurNode) {

    int count = 0;

    while (CurNode->ptr != NULL) {CurNode = CurNode->ptr; count++;}

    return count;

}

int GetNodeCount(moveNode StartingNode) {

    moveNode* CurNode = &StartingNode;

    int count = 0;

    while (CurNode->ptr != NULL) {CurNode = CurNode->ptr; count++;}

    return count;

}