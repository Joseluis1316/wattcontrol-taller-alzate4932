# WattControl – Taller de mecanizado

Gestor de energía para un taller de mecanizado, en C++ con programación orientada a objetos.
EA2 y EA3 – Programación Orientada a Objetos, IU Digital de Antioquia (2026-2).
Autor: José Luis Alzate Quiroz.

## Negocio
Taller de mecanizado con tres cargas:
- Iluminación (crítica, 1,5 kW): nunca se apaga.
- Torno CNC (aplazable, 7,5 kW).
- Compresor (aplazable, 3,0 kW).

Potencia contratada: 10 kW. El gestor decide cada hora qué cargas encender
según el precio de la energía, la hora pico y el nivel de los embalses.

## Compilar y ejecutar
    g++ -Wall -o wattcontrol wattcontrol.cpp
    ./wattcontrol        (en Windows: wattcontrol.exe)

## Clases y relaciones
- Herencia: CargaCritica y CargaAplazable heredan de Carga (clase abstracta).
- Polimorfismo: `debeEncender()` es virtual puro y se invoca con `Carga*`.
- Composición: Negocio tiene un Medidor.
- Agregación: Negocio agrupa Cargas con `agregarCarga()`.
- Asociación: Negocio usa un Mercado.

Diagrama: `diagrama_clases.png` (editable en `diagrama_clases_wattcontrol.drawio`).

## Video de la EA2
https://drive.google.com/file/d/11PnVs8eGWBztPJNwDCRzV3fKmNj9Xv2y/view?usp=sharing

## EA3: una semana real

En esta entrega WattControl simula una semana completa (7 días x 24 horas) del taller con los precios reales de XM.

### Qué se agregó
- Matriz `PRECIOS[7][24]` en la clase `Mercado`, con el método `precio(dia, hora)`.
- Matriz `costos[7][24]` en la clase `Negocio`, llenada con dos `for` anidados y usada por el reporte.
- Funciones propias con parámetros y retorno (`promedio`, `posicionMayor`, `textoValido`, `pedirTexto`, `leerNumero`).
- Función sobrecargada `costo(float kW, float precio)` y `costo(float costos[], int n)`.
- Validación de textos (nombre del negocio y del responsable) con `empty()`, `length()` y `at()`.
- Reporte semanal: costo con y sin gestor, día y hora más caros, ahorro semanal y mensual.

### Menú
1. Ingresar una lectura manual
2. Evaluar las cargas
3. Simular la semana
4. Ver el reporte
0. Salir

Para ver el reporte primero hay que correr la opción 3.

### Video de la EA3
https://drive.google.com/file/d/1HIIPFllKHkWpMB06PlXtjUl07y5bZuFr/view?usp=sharing