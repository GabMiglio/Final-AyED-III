#ifndef SISTEMAATENCION_H
#define SISTEMAATENCION_H

#include <queue>
#include <vector>
#include "FichaAtencion.h"

// Gestiona todo el sistema: cola de espera y servicios realizados
class SistemaAtencion {
private:
    queue<FichaAtencion> colaEspera;           // Cola FIFO para fichas pendientes
    vector<FichaAtencion> serviciosRealizados; // Lista de servicios completados

public:
    // 1. CREAR FICHA DE ATENCION
    void crearFicha();
    
    // 2. ATENDER SERVICIO (por orden de llegada)
    void atenderServicio();
    
    // 3. CARGAR FICHA DE ATENCION
    void cargarFicha();
    
    // 4. MOSTRAR FICHA DE ATENCION
    void mostrarFicha();
    
    // 5. MOSTRAR LISTADO DE SERVICIOS (en consola/pantalla)
    void mostrarListadoServicios();
    
    // Función auxiliar: Mostrar fichas en cola de espera
    void mostrarColaEspera();
};

#endif
