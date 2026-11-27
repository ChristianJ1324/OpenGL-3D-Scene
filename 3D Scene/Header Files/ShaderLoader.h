/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : ShaderLoader.h
Description : Shader file loading compilation and linking
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <string>
#include <glew.h>

// Load the two shader stages and join them into one program
class ShaderLoader
{
public:
    static GLuint CreateProgram(
        const char* szVertexShaderFilename,
        const char* szFragmentShaderFilename);

private:
    ShaderLoader() = delete;
    ~ShaderLoader() = delete;

    static GLuint CreateShader(
        GLenum shaderType,
        const char* szShaderFilename);

    static std::string ReadShaderFile(const char* szFilename);
};