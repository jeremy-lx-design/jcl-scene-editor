/*
 * Minimal OpenGL 3.2 core function loader (just what the editor uses),
 * resolved through glfwGetProcAddress. Avoids a glad/gl3w dependency.
 */
#pragma once

#include <stddef.h>

#include <GLFW/glfw3.h>

#ifdef _WIN32
#define GLAPI_CALL __stdcall
#else
#define GLAPI_CALL
#endif

typedef char      GLchar;
typedef ptrdiff_t GLsizeiptr_t;

#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW 0x88E4
#endif
#ifndef GL_DYNAMIC_DRAW
#define GL_DYNAMIC_DRAW 0x88E8
#endif
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif
#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D
#endif

/* X(ret, name, args) for each GL function the editor uses */
#define GL_FUNCS(X)                                                                           \
    X(GLuint, glCreateShader, (GLenum))                                                       \
    X(void, glShaderSource, (GLuint, GLsizei, const GLchar *const *, const GLint *))          \
    X(void, glCompileShader, (GLuint))                                                        \
    X(void, glGetShaderiv, (GLuint, GLenum, GLint *))                                         \
    X(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *))                       \
    X(GLuint, glCreateProgram, (void))                                                        \
    X(void, glAttachShader, (GLuint, GLuint))                                                 \
    X(void, glBindAttribLocation, (GLuint, GLuint, const GLchar *))                           \
    X(void, glLinkProgram, (GLuint))                                                          \
    X(void, glGetProgramiv, (GLuint, GLenum, GLint *))                                        \
    X(void, glGetProgramInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *))                      \
    X(void, glDeleteShader, (GLuint))                                                         \
    X(void, glUseProgram, (GLuint))                                                           \
    X(GLint, glGetUniformLocation, (GLuint, const GLchar *))                                  \
    X(void, glUniformMatrix4fv, (GLint, GLsizei, GLboolean, const GLfloat *))                 \
    X(void, glUniform3fv, (GLint, GLsizei, const GLfloat *))                                  \
    X(void, glUniform4fv, (GLint, GLsizei, const GLfloat *))                                  \
    X(void, glUniform1f, (GLint, GLfloat))                                                    \
    X(void, glGenVertexArrays, (GLsizei, GLuint *))                                           \
    X(void, glBindVertexArray, (GLuint))                                                      \
    X(void, glDeleteVertexArrays, (GLsizei, const GLuint *))                                  \
    X(void, glGenBuffers, (GLsizei, GLuint *))                                                \
    X(void, glBindBuffer, (GLenum, GLuint))                                                   \
    X(void, glBufferData, (GLenum, GLsizeiptr_t, const void *, GLenum))                       \
    X(void, glDeleteBuffers, (GLsizei, const GLuint *))                                       \
    X(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *)) \
    X(void, glEnableVertexAttribArray, (GLuint))

#define GLFN(ret, name, args) typedef ret(GLAPI_CALL *PFN_##name) args;
GL_FUNCS(GLFN)
#undef GLFN
#define GLFN(ret, name, args) GLI_##name,
enum { GL_FUNCS(GLFN) GLI_COUNT };
#undef GLFN

/* Loaded entry points; call as GL(glUseProgram)(prog). */
extern GLFWglproc gl_fn[GLI_COUNT];
#define GL(name) ((PFN_##name)gl_fn[GLI_##name])

/* Load the function pointers. Needs a current context. Returns false if any is missing. */
int    gl_load(void);

/* Compile + link a program; attribute 0 = pos, 1 = normal, 2 = color. */
GLuint gl_program(const char *vs, const char *fs);

/* A batch of colored, lit triangles or lines: 10 floats per vertex (pos, normal, rgba). */
typedef struct {
    GLuint vao, vbo;
    float *v;      /* CPU copy */
    int    n, cap; /* vertices */
    GLenum mode;   /* GL_TRIANGLES or GL_LINES */
    int    uploaded;
} glbatch_t;

void gl_batch_init(glbatch_t *b, GLenum mode);
void gl_batch_clear(glbatch_t *b);
void gl_batch_vertex(glbatch_t *b, const float p[3], const float n[3], const float c[4]);
void gl_batch_upload(glbatch_t *b);
void gl_batch_draw(glbatch_t *b);
void gl_batch_free(glbatch_t *b);
