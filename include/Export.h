// Export.h
#pragma once

#ifdef DOMINOLOGIC_EXPORTS
    #define DOMINO_API __declspec(dllexport)
#else
    #define DOMINO_API __declspec(dllimport)
#endif