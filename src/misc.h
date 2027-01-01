struct mNode {

    short m;
    struct mNode* ptr;

};

typedef struct mNode moveNode;
typedef moveNode* pMoveNode;

extern unsigned long long State;

extern unsigned long long Random_LLU();

extern moveNode* InsertNode(moveNode* CurNode, moveNode* NextNode);

extern moveNode* PopNodeAhead(moveNode* CurNode, moveNode* NodeAhead);

extern moveNode GenerateNewNode();

extern moveNode GetFinalNode(moveNode* CurNode);