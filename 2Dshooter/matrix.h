#pragma once
typedef struct {
    float matt[9];

} matrix;
matrix* identity();
matrix* translation(float x,float y);
matrix* rotation(double angle);
matrix* scale(float sx,float sy);
matrix* multiplacation(matrix* a,matrix* b);



