#pragma once
#include <map>
#include <string>

extern float verticesRect[];
extern float verticesInfoDisplay1[];
extern float verticesInfoDisplay2[];
extern float verticesInfoDisplay3Background[];
extern float verticesInfoDisplay3[];
extern float verticesPrecaga[];
extern float verticesPrecagaCover[];
extern float verticesLavor[];
extern float verticesVoda[];
extern float verticesLampica[];

std::map<std::string, float*> getVerticesMap();
std::map<std::string, size_t> getVerticesSizes();
