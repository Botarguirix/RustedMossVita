// Lo que anade el port: logros locales, iconos de la Vita y menu MODS (SELECT + START).
#pragma once
#include "../comun/plat.h"
namespace extra {
void iniciar(bool prueba);             // tras abrir los datos; en pruebas los logros no se guardan
bool paso(plat::Mando& m,double ms);   // true = menu abierto: el juego no avanza
void dibuja();                         // encima de todo: menu, aviso de logro y FPS
bool logro(const std::string& id); void gana(const std::string& id);
}
