#pragma once
#include<GLFW/glfw3.h>
#include<stdbool.h>

typedef struct {
    bool goright;
    bool goleft;
    bool shoot;
} input;
void _MainInput(GLFWwindow* window,input* i);
input* _init_input();


