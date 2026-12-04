#include<glad/gl.h>
#include<iso646.h>
#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include"shader.h"
#include"asteroid.h"
#include"matrix.h"
#include"ship.h"
#include<time.h>
#include"bullets.h"
// Normal size is 0.03 x and 0.06 y
// r = 1.0f
// this should be hard like a space stone.
#define segment 32
static float v[segment * 3];
asteroid* ass_list[20] = { NULL };




asteroid* init_asteroid(){
    asteroid* ass = malloc(sizeof(asteroid));
    float radius = 1.0f;
    ass->posx = 0.0f;
    ass->posy = -900.0f;
    ass->sx = 0.03f;
    ass->sy = 0.03f;
    for(int i=0;i<segment;i++){
        float degree = 360.0f / segment * i;
        float rad = degree * (M_PI / 180.0f);
        float x = radius * cos(rad);
        float y = radius * sin(rad);
        float z = 0;
        v[i*3+0] = x;
        v[i*3+1] = y;
        v[i*3+2] = z;
        //printf("debug: %f\n", rad);
    }
    glGenVertexArrays(1,&ass->VAO);
    glBindVertexArray(ass->VAO);
    glGenBuffers(1,&ass->VBO);
    glBindBuffer(GL_ARRAY_BUFFER,ass->VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    return ass;
}
void _draw_asteroid(asteroid* ass,shader* s){
    glBindVertexArray(ass->VAO);
    glBindBuffer(GL_ARRAY_BUFFER,ass->VBO);
    matrix* T = translation(ass->posx,ass->posy);
    matrix* R = rotation(0.0f);
    matrix* S = scale(ass->sx,ass->sy);
    matrix* RS = multiplacation(R, S);
    matrix* finalAssMatt = multiplacation(T,RS);
    glUniformMatrix3fv(s->uModel,1,GL_TRUE,finalAssMatt->matt);
    glDrawArrays(GL_TRIANGLE_FAN,0,segment);
}
// procuderal asteroids
float randomX(){
    float rands = (double)rand() / RAND_MAX * 2.0f - 1.0f;
    return rands;
}

float randomY(){
    float rands = 30.0f * (double)rand() / RAND_MAX;
    //printf("posy: %f\n", rands);
    return rands;
}

void _spawn_asteroids(asteroid* ass,ship* s){
    if(ass==NULL){
        return;;
    }
    //ass->sx = (double)rand() / RAND_MAX / 7.0f;;
    //ass->sy = (double)rand() / RAND_MAX / 7.0f;
    ass->posx = randomX() + s->posx;
    ass->posy = randomY() + s->posy;
}
void _draw_dupped_asteroid(ship* s,shader* mainshader){
    // Distance trigger
    if(s==NULL){printf("s from asteroid.c is null!\n");return;}
    for(int i=0;i<20;i++){
        if(ass_list[i]==NULL){
            ass_list[i] = init_asteroid();
            _spawn_asteroids(ass_list[i],s);
    }
        float dx = ass_list[i]->posx - s->posx;
        float dy = ass_list[i]->posy - s->posy;
        float dist = sqrt(dx*dx+dy*dy);
        if(dist > 5.0f){
            _spawn_asteroids(ass_list[i], s);
        }
        if(dist <= 0.03f){
            s->health -= 100;
            printf("Ship health: %f\n",s->health);
        }
}
    for(int i=0;i<20;i++){
        _draw_asteroid(ass_list[i],mainshader);  
    }

}


void _adding_bulletToAsteroid(ship* sp,asteroid* ass,bullets* b){
    for(int i=0;i<20;i++){
        asteroid* as = ass_list[i];
        for(int j=0;j<10;j++){
            bullets* b = b_list[j];
            if(b == NULL || as == NULL){
                continue;
            }
            float dx = b->posx - as->posx;
            float dy = b->posy - as->posy;
            float finaldistance = sqrt(dx*dx+dy*dy);
            if(finaldistance <= 0.07){
                sp->score += 1;
                printf("Score: %d\n",sp->score);
                free(b_list[j]);
                free(ass_list[i]);
                if(b_list[j]==NULL||ass_list[i]){return;}
                continue;
            }
        }
    }
}











