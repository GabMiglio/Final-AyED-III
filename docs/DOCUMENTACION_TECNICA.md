# 📋 Documentación Técnica - Sistema de Atención de Neumáticos

**Fecha:** 14 de Diciembre de 2025  
**Archivo:** test.cpp  
**Lenguaje:** C++  
**Estructuras de Datos:** Cola (Queue), Vector (Lista Dinámica)

---

## 🎯 Visión General del Sistema

El programa gestiona la atención de clientes en un taller de neumáticos utilizando una **Cola (Queue)** para garantizar la atención por orden de llegada (FIFO - First In, First Out). El sistema permite crear fichas de atención, procesarlas secuencialmente, modificarlas y consultar el historial de servicios realizados.

---

## 📦 PARTE 1: Clases de Datos Básicas

### 1️⃣ Clase Cliente (Líneas 10-37)

```
┌─────────────┐
│   Cliente   │
├─────────────┤
│ - nombre    │
│ - telefono  │
│ - email     │
└─────────────┘
```

**Propósito:** Almacena información personal del cliente.

**Atributos privados:**
- `string nombre`: Nombre completo del cliente
- `string telefono`: Número de teléfono de contacto
- `string email`: Correo electrónico

**Métodos públicos:**
- `Cliente(string, string, string)`: Constructor con valores por defecto
- `getNombre()`, `getTelefono()`, `getEmail()`: Getters para acceder a los datos
- `setNombre()`, `setTelefono()`, `setEmail()`: Setters para modificar los datos
- `mostrar()`: Imprime en consola todos los datos del cliente

**Funcionalidad:**
- Encapsula los datos del cliente
- Proporciona acceso controlado mediante getters/setters
- Presenta la información de forma legible

---

### 2️⃣ Clase Vehiculo (Líneas 39-74)

```
┌─────────────┐
│  Vehiculo   │
├─────────────┤
│ - patente   │
│ - marca     │
│ - modelo    │
│ - anio      │
└─────────────┘
```

**Propósito:** Almacena información del vehículo del cliente.

**Atributos privados:**
- `string patente`: Identificación única del vehículo
- `string marca`: Marca del vehículo (ej: Toyota, Ford)
- `string modelo`: Modelo específico (ej: Corolla, Focus)
- `int anio`: Año de fabricación

**Métodos públicos:**
- `Vehiculo(string, string, string, int)`: Constructor con valores por defecto
- `getPatente()`, `getMarca()`, `getModelo()`, `getAnio()`: Getters
- `setPatente()`, `setMarca()`, `setModelo()`, `setAnio()`: Setters
- `mostrar()`: Imprime los datos del vehículo

**Funcionalidad:**
- Representa el vehículo que requiere servicio
- Mantiene la información del auto separada del cliente (un cliente puede tener varios autos)

---

### 3️⃣ Clase Service (Líneas 76-115)

```
┌──────────────────┐
│     Service      │
├──────────────────┤
│ - tipoServicio   │
│ - descripcion    │
│ - precio         │
│ - completado     │ ← bool (true/false)
└──────────────────┘
```

**Propósito:** Almacena información del servicio a realizar.

**Atributos privados:**
- `string tipoServicio`: Tipo de servicio (ej: "Cambio de neumáticos", "Alineación")
- `string descripcion`: Descripción detallada del trabajo
- `double precio`: Costo del servicio
- `bool completado`: Bandera que indica si el servicio fue completado

**Métodos públicos:**
- `Service(string, string, double)`: Constructor (completado se inicializa en false)
- `getTipoServicio()`, `getDescripcion()`, `getPrecio()`, `isCompletado()`: Getters
- `setTipoServicio()`, `setDescripcion()`, `setPrecio()`, `setCompletado()`: Setters
- `mostrar()`: Imprime información del servicio y su estado

**Funcionalidad:**
- Representa el trabajo a realizar en el vehículo
- Rastrea el estado del servicio (pendiente/completado)

---

## 📄 PARTE 2: Ficha de Atención

### 4️⃣ Clase FichaAtencion (Líneas 117-162)

```
┌───────────────────────┐
│   FichaAtencion       │
├───────────────────────┤
│ - numeroFicha  #123   │ ← Único, auto-incremental
│ - cliente      ●      │ ← Objeto Cliente
│ - vehiculo     ●      │ ← Objeto Vehiculo
│ - servicio     ●      │ ← Objeto Service
└───────────────────────┘
```

**Propósito:** Unifica toda la información necesaria para una orden de servicio.

