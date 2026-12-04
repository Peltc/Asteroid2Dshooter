#include<GLFW/glfw3.h>
#include"input.h"
#include<stdlib.h>
input* _init_input(){
    input* i = malloc(sizeof(input));
    i->goleft = false;
    i->goright = false;
    i->shoot = false;
    return i;
}
void _MainInput(GLFWwindow* window,input* i){
    int right = glfwGetKey(window,GLFW_KEY_D);
    int left = glfwGetKey(window,GLFW_KEY_A);
    i->goleft = false;
    i->goright = false;
    i->shoot = false;
    if(right == GLFW_PRESS){
        i->goright = true;
    }
    if(left == GLFW_PRESS){
        i->goleft = true;
    }

    // mouse
    int m1 = glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT);
    if(m1==GLFW_PRESS){
        i->shoot = true;
    }

    


}

