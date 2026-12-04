#include<stdlib.h>
#include"matrix.h"
#include<math.h>
matrix* identity(){
    matrix* m = malloc(sizeof(matrix));
    // 0 1 2
    // 3 4 5
    // 6 7 8
    m->matt[0] = 1.0f;m->matt[1] = 0.0f;m->matt[2] = 0.0f;
    m->matt[3] = 0.0f;m->matt[4] = 1.0f;m->matt[5] = 0.0f;
    m->matt[6] = 0.0f;m->matt[7] = 0.0f;m->matt[8] = 1.0f;
    return m;
}
matrix* translation(float x,float y){
    matrix* m = identity();
    m->matt[2] = x;
    m->matt[5] = y;
    return m;
}
matrix* rotation(double angle){
    matrix* m = identity();
    double radians = angle * M_PI / (float)180.0f;
    m->matt[0] = cos(radians);m->matt[1] = -sin(radians);
    m->matt[3] = sin(radians);m->matt[4] = cos(radians);
    return m;
}
matrix* scale(float sx,float sy){
    matrix* m = identity();
    m->matt[0] = sx; m->matt[4] = sy; // is this even correct???
    return m;
}
matrix* multiplacation(matrix* a,matrix* b){ // i forgot * pointer fuck
    matrix* m = identity();
    // A row
    // 0 1 2
    // 3 4 5
    // 6 7 8
    
    // B collumn
    // 0 1 2 
    // 3 4 5
    // 6 7 8
    // is this even correct?
    m->matt[0] = 
        a->matt[0] * b->matt[0] + 
        a->matt[1] * b->matt[3] +
        a->matt[2] * b->matt[6];
    m->matt[1] = 
        a->matt[0] * b->matt[1] + 
        a->matt[1] * b->matt[4] +
        a->matt[2] * b->matt[7];
    m->matt[2] =
        a->matt[0] * b->matt[2] + 
        a->matt[1] * b->matt[5] +
        a->matt[2] * b->matt[8];

    m->matt[3] = 
        a->matt[3] * b->matt[0] + 
        a->matt[4] * b->matt[3] +
        a->matt[5] * b->matt[6];
    m->matt[4] = 
        a->matt[3] * b->matt[1] + 
        a->matt[4] * b->matt[4] +
        a->matt[5] * b->matt[7];
    m->matt[5] =
        a->matt[3] * b->matt[2] + 
        a->matt[4] * b->matt[5] +
        a->matt[5] * b->matt[8];

    m->matt[6] = 
        a->matt[6] * b->matt[0] + 
        a->matt[7] * b->matt[3] +
        a->matt[8] * b->matt[6];
    m->matt[7] = 
        a->matt[6] * b->matt[1] + 
        a->matt[7] * b->matt[4] +
        a->matt[8] * b->matt[7];
    m->matt[8] =
        a->matt[6] * b->matt[2] + 
        a->matt[7] * b->matt[5] +
        a->matt[8] * b->matt[8];
    return m;
}




