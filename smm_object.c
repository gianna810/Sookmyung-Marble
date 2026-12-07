#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE 7
#define MAX_GRADE 9

typedef struct {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    smmGrade_e grade;
} smmObject_t;

static char* smmNodeName[MAX_NODETYPE] = {
    "Lecture",
    "Restaurant",
    "Laboratory",
    "Home",
    "Experiment",
    "Food Chance",
    "Festival"
};

static char* smmGradeName[MAX_GRADE] = {
    "A+", "A0", "A-",
    "B+", "B0", "B-",
    "C+", "C0", "C-"
};

static smmObject_t* createObject(char* name)
{
    smmObject_t* obj = calloc(1, sizeof(smmObject_t));

    if (obj == NULL)
        return NULL;

    strncpy(obj->name, name, MAX_CHARNAME - 1);

    return obj;
}

void* smmObj_genNode(char* name, int type,
                     int credit, int energy)
{
    smmObject_t* obj = createObject(name);

    if (obj == NULL)
        return NULL;

    obj->type = type;
    obj->credit = credit;
    obj->energy = energy;

    return obj;
}

void* smmObj_genFood(char* name, int energy)
{
    return smmObj_genNode(name, foodChance, 0, energy);
}

void* smmObj_genFestival(char* name)
{
    return smmObj_genNode(name, festival, 0, 0);
}

void* smmObj_genGrade(char* name, int credit,
                      smmGrade_e grade)
{
    smmObject_t* obj = createObject(name);

    if (obj == NULL)
        return NULL;

    obj->credit = credit;
    obj->grade = grade;

    return obj;
}

char* smmObj_getName(void* obj)
{
    return ((smmObject_t*)obj)->name;
}

int smmObj_getType(void* obj)
{
    return ((smmObject_t*)obj)->type;
}

int smmObj_getCredit(void* obj)
{
    return ((smmObject_t*)obj)->credit;
}

int smmObj_getEnergy(void* obj)
{
    return ((smmObject_t*)obj)->energy;
}

smmGrade_e smmObj_getGrade(void* obj)
{
    return ((smmObject_t*)obj)->grade;
}

char* smmObj_getNodeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}