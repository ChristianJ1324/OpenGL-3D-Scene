/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : TextureLoader.h
Description : Loads image files and creates texture objects
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <glew.h>
#include <array>

// added the texture loader class so image loading doesnt cramp the window setup
class TextureLoader
{
public:
    static GLuint LoadTexture(const char* szFilename, bool bRepeat = true);
    static void DeleteTexture(GLuint& ruiTexture);
    static GLuint LoadCubemap(const std::array<const char*, 6>& raFilenames);

private:
    TextureLoader() = delete;
    ~TextureLoader() = delete;
};