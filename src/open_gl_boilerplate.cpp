// Ensure GLAD is generated for OpenGL 4.6 Core, and you link GLM.

// ----------------- Includes -----------------
#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <cstddef> // offsetof

#include "frag_shader.h"
#include "vertex_shader.h"
#include "constants.h"

// ----------------- Minimal shader helpers -----------------
static GLuint compile_shader(GLenum type, const char* src) {
    GLuint sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, nullptr);
    glCompileShader(sh);
    GLint ok = 0; glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0; glGetShaderiv(sh, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(sh, len, nullptr, log.data());
        std::cerr << "Shader compile error:\n" << log << std::endl;
        glDeleteShader(sh);
        return 0;
    }
    return sh;
}

static GLuint link_program(GLuint vs, GLuint fs) {
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    GLint ok = 0; glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint len = 0; glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        std::cerr << "Program link error:\n" << log << std::endl;
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

int glfw_boilerplate(struct grid_element grid[NUMX][NUMY]) {
    // ----------------- Init GLFW: request OpenGL 4.6 Core -----------------
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    const int windowWidth = 1280;
    const int windowHeight = 720;
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "OpenGL 4.6 Instanced Grid", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // vsync optional

    // ----------------- Load GL via GLAD (4.6 core) -----------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // ----------------- Create shaders & program -----------------
    
    GLuint vs = compile_shader(GL_VERTEX_SHADER, kVertexShaderSrc);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, kFragmentShaderSrc);
    GLuint program = link_program(vs, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);

    // ----------------- Create VAO (DSA) -----------------
    GLuint vao = 0;
    glCreateVertexArrays(1, &vao);

    // ----------------- Quad geometry buffer (DSA) -----------------
    
    GLuint quadBuf = 0;
    glCreateBuffers(1, &quadBuf);
    glNamedBufferStorage(quadBuf, sizeof(quad), quad, 0); // immutable storage

    // Bind quad buffer to VAO binding index 0
    glVertexArrayVertexBuffer(vao, /*bindingindex*/0, quadBuf, /*offset*/0, /*stride*/sizeof(GLfloat) * 2);
    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(vao, /*attribindex*/0, /*size*/2, GL_FLOAT, GL_FALSE, /*relativeoffset*/0);
    glVertexArrayAttribBinding(vao, /*attribindex*/0, /*bindingindex*/0);

    // ----------------- Instance buffer: upload entire struct array (DSA) -----------------
    GLuint instanceBuf = 0;
    glCreateBuffers(1, &instanceBuf);
    // sizeof(grid) = NUMX * NUMY * sizeof(grid_element)
    glNamedBufferStorage(instanceBuf, NUMX * NUMY * sizeof(struct grid_element), &grid[0][0], 0);

    // Bind instance buffer to VAO binding index 1
    // Binding offset = offsetof(grid_element, x), stride = sizeof(grid_element)
    glVertexArrayVertexBuffer(vao, /*bindingindex*/1, instanceBuf,
                              /*offset*/offsetof(grid_element, x),
                              /*stride*/sizeof(grid_element));

    // Per-instance integer attribute for x,y (ivec2) at location 1
    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribIFormat(vao, /*attribindex*/1, /*size*/2, GL_INT, /*relativeoffset*/0);
    glVertexArrayAttribBinding(vao, /*attribindex*/1, /*bindingindex*/1);
    glVertexArrayBindingDivisor(vao, /*bindingindex*/1, /*divisor*/1);

    // ----------------- Uniforms (DSA: glProgramUniform*) -----------------

    GLint locProj   = glGetUniformLocation(program, "uProj");
    GLint locSize   = glGetUniformLocation(program, "uSize");
    GLint locOrigin = glGetUniformLocation(program, "uOrigin");
    GLint locColor  = glGetUniformLocation(program, "uColor");
    // Initial framebuffer size and projection
    int fbW = 0, fbH = 0;
    glfwGetFramebufferSize(window, &fbW, &fbH);
    glViewport(0, 0, fbW, fbH);

    glm::mat4 uProj = glm::ortho(0.0f, float(fbW),
            float(fbH), 0.0f,
            -1.0f, 1.0f);

    glProgramUniformMatrix4fv(program, locProj, 1, GL_FALSE, glm::value_ptr(uProj));
    glProgramUniform1f(program, locSize, GRIDSIZE);
    glProgramUniform2f(program, locOrigin, 0.0f, 0.0f);
    glProgramUniform4f(program, locColor, 0.2f, 0.7f, 0.1f, 1.0f);

    // ----------------- Render state -----------------
    glViewport(0, 0, windowWidth, windowHeight);
    glClearColor(0.00f, 0.00f, 0.00f, 1.0f);

    // ----------------- Render loop -----------------
    const GLsizei instanceCount = NUMX * NUMY;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Update framebuffer size if it changed (works on Wayland/HiDPI)
        int newFbW, newFbH;
        glfwGetFramebufferSize(window, &newFbW, &newFbH);
        if (newFbW != fbW || newFbH != fbH) {
            fbW = newFbW; fbH = newFbH;
            glViewport(0, 0, fbW, fbH);
            uProj = glm::ortho(0.0f, float(fbW),
                               float(fbH), 0.0f,
                               -1.0f, 1.0f);
            glProgramUniformMatrix4fv(program, locProj, 1, GL_FALSE, glm::value_ptr(uProj));
        }

        glClearColor(0.00f, 0.00f, 0.00f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, instanceCount);
        glBindVertexArray(0);
        glUseProgram(0);

        glfwSwapBuffers(window);
    }

    // ----------------- Cleanup -----------------
    glDeleteBuffers(1, &instanceBuf);
    glDeleteBuffers(1, &quadBuf);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

