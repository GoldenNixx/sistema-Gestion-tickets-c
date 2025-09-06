# Sistema de Gestión de Tickets de Soporte

Este proyecto es una aplicación de consola desarrollada en C para administrar tickets de soporte técnico utilizando una lista enlazada como estructura de datos principal.

## Cómo Compilar y Ejecutar

El proyecto está estructurado con el código principal en `main.c` y los Tipos de Datos Abstractos (TDAs) en la carpeta `tdas/`.

### Pasos para Compilar
1.  Abre una terminal en la raíz de la carpeta del proyecto.
2.  Ejecuta el siguiente comando para compilar todos los archivos necesarios:

    ```sh
    gcc main.c tdas/list.c tdas/extra.c -o ticket_system -I.
    ```

### Pasos para Ejecutar
Una vez compilado, ejecuta el programa con el siguiente comando:

    ```sh
    ./ticket_system
    ```

## Flujo de Prueba Sugerido
Para verificar que todas las funcionalidades operan correctamente, sigue estos pasos:

1.  **Paso A:** Usa la opción `1` para registrar 3 tickets (ej: ID 101, 102, 103).
2.  **Paso B:** Usa la opción `3` para ver que están todos ahí con prioridad "Bajo".
3.  **Paso C:** Usa la opción `2` para cambiar la prioridad del ticket 102 a "Alto".
4.  **Paso D:** Usa la opción `3` de nuevo. Ahora deberías ver que el ticket 102 aparece primero en la lista.
5.  **Paso E:** Usa la opción `4` (Atender). Debería procesar y eliminar el ticket 102 (el de prioridad alta).
6.  **Paso F:** Usa la opción `3` una última vez. Verás que el ticket 102 ya no está en la lista.
7.  **Paso G:** Usa la opción `5` para buscar el ticket 101 y ver sus detalles.
