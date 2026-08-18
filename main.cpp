#include <stdio.h>
#include <GL/freeglut.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <cstring>
#include <vector>
#include <algorithm>
#include "Objeto.h"

#define N 1000
#define PI 3.14159265f
GLFWwindow* window;
std::vector<Objeto> modelos;

float tiempoAnimacion = 0.0f;
char fpsText[30] = "FPS: 0";
bool modoGouraud = true;

float camOffsetX = 0.0f;
float camOffsetY = 0.0f;

struct Foco {
    float px, py, pz;
    float dx, dy, dz;
    float r, g, b;
};

std::vector<Foco> luces;
std::vector<std::vector<Vertice>> normalesVertices;

void leer_focos() {
    FILE* f = fopen("luces.txt", "r");
    if (f == NULL) {
        // Focos de respaldo por defecto si no existe el archivo
        printf("Archivo luces.txt no encontrado");
        luces.push_back({0.0f, 10.0f, 10.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.5f, 0.5f});
        luces.push_back({10.0f, 5.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.5f, 1.0f, 0.5f});
        luces.push_back({-10.0f, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.5f, 0.5f, 1.0f});
        return;
    }
    float px, py, pz, dx, dy, dz, r, g, b;
    while (fscanf(f, "%f %f %f %f %f %f %f %f %f", &px, &py, &pz, &dx, &dy, &dz, &r, &g, &b) == 9) {
        luces.push_back({px, py, pz, dx, dy, dz, r, g, b});
    }
    fclose(f);
}

std::vector<Objeto> leer_archivo(){
   FILE *f;
   std::vector<Vertice> vertices_globales;
   Objeto obj_actual;
   bool leyendo_caras = false;

   char nom_arch[N] = "proyecto5.obj";
   char linea[N];
   float x, y, z;

   printf("Leyendo archivo: %s\n", nom_arch);
   f = fopen(nom_arch, "r");
   if (f == NULL) {
       printf("No se pudo abrir el archivo.\n");
       return modelos;
   }

   while(fgets(linea, N, f) != NULL){
       if(linea[0] == 'v' && linea[1] == ' '){
           if(sscanf(linea, "v %f %f %f", &x, &y, &z) == 3){
               vertices_globales.push_back(Vertice(x, y, z, 1));
           }
       }
       else if(linea[0] == 'o' || linea[0] == 'g'){
           if(leyendo_caras){
               modelos.push_back(obj_actual);
               obj_actual.caras.clear();
               leyendo_caras = false;
           }
       }
       else if(linea[0] == 'f'){
           leyendo_caras = true;
           int a, b, c;
           if(sscanf(linea, "f %d/%*s %d/%*s %d/%*s", &a, &b, &c) >= 3 ||
              sscanf(linea, "f %d//%*d %d//%*d %d//%*d", &a, &b, &c) >= 3 ||
              sscanf(linea, "f %d %d %d", &a, &b, &c) >= 3)
           {
               obj_actual.caras.push_back(Cara(a-1, b-1, c-1));
           }
       }
   }

   if(leyendo_caras){
       modelos.push_back(obj_actual);
   }
   fclose(f);

   for(size_t i = 0; i < modelos.size(); i++){
       modelos[i].vertices = vertices_globales;
   }

   normalesVertices.resize(modelos.size());
   for(size_t i = 0; i < modelos.size(); i++) {
       normalesVertices[i].resize(modelos[i].vertices.size(), Vertice(0.0f, 0.0f, 0.0f, 0.0f));
       for(size_t j = 0; j < modelos[i].caras.size(); j++) {
           Vertice v1 = modelos[i].vertices[modelos[i].caras[j].v1];
           Vertice v2 = modelos[i].vertices[modelos[i].caras[j].v2];
           Vertice v3 = modelos[i].vertices[modelos[i].caras[j].v3];

           float ux = v2.x - v1.x, uy = v2.y - v1.y, uz = v2.z - v1.z;
           float vx = v3.x - v1.x, vy = v3.y - v1.y, vz = v3.z - v1.z;
           float nx = uy*vz - uz*vy;
           float ny = uz*vx - ux*vz;
           float nz = ux*vy - uy*vx;

           normalesVertices[i][modelos[i].caras[j].v1].x += nx;
           normalesVertices[i][modelos[i].caras[j].v1].y += ny;
           normalesVertices[i][modelos[i].caras[j].v1].z += nz;

           normalesVertices[i][modelos[i].caras[j].v2].x += nx;
           normalesVertices[i][modelos[i].caras[j].v2].y += ny;
           normalesVertices[i][modelos[i].caras[j].v2].z += nz;

           normalesVertices[i][modelos[i].caras[j].v3].x += nx;
           normalesVertices[i][modelos[i].caras[j].v3].y += ny;
           normalesVertices[i][modelos[i].caras[j].v3].z += nz;
       }
       for(size_t v = 0; v < normalesVertices[i].size(); v++) {
           float mag = sqrt(normalesVertices[i][v].x*normalesVertices[i][v].x + normalesVertices[i][v].y*normalesVertices[i][v].y + normalesVertices[i][v].z*normalesVertices[i][v].z);
           if(mag > 0.0f) {
               normalesVertices[i][v].x /= mag;
               normalesVertices[i][v].y /= mag;
               normalesVertices[i][v].z /= mag;
           }
       }
   }

   printf("Se encontraron %zu objetos\n", modelos.size());
   return modelos;
}

