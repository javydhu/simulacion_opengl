#pragma once
#include <cstring> // Agrega esto arriba

#include "Vertice.h"

class Matriz
{
public:
    float matriz[4][4];

    Matriz(float matriz[4][4]) {
        memcpy(this->matriz, matriz, 16 * sizeof(float));
    }

    Matriz() {
        matriz[0][0] = 1; matriz[0][1] = 0; matriz[0][2] = 0; matriz[0][3] = 0;
        matriz[1][0] = 0; matriz[1][1] = 1; matriz[1][2] = 0; matriz[1][3] = 0;
        matriz[2][0] = 0; matriz[2][1] = 0; matriz[2][2] = 1; matriz[2][3] = 0;
        matriz[3][0] = 0; matriz[3][1] = 0; matriz[3][2] = 0; matriz[3][3] = 1;
    }
    Vertice MultiplicaPorVertice(Vertice v);

    Matriz RotacionX(float grados);
    Matriz RotacionY(float grados);
    Matriz RotacionZ(float grados);
    Matriz Traslacion(float ejeX, float ejeY, float ejeZ);

};
