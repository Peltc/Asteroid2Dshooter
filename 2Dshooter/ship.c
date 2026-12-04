#include<glad/gl.h>
#include<stdlib.h>
#include<stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include"stb_image.h"
#include"input.h"
#include"matrix.h"
#include"shader.h"
#include"ship.h"
#define constspeed 0.01f
GLuint texture;
float speed = 0.01f;
float vx = 0;
float vy = 0;
bool game_over = false;
void _controlMove(input* i,ship* sp){
    if(i->goright){
        vx = constspeed;
        sp->posx += vx;
    }
    if(i->goleft){
        vx = constspeed;
        sp->posx -= vx;
    }
}


void _mov_up(ship* sp){
    vy = speed;
    sp->posy += vy;
//    printf("posy ship: %f\n", sp->posy);
}
void load_image(){
    FILE* file = fopen("plane.png","rb");
    if(file == NULL){
        printf("file is none!\n");
        return;
    }
    int w, h, channels;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* pixels = stbi_load_from_file(file,&w,&h,&channels,4);
    if(pixels == NULL){
        printf("stbi loader: %s\n",stbi_failure_reason());
        return;
    }
    fclose(file);
    // texture here
    glGenTextures(1,&texture);
    glBindTexture(GL_TEXTURE_2D,texture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    stbi_image_free(pixels);
}
ship* _init_shipdata(){
    ship* s = calloc(1,sizeof(ship));
    load_image();
    s->radius = 1.0f;
    s->posx = 0.0f;
    s->posy = -0.3f;
    s->health = 100.0f;
    s->score = 0;
    // x y z u v 
    float v[30] = 
    {
        s->radius,s->radius,s->radius-s->radius, 1.0f, 1.0f,
        -s->radius,-s->radius,s->radius-s->radius, 0.0f, 0.0f,
        s->radius,-s->radius,s->radius-s->radius, 1.0f, 0.0f,
        
        s->radius,s->radius,s->radius-s->radius, 1.0f, 1.0f,
        -s->radius,s->radius,s->radius-s->radius, 0.0f, 1.0f,
        -s->radius,-s->radius,s->radius-s->radius, 0.0f, 0.0f
    };
    glGenBuffers(1,&s->VBO);
    glBindBuffer(GL_ARRAY_BUFFER,s->VBO);
    glGenVertexArrays(1,&s->VAO);
    glBindVertexArray(s->VAO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_STATIC_DRAW);
    // attrib fix later 
    // main pos
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,5 * sizeof(float),(void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);
    return s;
}
void _draw_ship(ship* s,shader* ms){
    //s->health -= 1.0f;
    if(s->health <= 0.0f){
        s->posy = 0.0f;
        s->posx = 0.0f;
        vy = 0.0f;
        vx = 0.0f;
        printf("Game Over\n");
        exit(0);
    }
    if(s == NULL){
        return; 
    }

    glBindBuffer(GL_ARRAY_BUFFER,s->VBO);
    glBindVertexArray(s->VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,texture);
    matrix* T = translation(s->posx,s->posy);
    matrix* R = rotation(0.0f);
    matrix* S = scale(0.05f,0.1f);
    matrix* RS = multiplacation(R,S);
    matrix* finalmodel = multiplacation(T,RS);
    glUniformMatrix3fv(ms->uModel,1,GL_TRUE,finalmodel->matt);
    free(T);free(R);free(S);free(RS);free(finalmodel);
    glDrawArrays(GL_TRIANGLES,0,6);
}










