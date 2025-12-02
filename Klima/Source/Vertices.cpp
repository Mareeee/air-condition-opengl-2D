#define _USE_MATH_DEFINES
#include "../Header/Vertices.h"
#include <string>
#include <cmath>
#include <map>
#define NUM_SLICES 40

float verticesRect[] = {
     -0.35f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f,
     -0.35f, 0.4f, 1.0f, 1.0f, 1.0f, 1.0f,
     0.35f, 0.4f, 1.0f, 1.0f, 1.0f, 1.0f,
     0.35f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f,
};

float verticesInfoDisplay1[] = {
     -0.3f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
     -0.3f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     -0.15f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     -0.15f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
};

float verticesInfoDisplay2[] = {
     -0.1f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
     -0.1f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.05f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.05f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
};

float verticesInfoDisplay3Background[] = {
     0.1f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.1f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.25f, 0.65f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.25f, 0.75f, 0.0f, 0.0f, 0.0f, 1.0f,
};

float verticesInfoDisplay3[] = {
     0.14f, 0.75f, 0.0f, 1.0f,
     0.14f, 0.65f, 0.0f, 0.0f,
     0.21f, 0.65f, 1.0f, 0.0f,
     0.21f, 0.75f, 1.0f, 1.0f,
};

float verticesPrečaga[] = {
     -0.3f, 0.475f, 0.75f, 0.75f, 0.75f, 1.0f,
     -0.3f, 0.45f, 0.75f, 0.75f, 0.75f, 1.0f,
     0.25f, 0.45f, 0.75f, 0.75f, 0.75f, 1.0f,
     0.25f, 0.475f, 0.75f, 0.75f, 0.75f, 1.0f,
};

float verticesPrečagaCover[] = {
     -0.3f, 0.475f, 0.5f, 0.5f, 0.5f, 1.0f,
     -0.3f, 0.45f, 0.5f, 0.5f, 0.5f, 1.0f,
     0.25f, 0.45f, 0.5f, 0.5f, 0.5f, 1.0f,
     0.25f, 0.475f, 0.5f, 0.5f, 0.5f, 1.0f,
};

float verticesLavor[] = {
     -0.3f, -0.8f, 1.0f, 1.0f, 1.0f, 0.5f,
     -0.3f, -0.4f, 1.0f, 1.0f, 1.0f, 0.5f,
     0.3f, -0.4f, 1.0f, 1.0f, 1.0f, 0.5f,
     0.3f, -0.8f, 1.0f, 1.0f, 1.0f, 0.5f,
};

float verticesVoda[] = {
     -0.29f, -0.77f, 0.0f, 0.5f, 1.0f, 1.0f,
     -0.29f, -0.78f, 0.0f, 0.5f, 1.0f, 1.0f,
     0.29f, -0.78f, 0.0f, 0.5f, 1.0f, 1.0f,
     0.29f, -0.77f, 0.0f, 0.5f, 1.0f, 1.0f,
};

float verticesLampica[(NUM_SLICES + 2) * 6];

std::map<std::string, float*> getVerticesMap() {
    std::map<std::string, float*> m;

    m["verticesRect"] = verticesRect;
    m["verticesInfoDisplay1"] = verticesInfoDisplay1;
    m["verticesInfoDisplay2"] = verticesInfoDisplay2;
    m["verticesInfoDisplay3Background"] = verticesInfoDisplay3Background;
    m["verticesInfoDisplay3"] = verticesInfoDisplay3;
    m["verticesPrečaga"] = verticesPrečaga;
    m["verticesPrečagaCover"] = verticesPrečagaCover;
    m["verticesLavor"] = verticesLavor;
    m["verticesVoda"] = verticesVoda;

    float xc = 0.3f, yc = (0.45f + 0.475f) / 2, r = 0.01f;
    verticesLampica[0] = xc;
    verticesLampica[1] = yc;
    verticesLampica[2] = 1.0f;
    verticesLampica[3] = 1.0f;
    verticesLampica[4] = 0.0f;
    verticesLampica[5] = 1.0f;
    for (int i = 1; i < NUM_SLICES + 2; ++i) {
        float angle = i * 2 * M_PI / NUM_SLICES;
        verticesLampica[i * 6] = cos(angle) * r + xc;
        verticesLampica[i * 6 + 1] = sin(angle) * 16 / 9 * r + yc;
        verticesLampica[i * 6 + 2] = 1.0f;
        verticesLampica[i * 6 + 3] = 1.0f;
        verticesLampica[i * 6 + 4] = 0.0f;
        verticesLampica[i * 6 + 5] = 1.0f;
    }

    m["verticesLampica"] = verticesLampica;

    return m;
}

std::map<std::string, size_t> getVerticesSizes() {
    std::map<std::string, size_t> s;

    s["verticesRect"] = sizeof(verticesRect);
    s["verticesInfoDisplay1"] = sizeof(verticesInfoDisplay1);
    s["verticesInfoDisplay2"] = sizeof(verticesInfoDisplay2);
    s["verticesInfoDisplay3Background"] = sizeof(verticesInfoDisplay3Background);
    s["verticesInfoDisplay3"] = sizeof(verticesInfoDisplay3);
    s["verticesPrečaga"] = sizeof(verticesPrečaga);
    s["verticesPrečagaCover"] = sizeof(verticesPrečagaCover);
    s["verticesLavor"] = sizeof(verticesLavor);
    s["verticesVoda"] = sizeof(verticesVoda);
    s["verticesLampica"] = sizeof(verticesLampica);

    return s;
}
