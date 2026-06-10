#include <stdlib.h>
#include <stdio.h>

typedef enum {
  NODE_VALUE = 10,
  NODE_OPERATOR = 11,
}Node_Types;

typedef enum {
  OP_ADD = 10,
  OP_SUB = 11,
  OP_MUL = 12,
  OP_DIV = 13,
}Operations;


typedef struct ASTNode {
  int NodeType;
  struct ASTNode * left;
  struct ASTNode * right;
  union {
    int value;
    int op;
  }data;
}ASTNode_t;

// 2+3 hardcoded in ast.
typedef enum{
  WRITE_CONST_INT = 0x0020, // OPCODE [REG] [Value] Value is 16 bits so 15 bits of signed int. INT Range = -32768 to +32768.
  OP_NONE  = 0x0000, // SKIP
  OP_RETURN = 0x0022, // OPCODE [REG] Print out [REG]
  OP_ADD = 0x0024, // OPCODE [REG 1] [REG 2] -->Store in default regs/stack. --> default addr SMTN. then do 
  OP_LOAD_REG = 0x0025, // OPCODE [Source REG] [Destination REG]
  LOAD_REG = 0x0023, // OPCODE [REG] 
  OP_SUB = 0x0026, // OPCODE [REG 1] [REG 2] --> again put in default reg. have 1 bit for carry. 
  OP_JUMP = 0x0027, // OPCODE [REG]
  OP_CMP = 0x0028, // OPCODE [REG1] [REG2] [JMP1] [JMP2] --> compares if both values in REG1 and REG2 are same. If true, it jumps toJMP1 pointer. If false it jumps to JMP2 pointer. 
  OP_JMP_RELP = 0x0029, // OPCODE [VALUE] --> Goes forward by value number of bytes. (value must be even number) 
  OP_JMP_RELN = 0x0030, // OPCODE [VALUE] --> Goes back by value number of bytes. (value must be even)
  OP_CMP_JMP = 0x0031, // OPCODE [REG1] [REG2] [JMP] --> jumps JMP number of bytes forward. ( JMP must be even )
}Opcodes;

int evaluate(ASTNode_t * rootNode){
  int left_val;
  int right_val;
  int op;
  if (rootNode->NodeType == NODE_VALUE){
    return (rootNode->data).value;
  }else if(rootNode->NodeType == NODE_OPERATOR){
    left_val = evaluate(rootNode->left);
    right_val = evaluate(rootNode->right);
    op = (rootNode->data).op;
  }

  switch (op) {
    case (OP_ADD):
      return left_val+right_val;
    
    case (OP_SUB):
      return left_val-right_val;
    
    case (OP_MUL):
      return left_val*right_val;
    
    case (OP_DIV):
        return left_val/right_val;
    
    default:
      return 0;

  }
  

}







int main(){
  ASTNode_t * left = malloc(sizeof(ASTNode_t));
  ASTNode_t * right = malloc(sizeof(ASTNode_t));
  ASTNode_t * node = malloc(sizeof(ASTNode_t));
  
  node->NodeType = NODE_OPERATOR;
  node->left = left;
  node->right = right;
  (node->data).op = OP_ADD;

  left->NodeType = NODE_VALUE;
  left->left = NULL;
  left->right = NULL;
  (left->data).value = 2;

  right->NodeType = NODE_VALUE;
  right->left = NULL;
  right->right = NULL;
  (right->data).value = 3;
  

  printf("%d \n", evaluate(node));
}
