/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : main.cpp
Description : 3D Scene program entry point
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Application.h"

#include <cstdlib>

// Start the application and run the progam, keep our entry neat and tidy!
int main()
{
    Application application;

    if (!application.Initialise())
    {
        return EXIT_FAILURE;
    }

    application.Run();
    return EXIT_SUCCESS;
}