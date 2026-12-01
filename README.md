# RUPU
**RUPU** es una plataforma experimental modular y de bajo costo, nacida en la **UTFSM**, para estudiar el control de flotas de robots móviles y, en particular, problemas de **line-following platooning** (pelotones de vehículos que siguen una línea y a su predecesor). Integra una pista modular, robots de tracción diferencial, sensado local, actuación, cómputo y comunicación inalámbrica.

El armado del robot, información del proyecto y más recursos se encuentran en **[rupu.elo.usm.cl](https://rupu.elo.usm.cl)**.

## Características

- Control PID de **velocidad**, **distancia** al predecesor y **orientación (theta)**.
- Telemetría en tiempo real por Wi-Fi (UDP) y gráficos en vivo.
- Descubrimiento automático de robots en la red (mensajes `HELLO`).
- Modo **Automático** (detección y asignación de etiquetas e IPs) y modo **Manual**.
- Platooning: cada robot recibe la IP de su sucesor/predecesor para formar el pelotón.
- Registro de la telemetría en un archivo CSV.

## Estructura del repositorio

| Carpeta / archivo | Descripción |
|---|---|
| `Legacy/` | Versiones anteriores del código: firmware `control_curvatura` (versión original y versión actualizada «3.3.1» con sketches de prueba por componente), GUIs antiguas (`RUPU_GUI.py`) y archivos de datos de experimentos. |
| `RUPU/` | Sketch independiente de un robot (`RUPU.ino`, `config.h`, `Control_PID.ino`, `Motores.ino`, `Sensores_IR.ino`, `Sensor_ToF.ino`, `SimpleUDP.h`): calibración, lectura de sensores y PID de velocidad. La telemetría UDP es opcional. |
| `RUPU_GUI_AUTO/GUI/` | Interfaz gráfica de control y monitoreo (`RupuGUIauto.py`, Python + CustomTkinter) y `SocketUdpFast.py`. Es compatible con `RUPU_Library/` y `RUPU_GUI_AUTO/control_curvatura/` |
| `RUPU_GUI_AUTO/control_curvatura/` | Firmware de los robots compatible con la GUI automática (incluye `funciones_reconocimiento.ino`). |
| `RUPU_Library/` | Librería de Arduino IDE (`RUPU.h`): actuadores, sensores, controladores PID, comunicación UDP y reconocimiento. Incluye el ejemplo `RUPU_Procedural_Test`. |
| `Utilities/` | Herramientas y módulos de apoyo: `Funciones_Generales_Rupu/` (sensores ToF e IR, motores, PID y PID de distancia, con su documentación), `Hostname/` (descubrimiento de ESP32 por broadcast y librería `ComunicacionRobot`) y `Prueba_sensores/`. |

## Software y versiones

### Para `RUPU_Library/`:
| Software y librerías | Versión |
|---|---|
| Arduino IDE | 2.x.x | 
| Paquete de placas **esp32** (Espressif) | 3.x |
| Librería **RUPU** | 1.0.0 | Carpeta `RUPU_Library/`. |
| **VL53L0X** (Pololu) | 1.3.1 |
| **ESP32Encoder** | 0.11.8 | 
| `WiFi.h` | nativa |
| `Wire.h` | nativa | 
| `esp_wifi.h` | nativa |

### Firmware antiguo (`Legacy/`, `control_curvatura/`): 
core esp32 **1.0.4**, VL53L0X 1.3.1, `analogWrite` (ERROPiX) 0.1 y `Encoder` (Paul Stoffregen) 1.4.2.

### Para la interfaz (Python)
| Componente |
|---|
| Python 3.x |
| customtkinter | 
| matplotlib |
| paho-mqtt | 
| PyMySQL |
| tkinter | 
| Módulos estándar: `socket`, `threading`, `time`, `csv`, `sys` |

## Instalación

### 1. Librería RUPU

1. Instala el paquete de placas **esp32** desde el Gestor de Placas del Arduino IDE.
2. Instala desde el Gestor de Librerías: **VL53L0X** (Pololu) 1.3.1 y **ESP32Encoder** 0.11.8.
3. Copia la carpeta `RUPU_Library/` dentro de tu carpeta de librerías de Arduino (`Documentos/Arduino/libraries/RUPU`), o comprímela en `.zip` y usa *Programa → Incluir librería → Añadir biblioteca .ZIP*.
4. Reinicia el IDE. Selecciona la placa **WEMOS D1 R32** y carga tu sketch con `#include <RUPU.h>`.
5. Configura el Wi-Fi del robot en el sketch con `setup_wifi("SSID", "contraseña")` (ver `examples/RUPU_Procedural_Test`). 
6. Carga el ejemplo `RUPU_Procedural_Test` para probar la máquina de estados: inicio → calibración → control, con un estado de reconocimiento para la GUI.

### 2. Interfaz gráfica

```bash
git clone https://github.com/FRifoM99/RUPU.git
cd RUPU/RUPU_GUI_AUTO
pip install customtkinter matplotlib paho-mqtt pymysql
python RupuGuiAuto.py
```

El computador debe estar en la misma red que los robots. La interfaz toma automáticamente la IP del PC y la propone como **IP Monitor**.

## Uso de la interfaz (RUPU_GUI_AUTO)

La ventana tiene dos pestañas: **Configuración IPs** y **Control**.

### Pestaña «Configuración IPs»

**Modo Automático** (por defecto):

1. Elige el **N° de robots** y pulsa **OK** para bloquear el número.
2. Pulsa **Buscar robots**: la interfaz escucha mensajes `HELLO` de los robots y agrega cada IP a la tabla en orden de llegada, para esto se debe poner algo a menos de 20 cm del sensor ToF durante 2 segundos del robot que se quiere agregar.
3. Las etiquetas se asignan de atrás hacia adelante a partir de `L, S, T, O` (por ejemplo, con 3 robots: `T`, `S`, `L`; si hay más de 4, se completan como `R5`, `R6`, ...).
4. Al agregar cada robot, la interfaz le envía su **sucesor** y su **etiqueta**. El primero que llega apunta a una IP «ancla» `A.B.C.50` (derivada de la IP del monitor); los siguientes apuntan al robot anterior.
5. Pulsa **Calibrar** y luego **Guardar IP** para pasar a la pestaña de control.
6. **+ Agregar fila** añade una fila a mano y **Limpiar lista** borra la tabla.

**Modo Manual:** elige el número de robots, pulsa **Ok**, escribe la IP y la etiqueta de cada uno, y luego **Calibrar** y **Guardar IP**.

### Pestaña «Control»

- **Estado Robot:** el interruptor inicia o detiene el pelotón (`E/parar/no` o `E/parar/si` al primer robot; al iniciar, los demás reciben una distancia de referencia de 10).
- **Guardar monitortest.csv:** activa o desactiva el registro de telemetría.
- **Etiqueta robot:** selecciona a qué robot se envían los comandos.
- **Velocidad** (0–30) y **Distancia** (5–25): sliders que envían la referencia al soltarlos.
- **Sub-pestañas Theta / Velocidad / Distancia:** ingresa las ganancias **P, I, D** y pulsa **Enviar** (se envían a todos los robots).
- **Monitorear Señales:** abre gráficos en vivo de velocidad, distancia al predecesor y ángulo de orientación del robot seleccionado.

 ### Comandos UDP (PC → robot, puerto 1111)

| Mensaje | Descripción |
|---|---|
| `E/calibrar/1` | Inicia la calibración (se envía en orden inverso, con 0,2 s entre robots). |
| `E/parar/no` · `E/parar/si` | Inicia o detiene el pelotón (se envía al primer robot de la lista). |
| `E/cv_ref/<v>` | Referencia de velocidad. |
| `E/cd_ref/<d>` | Referencia de distancia al predecesor. |
| `E/cd_delta/<x>` | Parámetro `delta` del control de distancia. |
| `E/cv_p/<x>` · `E/cv_i/<x>` · `E/cv_d/<x>` | Ganancias PID de **velocidad**. |
| `E/cd_p/<x>` · `E/cd_i/<x>` · `E/cd_d/<x>` | Ganancias PID de **distancia**. |
| `E/co_p/<x>` · `E/co_i/<x>` · `E/co_d/<x>` | Ganancias PID de **orientación (theta)**. |
| `R/sucesor/<ip>` | Indica al robot la IP del robot al que debe seguir. |
| `R/label/<etiqueta>` | Asigna la etiqueta (ACK que saca al robot del estado de reconocimiento). El robot toma como `IP_monitoreo` la IP de quien envía este mensaje. |