**Atributos privados:**
- `static int contadorFichas`: Variable estática compartida por todas las instancias
- `int numeroFicha`: Número único de identificación de la ficha
- `Cliente cliente`: Objeto que contiene datos del cliente
- `Vehiculo vehiculo`: Objeto que contiene datos del vehículo
- `Service servicio`: Objeto que contiene datos del servicio

**Métodos públicos:**
- `FichaAtencion(Cliente, Vehiculo, Service)`: Constructor que asigna número automático
- `getNumeroFicha()`: Devuelve el número de ficha
- `getCliente()`, `getVehiculo()`, `getServicio()`: Devuelven referencias a los objetos
- `mostrar()`: Imprime toda la información de la ficha de forma estructurada

**Características Especiales:**
- **Variable estática `contadorFichas`**: 
  - Compartida entre todas las fichas
  - Se incrementa en el constructor (`++contadorFichas`)
  - Garantiza que cada ficha tenga un número único
  - Inicializada fuera de la clase (línea 165): `int FichaAtencion::contadorFichas = 0;`

**Ejemplo de salida de mostrar():**
```
========================================
FICHA DE ATENCION #1
========================================
Cliente: Juan Perez
Telefono: 123456
Email: juan@email.com
---
Vehiculo: Toyota Corolla (2020)
Patente: ABC123
---
Servicio: Cambio de neumáticos
Descripcion: 4 neumáticos Michelin
Precio: $50000
Estado: PENDIENTE
========================================
```

---

## 🏢 PARTE 3: Sistema de Atención (Clase Principal)

### 5️⃣ Clase SistemaAtencion (Líneas 167-372)

```
┌──────────────────────────────────┐
│     SistemaAtencion              │
├──────────────────────────────────┤
│ colaEspera: queue<FichaAtencion> │ ← COLA FIFO
│ serviciosRealizados: vector      │ ← LISTA dinámica
└──────────────────────────────────┘
```

**Propósito:** Gestiona todo el sistema de atención de clientes.

#### **Atributos Privados:**
- `queue<FichaAtencion> colaEspera`: Cola FIFO de fichas pendientes de atención
- `vector<FichaAtencion> serviciosRealizados`: Lista dinámica de servicios completados

#### **Flujo de Datos:**
```
[Nueva Ficha] 
     ↓
[colaEspera] → FIFO → [Atender] 
                           ↓
                  [serviciosRealizados]
```

---

### 📍 Método 1: crearFicha() (Líneas 172-217)

**Propósito:** Crear una nueva ficha de atención y agregarla a la cola de espera.

**Proceso paso a paso:**
1. Solicita datos del cliente al usuario mediante `cin` y `getline`
2. Crea objeto `Cliente` con los datos ingresados
3. Solicita datos del vehículo (patente, marca, modelo, año)
4. Crea objeto `Vehiculo`
5. Solicita datos del servicio (tipo, descripción, precio)
6. Crea objeto `Service`
7. Crea objeto `FichaAtencion` con los 3 objetos anteriores
8. **`colaEspera.push(ficha)`**: Agrega la ficha al FINAL de la cola
9. Muestra mensaje de confirmación con el número de ficha generado

**Estado de la cola después de agregar:**
```
Cola: [Ficha#1] ← [Ficha#2] ← [Ficha#3] (recién creada)
       ↑ Próximo a atender
```

**Complejidad:** O(1) - Inserción al final de la cola

---

### 📍 Método 2: atenderServicio() (Líneas 219-245)

**Propósito:** Atender la primera ficha en la cola (orden de llegada).

**Proceso paso a paso:**
1. Verifica si la cola está vacía: `colaEspera.empty()`
   - Si está vacía: muestra mensaje y retorna
2. **`colaEspera.front()`**: Obtiene referencia a la PRIMERA ficha (sin eliminarla)
3. **`colaEspera.pop()`**: Elimina la primera ficha de la cola
4. Muestra la información completa de la ficha
5. Marca el servicio como completado: `servicio.setCompletado(true)`
6. **`serviciosRealizados.push_back(ficha)`**: Agrega la ficha al vector de completados
7. Muestra mensaje de confirmación

**Estado antes y después:**
```
ANTES:
colaEspera: [Ficha#1] ← [Ficha#2] ← [Ficha#3]
serviciosRealizados: []

DESPUÉS DE ATENDER:
colaEspera: [Ficha#2] ← [Ficha#3]
serviciosRealizados: [Ficha#1]
```

**Complejidad:** O(1) - Extracción del frente de la cola