void calcularIluminacionManual(float vx, float vy, float vz, float nx, float ny, float nz, float rBase, float gBase, float bBase) {
    float rTotal = rBase * 0.15f;
    float gTotal = gBase * 0.15f;
    float bTotal = bBase * 0.15f;

    for (size_t k = 0; k < luces.size(); k++) {

        // Obtener la direccion de la luz
        float lx = luces[k].px - luces[k].dx;
        float ly = luces[k].py - luces[k].dy;
        float lz = luces[k].pz - luces[k].dz;

        // Normalizar
        float magL = sqrt(lx*lx + ly*ly + lz*lz);
        if(magL > 0.0f) { lx /= magL; ly /= magL; lz /= magL; }

        // La normal de la cara (nx, ny, nz) ya viene normalizada

        // Realizar el producto punto
        float dot = nx*lx + ny*ly + nz*lz;

        if (dot > 0.0f) {
            rTotal += rBase * luces[k].r * dot;
            gTotal += gBase * luces[k].g * dot;
            bTotal += bBase * luces[k].b * dot;
        }
    }

    // Aplicamos los colores asegurándonos de que no superen el valor de 1
    glColor3f(std::min(rTotal, 1.0f), std::min(gTotal, 1.0f), std::min(bTotal, 1.0f));
}
void dibujarTexto2D(const char* texto, float x, float y) {
   glMatrixMode(GL_PROJECTION);
   glPushMatrix();
   glLoadIdentity();
   gluOrtho2D(0.0, 800.0, 0.0, 600.0);

   glMatrixMode(GL_MODELVIEW);
   glPushMatrix();
   glLoadIdentity();

   glDisable(GL_DEPTH_TEST);
   glColor3f(1.0f, 1.0f, 1.0f);
   glRasterPos2f(x, y);

   for (size_t i = 0; i < strlen(texto); i++) {
       glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, texto[i]);
   }

   glEnable(GL_DEPTH_TEST);
   glMatrixMode(GL_PROJECTION);
   glPopMatrix();
   glMatrixMode(GL_MODELVIEW);
   glPopMatrix();
}

void init(void)
{
   glClearColor(0.1f, 0.15f, 0.2f, 1.0f); // Color de fondo cielo oscuro
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
   glEnable(GL_DEPTH_TEST);
}

