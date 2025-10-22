// Nuevo main.cpp
#include "Application.hpp"

int main()
{   
    Application app;
    app.run();
    
    // NOTA: La limpieza se debe hacer dentro de Application o DataStore.
    // Si DataStore maneja los punteros raw, su destructor debe encargarse,
    // o se llama a un método de limpieza manual como se definió.
    
    // Asumiendo que el destructor de DataStore llama a cleanup(),
    // la memoria se libera al salir de app.
    
    return 0;
}