**Principio FIFO aplicado:** El primer cliente en llegar es el primero en ser atendido.

---

### 📍 Método 3: cargarFicha() (Líneas 247-294)

**Propósito:** Modificar los datos de una ficha específica en la cola de espera.

**Problema técnico:** `queue` en C++ no permite acceso aleatorio (solo al frente).

**Solución implementada:**
1. Solicita el número de ficha a modificar
2. Crea una cola temporal vacía: `queue<FichaAtencion> colaTemp`
3. Recorre toda la cola original:
   - Extrae cada ficha con `front()` y `pop()`
   - Si es la ficha buscada:
     - Solicita nuevos datos (descripción y precio del servicio)
     - Modifica la ficha usando setters
   - Agrega la ficha (modificada o no) a `colaTemp`
4. Restaura la cola: `colaEspera = colaTemp`
5. Muestra mensaje de confirmación o error

**Diagrama del proceso:**
```
colaEspera original:  [#1] [#2] [#3]
                       ↓    ↓    ↓
Procesamiento:        →  modificar #2  →
                       ↓    ↓    ↓
colaTemp:             [#1] [#2*] [#3]
                               ↓
colaEspera final:     [#1] [#2*] [#3]
```

**Complejidad:** O(n) - Debe recorrer toda la cola

**Limitación:** Mantiene el orden original de la cola.

---

### 📍 Método 4: mostrarFicha() (Líneas 296-334)

**Propósito:** Buscar y mostrar una ficha específica por su número.

**Proceso de búsqueda en dos lugares:**

#### Primera búsqueda: Cola de espera
1. Copia la cola completa: `colaTemp = colaEspera`
2. Recorre `colaTemp` sin modificar la original
3. Si encuentra la ficha: muestra y marca como encontrada

#### Segunda búsqueda: Servicios realizados
1. Si no se encontró en la cola, busca en el vector
2. Usa bucle `for` para recorrer `serviciosRealizados`
3. Si encuentra: muestra la ficha

#### Resultado
- Si no se encuentra en ningún lugar: mensaje de error

**Flujo de búsqueda:**
```
Buscar Ficha #5
     ↓
¿Está en colaEspera? → NO
     ↓
¿Está en serviciosRealizados? → SÍ → Mostrar ficha
     ↓
No encontrada → Mensaje de error
```

**Complejidad:** O(n + m) donde n = tamaño de cola, m = tamaño de servicios realizados

---

### 📍 Método 5: mostrarListadoServicios() (Líneas 336-355)

**Propósito:** Mostrar todos los servicios que han sido completados.

**Proceso:**
1. Verifica si hay servicios realizados: `serviciosRealizados.empty()`
   - Si está vacío: mensaje y retorna
2. Imprime encabezado del listado
3. Recorre el vector `serviciosRealizados` con bucle `for`
4. Para cada ficha: llama a `ficha.mostrar()`
5. Muestra el total de servicios realizados

**Ejemplo de salida:**
```
========================================
LISTADO DE SERVICIOS REALIZADOS
========================================

========================================
FICHA DE ATENCION #1
========================================
[Datos completos de la ficha #1]

========================================
FICHA DE ATENCION #3
========================================
[Datos completos de la ficha #3]

Total de servicios realizados: 2
```

**Complejidad:** O(n) donde n = cantidad de servicios realizados

**Utilidad:** Permite revisar el historial completo de trabajo realizado.

---

### 📍 Método EXTRA: mostrarColaEspera() (Líneas 357-382)

**Propósito:** Visualizar las fichas que están esperando ser atendidas.

**Proceso:**
1. Verifica si la cola está vacía
2. Copia la cola completa a `colaTemp`
3. Recorre `colaTemp` mostrando:
   - Posición en la cola (1, 2, 3...)
   - Número de ficha
   - Nombre del cliente
4. Muestra el total de fichas en espera

**Ejemplo de salida:**
```
========================================
FICHAS EN COLA DE ESPERA
========================================
Posicion 1: Ficha #2 - Cliente: Maria Lopez
Posicion 2: Ficha #4 - Cliente: Carlos Gomez
Posicion 3: Ficha #5 - Cliente: Ana Rodriguez
========================================
Total en espera: 3
```

**Complejidad:** O(n) donde n = cantidad de fichas en cola

**Ventaja:** Permite ver el orden de atención sin modificar la cola.

---

## 🎮 PARTE 4: Función Main (Menú Principal)

### 6️⃣ Función main() (Líneas 384-434)

**Propósito:** Punto de entrada del programa y gestión del menú interactivo.

