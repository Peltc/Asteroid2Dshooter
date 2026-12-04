#pragma once
#include<glad/gl.h>
#include"shader.h"
#include"input.h"
#include"ship.h"
typedef struct {
    GLuint VBO,VAO;
    float r;
    float posx;
    float posy;
    float sx;
    float sy;
    float vx;
    float vy;
    float muzzle_velocity;
} bullets;
extern bullets* b_list[10];
bullets* _init_bullets();
void _draw_bullet(shader* s,bullets* b);
void _respawn_bullets(ship* sp,bullets* b,shader* s);
void _spawn_dup_bullets(ship* sp,input* i,shader*  s);


