#include<glad/gl.h>
#include<math.h>
#include"ship.h"
#include"particles.h"
#include"matrix.h"
#include"shader.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>
// this is the initialization data of the particles
particles* p_list[20] = { NULL };
int count = 0;
bool dupspawn = true;
particles* _init_particles(){
    particles* p = malloc(sizeof(particles));
    p->posx = 0.0f;
    p->posy = 1.0f;
    p->radius = 1.0f;
    float vertex[18] = 
    {
        p->radius,p->radius,p->radius-p->radius,
        -p->radius,-p->radius,p->radius-p->radius,
        p->radius,-p->radius,p->radius-p->radius,

        p->radius,p->radius,p->radius-p->radius,
        -p->radius,p->radius,p->radius-p->radius,
        -p->radius,-p->radius,p->radius-p->radius,
    };
    glGenVertexArrays(1,&p->VAO);
    glBindVertexArray(p->VAO);
    glGenBuffers(1,&p->VBO);
    glBindBuffer(GL_ARRAY_BUFFER,p->VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertex),vertex,GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,3 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    return p;
}
void _draw_particles(particles* p,shader* s){
    if(p == NULL){
//        printf("p from _draw_particles is null\n");
        return;
    }
    glBindVertexArray(p->VAO);
    glBindBuffer(GL_ARRAY_BUFFER,p->VBO);
    matrix* T = translation(p->posx,p->posy);
    matrix* R = rotation(0.0f);
    matrix* S = scale(0.003f,0.003f);
    matrix* RS = multiplacation(R,S);
    matrix* finalparticlesmatt = multiplacation(T,RS);
    glUniformMatrix3fv(s->uModel,1,GL_TRUE,finalparticlesmatt->matt);
    free(T);free(R);free(S);free(RS);free(finalparticlesmatt);
    glDrawArrays(GL_TRIANGLES,0,6);
}

// duplicate particles 
float _randX(){
    double given1 = 3.0f * (double)rand() / RAND_MAX * 2.0f - 1.0f;
    //printf("posx: %f\n",given1);
    return given1;
}
float _randY(){
    double given1 = 3.0f * (double)rand() / RAND_MAX * 5.0;
    //printf("posy: %f\n",given1);
    return given1;
}
void _dup_particles(particles* ps,shader* s,ship* sp){
    if(ps == NULL){
        return;
    }
    ps->posx = _randX() + sp->posx;
    ps->posy = _randY() + sp->posy;
}

void _draw_dupped_particles(shader* s,ship* sp){
    //despawn && respawn
    //going to add distance limitation and etc.
    for(int i=0;i<20;i++){
        if(p_list[i] == NULL){
            p_list[i] = _init_particles();
            _dup_particles(p_list[i],s,sp);
        }
        float dx = p_list[i]->posx - sp->posx;;; 
        float dy = p_list[i]->posy - sp->posy;;
        double dist = (double)sqrt(dx*dx+dy*dy);
        if(dist >= 2.7f){ //spawn
            _dup_particles(p_list[i],s,sp);            
        }
        //if(dist <= 10){ //despawn
            //_dup_particles(p_list[i],s,sp);
        //}
        //printf("dupparticles: %p\n",p_list[i]);
    }








    // draw main
    for(int i = 0;i < 20;i++){
        glUniform1i(s->uTexture,0);
        glUniform4f(s->uColor,1.0f,1.0f,1.0f,1.0f);
        _draw_particles(p_list[i],s); 
    }
}