**Estructura del programa:**
```cpp
1. Crear objeto SistemaAtencion sistema;
2. Declarar variable opcion
3. Loop do-while (ejecuta al menos una vez)
   a. Mostrar menú de opciones
   b. Leer opción del usuario
   c. Switch para ejecutar método correspondiente
   d. Repetir hasta opción = 0
```

**Menú de opciones:**
```
========================================
SISTEMA DE ATENCION DE NEUMATICOS
========================================
1. Crear Ficha de Atencion
2. Atender Servicio (por orden de llegada)
3. Cargar/Modificar Ficha de Atencion
4. Mostrar Ficha de Atencion
5. Mostrar Listado de Servicios Realizados
6. Mostrar Cola de Espera
0. Salir
========================================
```

**Mapeo de opciones:**
- `1` → `sistema.crearFicha()`
- `2` → `sistema.atenderServicio()`
- `3` → `sistema.cargarFicha()`
- `4` → `sistema.mostrarFicha()`
- `5` → `sistema.mostrarListadoServicios()`
- `6` → `sistema.mostrarColaEspera()`
- `0` → Salir del programa
- `default` → Mensaje de opción inválida

**Ciclo de vida del programa:**
```
INICIO → Crear sistema → Mostrar menú → Leer opción → Ejecutar → Repetir → Salir
```

---

## 🔄 Flujo Completo de Ejecución - Caso de Uso

**Escenario:** Atención de 3 clientes en un día de trabajo.

```
PASO 1: Inicio del programa
└─ Estado: colaEspera=[], serviciosRealizados=[]

PASO 2: Crear Ficha #1 (Cliente: Juan)
└─ Estado: colaEspera=[#1], serviciosRealizados=[]

PASO 3: Crear Ficha #2 (Cliente: María)
└─ Estado: colaEspera=[#1, #2], serviciosRealizados=[]

PASO 4: Crear Ficha #3 (Cliente: Carlos)
└─ Estado: colaEspera=[#1, #2, #3], serviciosRealizados=[]

PASO 5: Atender primer servicio (Juan - Ficha #1)
├─ Se extrae Ficha #1 de la cola
├─ Se marca como completado
└─ Estado: colaEspera=[#2, #3], serviciosRealizados=[#1]

PASO 6: Atender segundo servicio (María - Ficha #2)
├─ Se extrae Ficha #2 de la cola
├─ Se marca como completado
└─ Estado: colaEspera=[#3], serviciosRealizados=[#1, #2]

PASO 7: Modificar Ficha #3 (cambio de precio)
├─ Se busca en la cola
├─ Se modifica
└─ Estado: colaEspera=[#3*], serviciosRealizados=[#1, #2]

PASO 8: Mostrar listado de servicios
└─ Imprime Ficha #1 y Ficha #2 (completados)

PASO 9: Atender tercer servicio (Carlos - Ficha #3)
└─ Estado: colaEspera=[], serviciosRealizados=[#1, #2, #3]

PASO 10: Salir del programa
└─ FIN
```

---

## 🎓 Conceptos de Programación Aplicados

### 1. Estructuras de Datos

#### Cola (Queue)
- **Tipo:** FIFO (First In, First Out)
- **Operaciones principales:**
  - `push()`: Agregar al final - O(1)
  - `pop()`: Eliminar del frente - O(1)
  - `front()`: Ver el frente - O(1)
  - `empty()`: Verificar si está vacía - O(1)
- **Uso en el sistema:** Garantiza atención por orden de llegada
- **Ventaja:** Operaciones eficientes en los extremos
- **Limitación:** No permite acceso aleatorio (solución: cola temporal)

#### Vector (Lista Dinámica)
- **Tipo:** Arreglo dinámico redimensionable
- **Operaciones principales:**
  - `push_back()`: Agregar al final - O(1) amortizado
  - `operator[]`: Acceso por índice - O(1)
  - `size()`: Tamaño actual - O(1)
- **Uso en el sistema:** Almacena historial de servicios realizados
- **Ventaja:** Acceso rápido, tamaño dinámico, iteración eficiente

### 2. Programación Orientada a Objetos (POO)

#### Encapsulamiento
- Atributos privados (`private`)
- Métodos públicos (`public`)
- Acceso controlado mediante getters/setters
- **Ejemplo:** Clase Cliente oculta sus datos y los expone de forma controlada

#### Composición
- FichaAtencion **contiene** Cliente, Vehiculo y Service
- Relación "tiene-un" (has-a relationship)
- **Beneficio:** Reutilización de código, modularidad

