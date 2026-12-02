#include "gl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GLFWglproc gl_fn[GLI_COUNT];

int        gl_load(void) {
#define GLFN(ret, name, args) #name "\0"
    static const char names[] = GL_FUNCS(GLFN);
#undef GLFN
    int         ok = 1;
    const char *n  = names;
    for (int i = 0; i < GLI_COUNT; i++, n += strlen(n) + 1) {
        gl_fn[i] = glfwGetProcAddress(n);
        if (!gl_fn[i]) {
            fprintf(stderr, "GL: missing %s\n", n);
            ok = 0;
        }
    }
    return ok;
}

static GLuint compile(GLenum type, const char *src) {
    GLuint s = GL(glCreateShader)(type);
    GL(glShaderSource)(s, 1, &src, NULL);
    GL(glCompileShader)(s);
    GLint ok = 0;
    GL(glGetShaderiv)(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        GL(glGetShaderInfoLog)(s, sizeof(log), NULL, log);
        fprintf(stderr, "shader: %s\n", log);
    }
    return s;
}

GLuint gl_program(const char *vs, const char *fs) {
    GLuint v = compile(GL_VERTEX_SHADER, vs), f = compile(GL_FRAGMENT_SHADER, fs);
    GLuint p = GL(glCreateProgram)();
    GL(glAttachShader)(p, v);
    GL(glAttachShader)(p, f);
    GL(glBindAttribLocation)(p, 0, "aPos");
    GL(glBindAttribLocation)(p, 1, "aNormal");
    GL(glBindAttribLocation)(p, 2, "aColor");
    GL(glLinkProgram)(p);
    GLint ok = 0;
    GL(glGetProgramiv)(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        GL(glGetProgramInfoLog)(p, sizeof(log), NULL, log);
        fprintf(stderr, "program: %s\n", log);
    }
    GL(glDeleteShader)(v);
    GL(glDeleteShader)(f);
    return p;
}

void gl_batch_init(glbatch_t *b, GLenum mode) {
    memset(b, 0, sizeof(*b));
    b->mode = mode;
    GL(glGenVertexArrays)(1, &b->vao);
    GL(glGenBuffers)(1, &b->vbo);
    GL(glBindVertexArray)(b->vao);
    GL(glBindBuffer)(GL_ARRAY_BUFFER, b->vbo);
    GL(glVertexAttribPointer)(0, 3, GL_FLOAT, GL_FALSE, 40, (void *)0);
    GL(glVertexAttribPointer)(1, 3, GL_FLOAT, GL_FALSE, 40, (void *)12);
    GL(glVertexAttribPointer)(2, 4, GL_FLOAT, GL_FALSE, 40, (void *)24);
    GL(glEnableVertexAttribArray)(0);
    GL(glEnableVertexAttribArray)(1);
    GL(glEnableVertexAttribArray)(2);
    GL(glBindVertexArray)(0);
}

void gl_batch_clear(glbatch_t *b) {
    b->n        = 0;
    b->uploaded = 0;
}

void gl_batch_vertex(glbatch_t *b, const float p[3], const float n[3], const float c[4]) {
    if (b->n == b->cap) {
        b->cap = b->cap ? b->cap * 2 : 4096;
        b->v   = realloc(b->v, sizeof(float) * 10 * (size_t)b->cap);
    }
    float *d = b->v + 10 * b->n++;
    memcpy(d, p, 12);
    memcpy(d + 3, n, 12);
    memcpy(d + 6, c, 16);
}

void gl_batch_upload(glbatch_t *b) {
    GL(glBindBuffer)(GL_ARRAY_BUFFER, b->vbo);
    GL(glBufferData)(GL_ARRAY_BUFFER, (GLsizeiptr_t)(sizeof(float) * 10 * (size_t)b->n), b->v, GL_DYNAMIC_DRAW);
    b->uploaded = 1;
}

void gl_batch_draw(glbatch_t *b) {
    if (!b->n) return;
    if (!b->uploaded) gl_batch_upload(b);
    GL(glBindVertexArray)(b->vao);
    glDrawArrays(b->mode, 0, b->n);
    GL(glBindVertexArray)(0);
}

void gl_batch_free(glbatch_t *b) {
    if (b->vbo) GL(glDeleteBuffers)(1, &b->vbo);
    if (b->vao) GL(glDeleteVertexArrays)(1, &b->vao);
    free(b->v);
    memset(b, 0, sizeof(*b));
}
