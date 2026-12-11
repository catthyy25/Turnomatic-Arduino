# Turnomatic-Arduino

Sistema de turnos *"Turnomatic"* con **Arduino Mega 2560**, simulado en **Proteus 8**. Muestra el número de turno en un display de 7 segmentos de 4 dígitos, que se maneja con pulsadores, un teclado matricial y la consola serie (Virtual Terminal).

> Autora: **Cathaysa María Moreno Cabrera**. Septiembre de 2026.

<!-- Cuando subas una captura del esquema, quita los símbolos de comentario de la línea siguiente -->
<!-- ![Esquema del circuito en Proteus](esquema.png) -->

---

## Funcionalidades

- **Contador de turnos** de 0 a 999 (o de 0 a 99 en los modos reducidos). Al pasar del máximo vuelve a 0, y al bajar de 0 salta al máximo.
- **Tres modos de visualización**, que se eligen desde la consola serie:

  | Opción | Modo | Display (D1-D2-D3-D4) |
  |:---:|---|---|
  | 1 | Normal (3 dígitos) | `OFF - centenas - decenas - unidades` |
  | 2 | Reducido inferior (2 dígitos) | `OFF - OFF - decenas - unidades` |
  | 3 | Reducido superior (2 dígitos) | `decenas - unidades - OFF - OFF` |

- **Pulsadores** para manejar el contador.
- **Teclado matricial 4x3** para escribir directamente un número de turno.
- **Pitido** en el altavoz cada vez que se pulsa un botón.
- **Refresco del display por interrupción** (INT3): los 4 dígitos se encienden de uno en uno (multiplexado) y en cada paso se lee también una columna del teclado.

---

## Controles

### Pulsadores

| Pulsador | Pin | Acción |
|---|:---:|---|
| **UP** | 34 | Suma el incremento al contador |
| **DOWN** | 31 | Resta el incremento al contador |
| **ENTER** | 33 | Pone el contador a 0 |
| **LEFT** | 32 | Incremento = 1 |
| **RIGHT** | 30 | Incremento = 2 |

### Teclado

Escribe un número y pulsa **`#`** para cargarlo en el contador. Por ejemplo, `4` `2` `#` muestra el turno **42**.

### Consola serie (Virtual Terminal)

Al arrancar aparece un menú. Escribe `1`, `2` o `3` para elegir el modo de visualización. Hasta que no elijas una opción, el display permanece apagado.

### Imagen del esquemático
<img width="690" height="527" alt="image" src="https://github.com/user-attachments/assets/966698eb-b58c-4c2c-8e3d-7f99966badb8" />



---

## Conexiones (Arduino Mega 2560)

| Puerto | Pines | Uso |
|---|---|---|
| **PORTA** | 22–29 | Segmentos `a b c d e f g dp` del display |
| **PORTL** `PL[7:4]` | 42–45 | Filas del teclado R1–R4 (entradas con pull-up) |
| **PORTL** `PL[3:0]` | 46–49 | Cátodos comunes D1–D4 del display / columnas del teclado |
| **PORTC** | 30–34 | Pulsadores RIGHT, DOWN, LEFT, ENTER, UP |
| **PORTC** `PC0` | 37 | Altavoz |
| **INT3** | 18 | Señal de reloj externa que dispara el refresco del display |

---

## Archivos

| Archivo | Descripción |
|---|---|
| `main.ino` | Código fuente de Arduino |

---

## Cómo probarlo

1. Abre un proyecto en **Proteus 8**.
2. Añades el fichero main.ino al proyecto.
3. Pulsa Build Project.
4. Pulsa **Play** para iniciar la simulación.
5. Elige un modo (1, 2 o 3) en la consola y usa los pulsadores o el teclado.

---

## Tecnologías

- Arduino Mega 2560 (ATmega2560)
- Proteus 8 Professional
- Programación a nivel de registros (`DDRx`, `PORTx`, `PINx`) e interrupciones externas (`EICRA`, `EIMSK`)
