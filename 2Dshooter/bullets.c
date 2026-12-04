#include<glad/gl.h>
#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include"bullets.h"
#include"shader.h"
#include"ship.h"
#include"matrix.h"
#include"input.h"
float cooldown = 1.0f;
bullets* b_list[10] = {NULL};
bullets* _init_bullets(){
    bullets* b = malloc(sizeof(bullets));
    b->posx = 0.0f;
    b->posy = 0.0f;
    b->sx = 0.0f;
    b->sy = 0.0f;
    b->vx = 0.0f;
    b->vy = 0.0f;
    b->muzzle_velocity = 0.1f;
    b->r = 1.0f; // 1.0f standard scale.
    float v[18] = 
    {
        b->r,b->r,b->r-b->r,
        -b->r,b->r,b->r-b->r,
        -b->r,-b->r,b->r-b->r,

        b->r,b->r,b->r-b->r,
        -b->r,-b->r,b->r-b->r,
        b->r,-b->r,b->r-b->r,
    };
    glGenVertexArrays(1,&b->VAO);
    glBindVertexArray(b->VAO);
    glGenBuffers(1,&b->VBO);
    glBindBuffer(GL_ARRAY_BUFFER,b->VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    return b;
}
void _draw_bullet(shader* s,bullets* b){
    if(b == NULL){return;}
    glBindVertexArray(b->VAO);
    glBindBuffer(GL_ARRAY_BUFFER,b->VBO);
    matrix* T = translation(b->posx,b->posy);
    matrix* R = rotation(0.0f);
    matrix* S = scale(0.005f,0.01f);
    matrix* RS = multiplacation(R,S);
    matrix* finalBulletMatt = multiplacation(T,RS);
    glUniformMatrix3fv(s->uModel,1,GL_TRUE,finalBulletMatt->matt);
    free(T);free(R);free(S);free(RS);free(finalBulletMatt);
    glDrawArrays(GL_TRIANGLES,0,6);
}
// dup bullets
//later i cant really focus. i feel sleepy
void _respawn_bullets(ship* sp,bullets* b,shader* s){
    if(b==NULL){
        printf("bullet dupped are null %p\n",b);
        return;
    }
    b->posx = 0.0f;
    b->posy = 0.0f;
}
void _spawn_dup_bullets(ship* sp,input* i,shader* s){
    if(i->shoot){
        cooldown -= 0.040f; // it might become  faster in high refresh monitors
        if(cooldown <= 0.0f){       
            for(int i=0;i<10;i++){
                if(b_list[i]==NULL){
                    b_list[i] = _init_bullets();
                    _respawn_bullets(sp,b_list[i],s);
                    b_list[i]->posx = sp->posx;
                    b_list[i]->posy = sp->posy;;
                    b_list[i]->vy = b_list[i]->muzzle_velocity;
                    //printf("dupped bullets: %p\n",b_list[i]);
                    break;
                }
            }
            cooldown = 1.0f;
        }
    }
    for(int i=0;i<10;i++){
        if(b_list[i]==NULL){continue;}
        b_list[i]->posy += b_list[i]->vy;
        _draw_bullet(s,b_list[i]);
        float dx = sp->posx - b_list[i]->posx;
        float dy = sp->posy - b_list[i]->posy;
        float finaldist = sqrtf(dx*dx+dy*dy);
        if(finaldist >= 3.0f){
            // delete bullets
            free(b_list[i]);
            b_list[i] = NULL;
            continue;
        }
    }
    
    
}