#### Variable Estática
- `static int contadorFichas`: Compartida por todas las instancias
- Se incrementa automáticamente en cada construcción
- **Uso:** Generar identificadores únicos

### 3. Patrones de Diseño

#### Separación de Responsabilidades
- Cada clase tiene una única responsabilidad clara:
  - Cliente: datos del cliente
  - Vehiculo: datos del vehículo
  - Service: datos del servicio
  - FichaAtencion: agrupa la información
  - SistemaAtencion: gestiona el flujo

#### Abstracción
- Las clases ocultan la complejidad interna
- Interfaces simples y claras
- **Ejemplo:** `crearFicha()` maneja toda la lógica de creación internamente

### 4. Técnicas de Programación

#### Uso de Referencias
- Getters devuelven referencias (`Cliente&`) para permitir modificación
- **Beneficio:** Evita copias innecesarias

#### Valores por Defecto
- Constructores con parámetros por defecto
- **Ejemplo:** `Cliente(string nom = "", ...)`
- **Ventaja:** Flexibilidad en la construcción

#### Const Correctness
- Métodos `const` que no modifican el objeto
- **Ejemplo:** `void mostrar() const`
- **Beneficio:** Seguridad y claridad de intención

---

## 📊 Análisis de Complejidad

| Operación | Complejidad Temporal | Complejidad Espacial |
|-----------|---------------------|---------------------|
| Crear ficha | O(1) | O(1) |
| Atender servicio | O(1) | O(1) |
| Modificar ficha | O(n) | O(n) |
| Mostrar ficha | O(n + m) | O(n) |
| Listar servicios | O(m) | O(1) |
| Mostrar cola | O(n) | O(n) |

Donde:
- n = número de fichas en cola de espera
- m = número de servicios realizados

---

## 🔧 Posibles Mejoras y Extensiones

### 1. Persistencia de Datos
- Guardar fichas en archivos (texto o binario)
- Cargar datos al iniciar el programa
- **Implementación:** Agregar métodos `guardarEnArchivo()` y `cargarDesdeArchivo()`

### 2. Búsqueda Optimizada
- Usar `map<int, FichaAtencion>` con número de ficha como clave
- Complejidad de búsqueda: O(log n)
- **Beneficio:** Acceso directo a fichas específicas

### 3. Priorización
- Implementar `priority_queue` para servicios urgentes
- Agregar atributo `prioridad` a FichaAtencion
- **Uso:** Atención prioritaria para emergencias

### 4. Estadísticas
- Calcular tiempo promedio de atención
- Servicios más solicitados
- Ingresos totales
- **Implementación:** Agregar timestamps y métodos de análisis

### 5. Validaciones
- Verificar formato de patente
- Validar email
- Controlar valores negativos en precios
- **Beneficio:** Mayor robustez del sistema

### 6. Interfaz Gráfica
- Migrar a Qt o similar
- Mejorar experiencia de usuario
- **Ventaja:** Más intuitivo para usuarios no técnicos

---

## 📝 Conclusiones

### Fortalezas del Sistema
✅ Implementa correctamente el patrón FIFO para atención por orden de llegada  
✅ Código bien estructurado y modular  
✅ Uso apropiado de estructuras de datos  
✅ Separación clara de responsabilidades  
✅ Comentarios explicativos en el código  
✅ Menú interactivo fácil de usar  

### Requisitos Cumplidos
✅ Crear Ficha de Atención  
✅ Atender Servicios por Orden de Llegada  
✅ Cargar/Modificar Ficha  
✅ Mostrar Ficha específica  
✅ Mostrar Listado de Servicios en pantalla  
✅ Uso de clases y estructuras de datos apropiadas  

### Aplicabilidad
Este sistema es adecuado para:
- Negocios de servicio con atención secuencial
- Talleres mecánicos
- Centros de atención al cliente
- Cualquier contexto que requiera orden FIFO

---

## 📚 Referencia Rápida de Comandos

### Compilación
```bash
g++ test.cpp -o sistema
```

### Ejecución
```bash
./sistema          # Linux/Mac
sistema.exe        # Windows
```

### Estructura del Proyecto
```
AyED-III-Final-Practica/
├── test.cpp                    # Código fuente principal
├── DOCUMENTACION_TECNICA.md    # Este documento
└── README.md                   # (Opcional) Instrucciones básicas
```

---

**Fin de la Documentación Técnica**

---

*Documento generado el 14 de Diciembre de 2025*  
*Versión: 1.0*
