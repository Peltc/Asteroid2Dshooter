#include<glad/gl.h>
#include<stdio.h>
#include<stdlib.h>
#include<GLFW/glfw3.h>
#include<stdbool.h>
#include<time.h>
#include"input.h"
#include"particles.h"
#include"shader.h"
#include"ship.h"
#include"matrix.h"
#include"asteroid.h"
#include"bullets.h"

#define X 800
#define Y 600
bool running = true;
GLFWwindow* window;
GLFWmonitor* monitor;
const GLFWvidmode* mode;
void _gameInfo(){
    printf("Game: Asteroid2Dshooter\n");
    printf("Developer: Pel\n");
    printf("Controls: A and D for right and left and left mouse for shooting.\n");

}
void _fixframeaspect(GLFWwindow* window, int f_w, int f_h){
    //int f_w, f_h;
    //glfwGetFramebufferSize(window,&f_w,&f_h);
    glViewport(0,0,f_w,f_h);
}
void _fix_window(){
    monitor = glfwGetPrimaryMonitor();
    mode = glfwGetVideoMode(monitor);
    float newx = (float)(mode->width-X) / 2.0f;
    float newy = (float)(mode->height-Y) / 2.0f;
    glfwSetWindowPos(window,newx,newy);
}
void _2Dworld(shader* s,ship* mainship){
    matrix* T = translation(0.0f,-mainship->posy - 0.6f);
    matrix* R = rotation(0.0f);
    matrix* S = scale(1.0f,1.0f);
    matrix* RS = multiplacation(R,S);
    matrix* finalmatt = multiplacation(T,RS);
    glUniformMatrix3fv(s->uMainMatrix,1,GL_TRUE,finalmatt->matt);
    free(T);free(R);free(S);free(RS);free(finalmatt);
}
void _ini_glfw(){
    _gameInfo();
    srand(time(NULL));
    glfwInit();
    window = glfwCreateWindow(X,Y,"Asteroid2Dshooter",NULL,NULL);
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1);
    _fix_window();
    glfwSetFramebufferSizeCallback(window,_fixframeaspect);
    shader* mainshader = _init_shader();
    ship* mainship = _init_shipdata();
    input* maininput = _init_input();
    particles* mainparticles = _init_particles();
    asteroid* mainasteroids = init_asteroid();
    bullets* mainbullet = _init_bullets();
    while(running){
        glfwPollEvents();
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glClearColor(0.0f,0.0f,0.0f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        _use_program(mainshader);
        // 2D objects
        glUniform1i(mainshader->uTexture,0);
        glUniform4f(mainshader->uColor,1.0f,1.0f,1.0f,1.0f);
        _draw_particles(mainparticles,mainshader);
        _draw_dupped_particles(mainshader,mainship);
        _draw_asteroid(mainasteroids,mainshader);
        _draw_dupped_asteroid(mainship,mainshader);
        //bullet:
        glUniform4f(mainshader->uColor,1.0f,1.0f,0.0f,1.0f);
        _draw_bullet(mainshader,mainbullet);
        _spawn_dup_bullets(mainship,maininput,mainshader);
        _adding_bulletToAsteroid(mainship,mainasteroids,mainbullet);
        //ship(player):
        glUniform1i(mainshader->uTexture,1);
        glUniform4f(mainshader->uColor,1.0f,1.0f,1.0f,1.0f);
        _draw_ship(mainship,mainshader);

        //other stuff 
        _2Dworld(mainshader,mainship);
        _mov_up(mainship);
        _MainInput(window,maininput);
        _controlMove(maininput,mainship); // initialize the input so i can use it here later
        if(glfwWindowShouldClose(window)||glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS){
            printf("program close\n");
            running = false;
        }
        glfwSwapBuffers(window);
    }
    glfwTerminate();
}
int main(int argv,char* args[]){
    _ini_glfw();
    return 0;
    
}
