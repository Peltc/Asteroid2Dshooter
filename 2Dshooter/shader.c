#include<glad/gl.h>
#include"shader.h"
#include<stdlib.h>
#include<stdio.h>
char infolog[512];
GLint success;
shader* _init_shader(){
    shader* s = malloc(sizeof(shader));
    if(s==NULL){
        printf("shader is NULL\n");
    } else{
        //printf("shader Exist!\n");
    }
    const char* fmshader = 
        "#version 120\n"
        "uniform sampler2D uTex;\n"
        "varying vec2 vTexCoords;\n"
        "uniform vec4 uUseColor;\n"
        "uniform bool usetexture;\n"
        "void main(){\n"
        "if(usetexture){\n"
        "   gl_FragColor = texture2D(uTex,vTexCoords) * uUseColor; //what is this equation?\n"
        "}\n"
        "else{\n"
        "   gl_FragColor = uUseColor;\n"
        "}\n"
        "}\n";
    const char* vtshader = 
        "#version 120\n"
        "attribute vec2 aMainPos;\n"
        "attribute vec2 aTexCoords;\n"
        "varying vec2 vTexCoords;\n"
        "uniform mat3 uMainMatt;\n"
        "uniform mat3 uModel;\n"
        "void main(){\n"
        "   vTexCoords = aTexCoords;\n"
        "   vec3 pos = uMainMatt * uModel * vec3(aMainPos.x,aMainPos.y,1.0);\n"
        "   gl_Position = vec4(pos.x,pos.y,0.0,1.0);\n"
        "}\n";
    s->fmSource = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(s->fmSource,1,&fmshader,NULL);
    glCompileShader(s->fmSource); //i got wrong here
    s->vtSource = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(s->vtSource,1,&vtshader,NULL);
    glCompileShader(s->vtSource);
    s->program = glCreateProgram();
    glAttachShader(s->program,s->fmSource);
    glAttachShader(s->program,s->vtSource);
    glBindAttribLocation(s->program,0,"aMainPos");
    glBindAttribLocation(s->program,1,"aTexCoords");
    _checkErrorFM(s);
    _checkErrorVT(s);
    glLinkProgram(s->program);
    s->uTexture = glGetUniformLocation(s->program,"usetexture");
    s->uMainMatrix = glGetUniformLocation(s->program,"uMainMatt");
    s->uModel = glGetUniformLocation(s->program,"uModel");
    s->uColor = glGetUniformLocation(s->program,"uUseColor");
    return s;
}
void _checkErrorFM(shader* s){
    glGetShaderiv(s->fmSource,GL_COMPILE_STATUS,&success);
    if(!success){
        glGetShaderInfoLog(s->fmSource,512,NULL,infolog);
        printf("Fragment Error: %s\n", infolog);
    }
}
void _checkErrorVT(shader* s){
    glGetShaderiv(s->vtSource,GL_COMPILE_STATUS,&success);
    if(!success){
        glGetShaderInfoLog(s->vtSource,512,NULL,infolog);
        printf("Vertex Error: %s\n", infolog);
    }
}
void _use_program(shader* s){
    glUseProgram(s->program);
}









