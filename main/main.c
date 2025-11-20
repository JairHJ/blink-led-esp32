/*
 * SPDX-FileCopyrightText: 2024 EMH
 * 
 * SPDX-License-Identifier: CC0-1.0
 * 
 * Ejemplo: Blink LED en ESP32 con ESP-IDF
 * 
 * Este programa enciende y apaga el LED integrado del ESP32-WROOM
 * cada segundo utilizando el controlador GPIO y FreeRTOS.
 */

#include <stdio.h>              // Biblioteca estándar de entrada/salida (printf)
#include "freertos/FreeRTOS.h"  // Núcleo del sistema operativo FreeRTOS
#include "freertos/task.h"      // Funciones de control de tareas (vTaskDelay, etc.)
#include "driver/gpio.h"        // Controlador de pines GPIO
#include "esp_system.h"         // Funciones del sistema (reinicio, info general, etc.)
#include "sdkconfig.h"          // Configuraciones del proyecto ESP-IDF

// --- CONFIGURACIÓN DE HARDWARE ---

#define BLINK_GPIO 2   // Número del pin GPIO donde está conectado el LED
// GPIO2 es el pin típico del LED integrado en muchas placas ESP32 DevKit

// --- FUNCIÓN PRINCIPAL DE LA APLICACIÓN ---
void app_main(void)
{
    // Imprimir mensaje inicial en consola (monitor serie)
    printf("Ejemplo: Blink LED en ESP32 (GPIO%d)\n", BLINK_GPIO);

    // --- CONFIGURAR EL PIN COMO SALIDA ---
    gpio_reset_pin(BLINK_GPIO);          // Restablece la configuración previa del pin (estado limpio)
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
    // Configura el pin como salida digital.
    // Esto permite escribir valores lógicos (0 o 1) para apagar/encender el LED.

    // --- BUCLE PRINCIPAL ---
    while (1) {  // Bucle infinito (tarea principal)
        // Encender LED
        gpio_set_level(BLINK_GPIO, 1);
        // gpio_set_level(GPIO, valor):
        //  - GPIO: número del pin
        //  - valor: 1 = nivel alto (3.3V), 0 = nivel bajo (0V)
        // Al poner el pin en nivel alto, el LED se enciende (si está conectado entre GPIO y GND)

        printf("LED ON\n");  // Mensaje al monitor serie
        vTaskDelay(100);  // Delay de ~1 segundo (100 ticks a 100Hz por defecto)
        // Suspende la tarea durante aproximadamente 1000 ms

        // Apagar LED
        gpio_set_level(BLINK_GPIO, 0);   // Coloca el pin en nivel bajo (LED apagado)
        printf("LED OFF\n");             // Mensaje al monitor serie
        vTaskDelay(100);  // Delay de ~1 segundo
    }

    // Este punto nunca se alcanza porque el bucle es infinito.
}