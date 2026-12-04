#pragma once
#include<glad/gl.h>
#include"matrix.h"
#include"shader.h"
#include"ship.h"
typedef struct {
    GLuint VBO;
    GLuint VAO;
    float posx,posy,radius; 
} particles;
void _dup_particles(particles* ps,shader* s,ship* sp);
void _draw_particles(particles* p,shader* s);
particles* _init_particles();
float _randX();
float _randY();
void _draw_dupped_particles(shader* s,ship* sp);

// external public variables
extern particles* p_list[20];


