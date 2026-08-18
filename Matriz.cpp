#include "Matriz.h"
#include <math.h>
#include "Vertice.h"
#define PI 3.14159265358979323846

Vertice Matriz::MultiplicaPorVertice(Vertice v) {
   float x, y, z, w;

   x=matriz[0][0]*v.x + matriz[0][1]*v.y + matriz[0][2]*v.z + matriz[0][3]*v.w;
   y=matriz[1][0]*v.x + matriz[1][1]*v.y + matriz[1][2]*v.z + matriz[1][3]*v.w;
   z=matriz[2][0]*v.x + matriz[2][1]*v.y + matriz[2][2]*v.z + matriz[2][3]*v.w;
   w=matriz[3][0]*v.x + matriz[3][1]*v.y + matriz[3][2]*v.z + matriz[3][3]*v.w;

   return Vertice(x,y,z,w);
}

Matriz Matriz::RotacionX(float grados) {
   grados=grados*PI/180;
   matriz[0][0] = 1; matriz[0][1] = 0; matriz[0][2] = 0; matriz[0][3] = 0;
   matriz[1][0] = 0; matriz[1][1] = cos(grados); matriz[1][2] = -sin(grados); matriz[1][3] = 0;
   matriz[2][0] = 0; matriz[2][1] = sin(grados); matriz[2][2] = cos(grados); matriz[2][3] = 0;
   matriz[3][0] = 0; matriz[3][1] = 0; matriz[3][2] = 0; matriz[3][3] = 1;

   return matriz;
}

Matriz Matriz::RotacionY(float grados) {
   grados=grados*PI/180;
   matriz[0][0] = cos(grados); matriz[0][1] = 0; matriz[0][2] = sin(grados); matriz[0][3] = 0;
   matriz[1][0] = 0; matriz[1][1] = 1; matriz[1][2] = 0; matriz[1][3] = 0;
   matriz[2][0] = -sin(grados); matriz[2][1] = 0; matriz[2][2] = cos(grados); matriz[2][3] = 0;
   matriz[3][0] = 0; matriz[3][1] = 0; matriz[3][2] = 0; matriz[3][3] = 1;

   return matriz;
}

Matriz Matriz::RotacionZ(float grados) {
   grados=grados*PI/180;
   matriz[0][0] = cos(grados); matriz[0][1] = -sin(grados); matriz[0][2] = 0; matriz[0][3] = 0;
   matriz[1][0] = sin(grados); matriz[1][1] = cos(grados); matriz[1][2] = 0; matriz[1][3] = 0;
   matriz[2][0] = 0; matriz[2][1] = 0; matriz[2][2] = 1; matriz[2][3] = 0;
   matriz[3][0] = 0; matriz[3][1] = 0; matriz[3][2] = 0; matriz[3][3] = 1;

   return matriz;
}

Matriz Matriz::Traslacion(float ejeX, float ejeY, float ejeZ) {
   matriz[0][0] = 1; matriz[0][1] = 0; matriz[0][2] = 0; matriz[0][3] = ejeX;
   matriz[1][0] = 0; matriz[1][1] = 1; matriz[1][2] = 0; matriz[1][3] = ejeY;
   matriz[2][0] = 0; matriz[2][1] = 0; matriz[2][2] = 1; matriz[2][3] = ejeZ;
   matriz[3][0] = 0; matriz[3][1] = 0; matriz[3][2] = 0; matriz[3][3] = 1;

   return matriz;
}