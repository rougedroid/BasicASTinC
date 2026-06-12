#include <stdlib.h>
#include <inttypes.h>
#include <stdio.h>

typedef enum {
  NODE_VALUE = 10,
  NODE_OPERATOR = 11,
}Node_Types;

typedef enum {
  OPR_ADD = 10,
  OPR_SUB = 11,
  OPR_MUL = 12,
  OPR_DIV = 13,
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
    case (OPR_ADD):
      return left_val+right_val;
    
    case (OPR_SUB):
      return left_val-right_val;
    
    case (OPR_MUL):
      return left_val*right_val;
    
    case (OPR_DIV):
        return left_val/right_val;
    
    default:
      return 0;

  }
  

}

typedef struct ByteStream{
  int length;
  int capacity;
  uint16_t * binstream;
}ByteStream_t;


// Since we have to store constants separately, we will store them in registers going back from 0xFFF0. and there is a limit to how many constants can be used in a program cuz total is 65k bytes for both data and operations. 
// When user says 2+3 we need to do:
// WRITE_CONST_INT 0xFFEF 0x0002
// WRITE_CONST_INT 0xFFEE 0x0003
// OP_ADD 0xFFEF 0XFFEE 
// and then next op returns value from reg 0xFFF1. 

// The below values are obtained from documentation of the VM being used. In the documentation, the last programmable register is 0xFFF0.
int used_reg_rev=0;
uint16_t last_reg = 0xFFF0 -2;



uint16_t translate(ASTNode_t * rootNode){ //, ByteStream_t * outputstream){

  uint16_t left_reg;
  uint16_t right_reg;
  uint16_t output_reg;
  int op;
  
  output_reg = last_reg - used_reg_rev;
  used_reg_rev+=2;

  printf("Value type. output reg, used reg: [%d] [%d] [%d] \n", (rootNode->NodeType),output_reg, used_reg_rev);
  if (rootNode->NodeType == NODE_VALUE){
    //return (rootNode->data).value;
    printf("WRITE_CONST_INT [%d] [%d] \n", output_reg, (rootNode->data).value);
    
    
    
  }else if(rootNode->NodeType == NODE_OPERATOR){
    left_reg = translate(rootNode->left);
    right_reg = translate(rootNode->right);
    op = (rootNode->data).op;
    switch (op) {
      case OPR_ADD:
        uint16_t result_reg = output_reg;
        printf("OP_ADD [%d] [%d] \n", left_reg, right_reg);
        printf("OP_LOAD_REG [0xFFF1] [%d] \n", output_reg);
        break;
      case OPR_SUB:
        printf("OP_SUB [%d] [%d] \n", left_reg, right_reg);
        printf("OP_LOAD_REG [0xFFF3] [%d] \n", output_reg);
        break;
      case OPR_MUL:
        printf("OP_MUL [%d] [%d] \n", left_reg, right_reg);
        printf("OP_LOAD_REG [0xFFF7] [%d] \n", output_reg);
        break;
      case OPR_DIV:
        printf("OP_DIV [%d] [%d] \n", left_reg, right_reg);
        printf("OP_LOAD_REG [0xFFF9] [%d] \n", left_reg, right_reg);
        break;
      default:
       printf("OP_NONE \n"); 
    }
  }

  return output_reg;

}





int main(){
  ASTNode_t * left = malloc(sizeof(ASTNode_t));
  ASTNode_t * right = malloc(sizeof(ASTNode_t));
  ASTNode_t * node = malloc(sizeof(ASTNode_t));
  ASTNode_t * node_2_r = malloc(sizeof(ASTNode_t));
  ASTNode_t * node_2_l = malloc(sizeof(ASTNode_t));

  node->NodeType = NODE_OPERATOR;
  node->left = left;
  node->right = right;
  (node->data).op = OPR_ADD;

  left->NodeType = NODE_VALUE;
  left->left = NULL;
  left->right = NULL;
  (left->data).value = 2;

  right->NodeType = NODE_OPERATOR;
  right->left = node_2_l;
  right->right = node_2_r;
  (right->data).value = OPR_ADD;

  
  node_2_r->NodeType = NODE_VALUE;
  node_2_r->left = NULL;
  node_2_r->right = NULL;
  (node_2_r->data).value = 2;
  
  node_2_l->NodeType = NODE_VALUE;
  node_2_l->left = NULL;
  node_2_l->right = NULL;
  (node_2_l->data).value = 2;

  printf("%d \n", evaluate(node));
  translate(node);
}
