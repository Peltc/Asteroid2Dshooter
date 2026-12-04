#pragma once
#include<glad/gl.h>
#include<stdlib.h>
#include"shader.h"
#include"ship.h"
#include"bullets.h"
typedef struct {
    GLuint VBO, VAO;
    float posx;
    float posy;
    float sx;
    float sy;
    float radius;
} asteroid;
asteroid* init_asteroid();
void _draw_asteroid(asteroid* ass,shader* s);
extern asteroid* ass_list[20];
float randomX();
float randomY();
void _spawn_asteroids(asteroid* ass,ship* s);
void _draw_dupped_asteroid(ship* s,shader* mainshader);
void _adding_bulletToAsteroid(ship* sp,asteroid* ass,bullets* b);
// 
