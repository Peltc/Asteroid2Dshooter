#pragma once
#include<glad/gl.h>
#include<stdlib.h>
#include"shader.h"
#include"input.h"

typedef struct{
    GLuint VBO, VAO;
    float radius;
    float posx,posy;
    float health;
    int score;
}ship;
ship* _init_shipdata();
void _draw_ship(ship* s,shader* ms);
void load_image();
void _mov_up(ship* sp);
void _controlMove(input* i,ship* sp);




