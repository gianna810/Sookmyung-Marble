#ifndef smm_object_h
#define smm_object_h

typedef enum {
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
} smmNode_e;

typedef enum {
    A_PLUS,
    A_ZERO,
    A_MINUS,
    B_PLUS,
    B_ZERO,
    B_MINUS,
    C_PLUS,
    C_ZERO,
    C_MINUS
} smmGrade_e;

// Object generation
void* smmObj_genNode(char* name, int type,
                     int credit, int energy);
void* smmObj_genFood(char* name, int energy);
void* smmObj_genFestival(char* name);
void* smmObj_genGrade(char* name, int credit,
                      smmGrade_e grade);

// Member retrieving
char* smmObj_getName(void* obj);
int smmObj_getType(void* obj);
int smmObj_getCredit(void* obj);
int smmObj_getEnergy(void* obj);
smmGrade_e smmObj_getGrade(void* obj);

// Element to string
char* smmObj_getNodeName(smmNode_e type);
char* smmObj_getGradeName(smmGrade_e grade);

#endif