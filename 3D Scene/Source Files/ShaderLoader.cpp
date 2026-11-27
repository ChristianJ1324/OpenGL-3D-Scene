/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : ShaderLoader.cpp
Description : Loads compiles and joins the OpenGL shader files
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "ShaderLoader.h"
#include <fstream>
#include <iostream>
#include <sstream>

// Compile both shader stages then join them into one usable program
GLuint ShaderLoader::CreateProgram(
    const char* szVertexShaderFilename,
    const char* szFragmentShaderFilename)
{
    // Each stage is checked on its own before trying to link the pair
    GLuint uiVertexShader = CreateShader(
        GL_VERTEX_SHADER,
        szVertexShaderFilename);
    GLuint uiFragmentShader = CreateShader(
        GL_FRAGMENT_SHADER,
        szFragmentShaderFilename);

    if (uiVertexShader == 0 || uiFragmentShader == 0)
    {
        glDeleteShader(uiVertexShader);
        glDeleteShader(uiFragmentShader);
        return 0;
    }

    // Join the vertex output to the fragment shader input
    GLuint uiProgram = glCreateProgram();
    glAttachShader(uiProgram, uiVertexShader);
    glAttachShader(uiProgram, uiFragmentShader);
    glLinkProgram(uiProgram);

    GLint iLinkResult = GL_FALSE;
    glGetProgramiv(uiProgram, GL_LINK_STATUS, &iLinkResult);

    if (iLinkResult == GL_FALSE)
    {
        std::cout << "Shader program failed to link\n";
        glDeleteProgram(uiProgram);
        uiProgram = 0;
    }

    // linked programs keep what they need so the separate stages can go
    glDeleteShader(uiVertexShader);
    glDeleteShader(uiFragmentShader);
    return uiProgram;
}

// Read and compile one shader file into the requested stage type
GLuint ShaderLoader::CreateShader(
    GLenum shaderType,
    const char* szShaderFilename)
{
    std::string shaderCode = ReadShaderFile(szShaderFilename);

    if (shaderCode.empty())
    {
        return 0;
    }

    // OpenGL needs a pointer to the source text before it can compile it
    GLuint uiShader = glCreateShader(shaderType);
    const GLchar* pShaderSource = shaderCode.c_str();
    glShaderSource(uiShader, 1, &pShaderSource, nullptr);
    glCompileShader(uiShader);

    GLint iCompileResult = GL_FALSE;
    glGetShaderiv(uiShader, GL_COMPILE_STATUS, &iCompileResult);

    if (iCompileResult == GL_FALSE)
    {
        std::cout << "Shader failed to compile: " << szShaderFilename << "\n";
        glDeleteShader(uiShader);
        return 0;
    }

    return uiShader;
}

// Read the whole shader file as one string for OpenGL
std::string ShaderLoader::ReadShaderFile(const char* szFilename)
{
    std::ifstream shaderFile(szFilename);

    if (!shaderFile.good())
    {
        std::cout << "Cannot read shader file: "
                  << szFilename
                  << "\n";
        return "";
    }

    // stream buffer keeps the read small and easy to follow
    std::stringstream shaderStream;
    shaderStream << shaderFile.rdbuf();
    return shaderStream.str();
}