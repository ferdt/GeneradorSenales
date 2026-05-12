# Generador de Señales ESP32

Un elegante generador de señales PWM (Pulsos) para ESP32, configurable de forma remota mediante una interfaz web moderna, responsiva y con estilo "glassmorphism".

## Características
- Generación de señales PWM (Frecuencia y Duty Cycle variables).
- Selección de pin de salida en tiempo real.
- Interfaz web alojada en el propio ESP32.
- Punto de Acceso (Access Point) WiFi propio.

## Requisitos
- Placa **ESP32**.
- Entorno de desarrollo **Arduino IDE**.
- Librería **ArduinoJson** instalada en Arduino IDE.

## Instalación
1. Abre el archivo `GeneradorSenales.ino` en Arduino IDE.
2. Asegúrate de tener instalada la librería `ArduinoJson`.
3. Selecciona tu placa ESP32 y el puerto COM correspondiente.
4. Sube (Upload) el código a tu placa.

## Uso
1. Una vez que el ESP32 inicie, creará una red WiFi llamada **`SignalGen-ESP32`** con contraseña **`password123`**.
2. Conéctate a esta red desde tu móvil o PC.
3. Abre un navegador y dirígete a la dirección: **http://192.168.4.1**
4. Disfruta configurando y enviando señales.

## Desarrollo de la UI
Si deseas modificar la interfaz web:
1. Edita el archivo `data/index.html`.
2. Ejecuta el script de Python `python pack_ui.py` para regenerar el archivo `WebUI.h`.
3. Vuelve a subir el código al ESP32.
