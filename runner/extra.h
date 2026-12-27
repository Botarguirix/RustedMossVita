// Lo que anade el port: logros locales, iconos de la Vita y menu MODS (SELECT + START).
#pragma once
#include "../comun/plat.h"
struct Val;
namespace extra {
using ::Val;
void iniciar(bool prueba);             // tras abrir los datos; en pruebas los logros no se guardan
bool paso(plat::Mando& m,double ms);   // true = menu abierto: el juego no avanza
void dibuja();                         // encima de todo: menu, aviso de logro y FPS
bool logro(const std::string& id); void gana(const std::string& id);
Val* enMapa(const Val& mapa,const char* clave); // en fn.cpp: valor de un ds_map, o nullptr
void trasDibujo(const plat::Mando& m);   // "Logros" dentro del menu principal y de la pausa del juego
void antes();                           // cambios de controles, antes de arrancar el codigo del juego
bool mitad();                          // opcion: dibujar uno de cada dos cuadros cuando no llega a 60
bool sinVacio(int obj);                  // opcion: no dibujar el vacio de las catacumbas
bool recortando(); bool sobra(int obj);                   // recorte: true en una de cada dos particulas de adorno
}
