#pragma once

class Vertice
{
public:
    float x, y, z, w;
    float nx, ny, nz; // Añadido para iluminación Gouraud

    Vertice(float x=0, float y=0, float z=0, float w=1)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
        this->nx = 0.0f;
        this->ny = 0.0f;
        this->nz = 0.0f;
    }
};