void display(void)
{
   glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   gluPerspective(45.0f, (float)800 / (float)600, 0.1f, 100.0f);


   //TIEMPOS
   float t_fase1 = tiempoAnimacion / 2.0f;
   if (t_fase1 > 1.0f) t_fase1 = 1.0f;

   float t_fase2 = 0.0f;
   float t_obj2 = 0.0f;
   if (tiempoAnimacion > 2.0f) {
       t_fase2 = (tiempoAnimacion - 2.0f) / 6.0f; // Duracion bezier
       if (t_fase2 > 1.0f) t_fase2 = 1.0f;

       t_obj2 = (tiempoAnimacion - 2.0f) / 2.0f;  // Duración independiente
       if (t_obj2 > 1.0f) t_obj2 = 1.0f;
   }

   float t_fase3 = 0.0f;
   if (tiempoAnimacion > 6.0f) {
       t_fase3 = (tiempoAnimacion - 6.0f) / 3.0f; // Duración dip
       if (t_fase3 > 1.0f) t_fase3 = 1.0f;
   }

   float t_fase4 = 0.0f;
   if (tiempoAnimacion > 8.0f) {
       t_fase4 = (tiempoAnimacion - 8.0f) / 1.5f; // Duración rotacion
       if (t_fase4 > 1.0f) t_fase4 = 1.0f;
   }
   float despX_Fase1 = t_fase1 * 5.0f;
   float despY_Obj2 = t_obj2 * -4.0f;

   //BEZIER OBJETO 3
   float mt3 = 1.0f - t_fase2;
   float bzX3 = mt3*mt3*mt3*0.0f + 3*mt3*mt3*t_fase2*2.0f + 3*mt3*t_fase2*t_fase2*4.0f + t_fase2*t_fase2*t_fase2*22.0f; //X
   float bzY3 = mt3*mt3*mt3*0.0f + 3*mt3*mt3*t_fase2*4.0f + 3*mt3*t_fase2*t_fase2*6.0f + t_fase2*t_fase2*t_fase2*0.0f; //Y

   //BEZIER OBJETO 4
   float mt4 = 1.0f - t_fase2;
   float bzX4 = mt4*mt4*mt4*0.0f + 3*mt4*mt4*t_fase2*-1.0f + 3*mt4*t_fase2*t_fase2*3.0f + t_fase2*t_fase2*t_fase2*22.0f; //X
   float bzY4 = mt4*mt4*mt4*0.0f + 3*mt4*mt4*t_fase2*5.0f + 3*mt4*t_fase2*t_fase2*-2.0f + t_fase2*t_fase2*t_fase2*0.0f; //Y

   float despY_Dip = sin(t_fase3 * PI) * -2.0f;
   float rotX_Final = t_fase4 * 180.0f;

   float objX = despX_Fase1 + bzX3;
   float objY = bzY3 + despY_Dip;

   float cx = 0, cy = 0, cz = 0;
   if (modelos.size() > 2 && !modelos[2].caras.empty()) {
       size_t n = modelos[2].caras.size();
       for (size_t j = 0; j < n; j++) {
           int idx = modelos[2].caras[j].v1;
           cx += modelos[2].vertices[idx].x;
           cy += modelos[2].vertices[idx].y;
           cz += modelos[2].vertices[idx].z;
       }
       cx /= n; cy /= n; cz /= n;
   }

   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();

   gluLookAt(cx + objX + camOffsetX, cy + objY + camOffsetY, 15.0f,
             cx + objX + camOffsetX, cy + objY + camOffsetY, 0.0f,
             0.0f, 1.0f, 0.0f);

   glBegin(GL_QUADS);
   glColor3f(0.15f, 0.2f, 0.15f);
   glVertex3f(-50.0f, -6.0f, -50.0f);
   glVertex3f(50.0f, -6.0f, -50.0f);
   glVertex3f(50.0f, -6.0f, 50.0f);
   glVertex3f(-50.0f, -6.0f, 50.0f);
   glEnd();

   for (size_t i = 0; i < modelos.size(); i++) {
       Matriz mRotX, mTras;
       float tx = 0.0f, ty = 0.0f, tz = 0.0f;
       float rx = 0.0f;

       if (i == 0) {       // Objeto 1
           ty = despY_Dip;
       }
       else if (i == 1) {  // Objeto 2
           ty = despY_Obj2;
       }
       else if (i == 2) {  // Objeto 3
           tx = despX_Fase1 + bzX3;
           ty = bzY3 + despY_Dip;
           rx = rotX_Final;
       }
       else if (i == 3) {  // Objeto 4
           tx = despX_Fase1 + bzX4;
           ty = bzY4 + despY_Dip;
           rx = rotX_Final;
       }

       mRotX.RotacionY(rx);
       mTras.Traslacion(cx + tx, cy + ty, cz + tz);

       glBegin(GL_TRIANGLES);
       for (size_t j = 0; j < modelos[i].caras.size(); j++) {

           Vertice v1 = modelos[i].vertices[modelos[i].caras[j].v1];
           Vertice v2 = modelos[i].vertices[modelos[i].caras[j].v2];
           Vertice v3 = modelos[i].vertices[modelos[i].caras[j].v3];

           // Obtener normales precalculadas de los vértices
           Vertice n1 = normalesVertices[i][modelos[i].caras[j].v1];
           Vertice n2 = normalesVertices[i][modelos[i].caras[j].v2];
           Vertice n3 = normalesVertices[i][modelos[i].caras[j].v3];

           v1.x -= cx; v1.y -= cy; v1.z -= cz;
           v2.x -= cx; v2.y -= cy; v2.z -= cz;
           v3.x -= cx; v3.y -= cy; v3.z -= cz;

           // rotaciones
           if (rx != 0.0f) {
               v1 = mRotX.MultiplicaPorVertice(v1);
               v2 = mRotX.MultiplicaPorVertice(v2);
               v3 = mRotX.MultiplicaPorVertice(v3);

               // Las normales se rotan con la misma transformación
               n1.w = 0.0f; n2.w = 0.0f; n3.w = 0.0f;
               n1 = mRotX.MultiplicaPorVertice(n1);
               n2 = mRotX.MultiplicaPorVertice(n2);
               n3 = mRotX.MultiplicaPorVertice(n3);
           }

           // traslación
           v1 = mTras.MultiplicaPorVertice(v1);
           v2 = mTras.MultiplicaPorVertice(v2);
           v3 = mTras.MultiplicaPorVertice(v3);

           // Asignación de color
           float rB = 1.0f, gB = 1.0f, bB = 1.0f;
           if (i == 0) { rB = 0.9f; gB = 0.2f; bB = 0.2f; }
           else if (i == 1) { rB = 0.2f; gB = 0.9f; bB = 0.2f; }
           else if (i == 3) { rB = 0.2f; gB = 0.2f; bB = 0.9f; }
           else if (i == 2) { rB = 0.9f; gB = 0.9f; bB = 0.2f; }

           if (modoGouraud) {
               calcularIluminacionManual(v1.x, v1.y, v1.z, n1.x, n1.y, n1.z, rB, gB, bB);
               glVertex3f(v1.x, v1.y, v1.z);
               calcularIluminacionManual(v2.x, v2.y, v2.z, n2.x, n2.y, n2.z, rB, gB, bB);
               glVertex3f(v2.x, v2.y, v2.z);
               calcularIluminacionManual(v3.x, v3.y, v3.z, n3.x, n3.y, n3.z, rB, gB, bB);
               glVertex3f(v3.x, v3.y, v3.z);
           } else {
               // Flat: una sola normal por cada cara completa
               float ux = v2.x - v1.x, uy = v2.y - v1.y, uz = v2.z - v1.z;
               float vx = v3.x - v1.x, vy = v3.y - v1.y, vz = v3.z - v1.z;
               float fnx = uy*vz - uz*vy, fny = uz*vx - ux*vz, fnz = ux*vy - uy*vx;
               float fmag = sqrt(fnx*fnx + fny*fny + fnz*fnz);
               if(fmag > 0.0f) { fnx /= fmag; fny /= fmag; fnz /= fmag; }

               float centX = (v1.x + v2.x + v3.x)/3.0f;
               float centY = (v1.y + v2.y + v3.y)/3.0f;
               float centZ = (v1.z + v2.z + v3.z)/3.0f;

               calcularIluminacionManual(centX, centY, centZ, fnx, fny, fnz, rB, gB, bB);
               glVertex3f(v1.x, v1.y, v1.z);
               glVertex3f(v2.x, v2.y, v2.z);
               glVertex3f(v3.x, v3.y, v3.z);
           }
       }
       glEnd();
   }

   char visualText[120];
   sprintf(visualText, "%s | Ilum: %s (C) | Cam: Flechas | Reiniciar: R", fpsText, modoGouraud ? "Gouraud" : "Flat");
   dibujarTexto2D(visualText, 10.0f, 10.0f);

   glfwSwapBuffers(window);
}

