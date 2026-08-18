#pragma once
#include <vector>
#include "Vertice.h"
#include "Cara.h"
#include "Matriz.h"

using std::vector;


class Objeto
{
    public:
        vector<Vertice> vertices;
        vector<Cara> caras;
        Matriz matrizModelo;

    Objeto() {}

    Objeto(vector<Vertice> v, vector<Cara> c)
    {
        this->vertices = v;
        this->caras = c;
    }
};