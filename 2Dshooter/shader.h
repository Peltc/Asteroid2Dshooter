#pragma once
#include<glad/gl.h>
typedef struct {
    GLuint program;
    GLint fmSource, vtSource;
    GLuint uMainMatrix,uModel,uColor,uTexture;
} shader;
shader* _init_shader();
void _use_program(shader* s);
void _checkErrorFM(shader* s);
void _checkErrorVT(shader* s);