int main(int argc, char** argv)
{
   glutInit(&argc, argv);

   if (!glfwInit()) return -1;

   window = glfwCreateWindow(800, 600, "Simulacion", NULL, NULL);
   glfwMakeContextCurrent(window);

   init();
   leer_archivo();
   leer_focos();

   int fps = 0;
   float tiempo = 0.0f;
   clock_t inicio, fin;
   static bool teclaBloqueada = false;

   do
   {
       inicio = clock();

       // Control de reinicio
       if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
           tiempoAnimacion = 0.0f;
           camOffsetX = 0.0f;
           camOffsetY = 0.0f;
       }

       // Control de sombreado (Tecla C)
       if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
           if (!teclaBloqueada) {
               modoGouraud = !modoGouraud;
               teclaBloqueada = true;
           }
       } else {
           teclaBloqueada = false;
       }

       // Control manual de cámara con flechas
       float velocidadCamara = 0.2f;
       if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
           camOffsetY += velocidadCamara;
       }
       if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
           camOffsetY -= velocidadCamara;
       }
       if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
           camOffsetX += velocidadCamara;
       }
       if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
           camOffsetX -= velocidadCamara;
       }

       display();
       glfwPollEvents();

       tiempoAnimacion += 1.0f / 60.0f;

       //LIMITADOR ESTRICTO A 60 FPS (MÁXIMO 16.66ms POR FRAME)
       do {
           fin = clock();
       } while (((float)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0f < 16.666f);

       tiempo += ((float)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0f;
       fps++;

       if (tiempo >= 100.0f) {
           sprintf(fpsText, "FPS: %d", (int)(fps * (1000.0f / tiempo)));
           fps = 0;
           tiempo = 0.0f;
       }

   } while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && glfwWindowShouldClose(window) == 0);

   glfwTerminate();
   return 0;
}