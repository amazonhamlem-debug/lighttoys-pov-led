# 🎆 Lighttoys POV LED System

Un sistema profesional y modular para dispositivos LED POV (Staff, Leviwand, LED Poi) usando **ESP32-C3** y **ESP8266 D1 Mini**.

## 🎯 Características

- ✅ **Motor de renderizado POV** optimizado en tiempo real
- ✅ **Soporte para múltiples animaciones** (10+ imágenes)
- ✅ **Efectos visuales integrados** (Rainbow, Fire, Confetti, etc.)
- ✅ **Herramienta de conversión GUI** (Python/Tkinter)
- ✅ **Sincronización por sensor Hall/IMU** (opcional)
- ✅ **Sincronización ESP-NOW** entre múltiples dispositivos (futuro)
- ✅ **Código modular y no-bloqueante** (sin delay())
- ✅ **Persistencia de configuración** (EEPROM/Preferences)

## 📦 Hardware Soportado

### Principal
- **ESP32-C3** (recomendado)
- **ESP8266 D1 Mini** (compatible)

### Periféricos
- Tira LED **WS2812B** (addressable RGB)
- Batería **Li-ion 3.7V**
- Cargador **TP4057**
- Botón multifunción
- Sensor Hall (opcional, para sincronización)
- IMU (opcional, para sincronización)

## 🏗️ Estructura del Proyecto

```
lighttoys-pov-led/
├── firmware/
│   ├── esp32-c3/
│   │   ├── main.ino                 # Entrada principal
│   │   ├── config.h                 # Configuración global
│   │   ├── leds.cpp / leds.h        # Control de LEDs WS2812B
│   │   ├── pov_engine.cpp / pov_engine.h  # Motor POV principal
│   │   ├── images.cpp / images.h    # Gestión de imágenes
│   │   ├── effects.cpp / effects.h  # Efectos visuales
│   │   ├── buttons.cpp / buttons.h  # Control de botones
│   │   ├── storage.cpp / storage.h  # EEPROM/Preferences
│   │   ├── utils.cpp / utils.h      # Utilidades
│   │   └── sensors.cpp / sensors.h  # Sensores (Hall/IMU)
│   └── esp8266/
│       └── main.ino                 # Variante para ESP8266
├── tools/
│   ├── pov_converter/
│   │   ├── converter.py             # Script principal
│   │   ├── gui.py                   # Interfaz gráfica
│   │   ├── image_processor.py       # Procesamiento de imágenes
│   │   ├── pov_format.py            # Formato .POV
│   │   └── requirements.txt         # Dependencias Python
│   └── pov_simulator/
│       └── simulator.py             # Simulador visual
├── docs/
│   ├── README.md                    # Este archivo
│   ├── SPECIFICATION.md             # Especificación técnica
│   ├── HARDWARE_SETUP.md            # Guía de hardware
│   ├── POV_FORMAT.md                # Formato de archivo .POV
│   ├── FIRMWARE_GUIDE.md            # Guía del firmware
│   └── CONVERTER_GUIDE.md           # Guía de la herramienta
├── examples/
│   ├── images/                      # Imágenes de ejemplo
│   └── animations/                  # Animaciones GIF
└── .gitignore
```

## 🚀 Inicio Rápido

### 1. Firmware

```bash
# Clonar repositorio
git clone https://github.com/amazonhamlem-debug/lighttoys-pov-led.git
cd lighttoys-pov-led/firmware/esp32-c3

# Abrir con Arduino IDE
# - Seleccionar placa: ESP32-C3
# - Compilar y cargar
```

### 2. Herramienta de Conversión

```bash
cd tools/pov_converter
pip install -r requirements.txt
python gui.py
```

## 📊 Especificaciones POV

| Parámetro | Valor |
|-----------|-------|
| **LEDs máximos** | 144 (configurable) |
| **Frames por revolución** | 180-360 (configurable) |
| **Frecuencia de actualización** | 60-200 Hz |
| **Sincronización** | Timing estable o Sensor Hall/IMU |
| **Imágenes soportadas** | JPG, PNG, GIF |
| **Formato nativo** | .POV (binario optimizado) |

## 🎨 Efectos Disponibles

- **Rainbow** - Espectro de colores rotativo
- **Fire** - Simulación de fuego
- **Confetti** - Confeti aleatorio
- **Strobe** - Efecto estroboscópico
- **Chase** - Persecución de luces
- **Twinkle** - Parpadeo
- **Fade** - Desvanecimiento
- **Sparkle** - Chispas aleatorias
- **Breathing** - Efecto de respiración
- **Solid** - Color sólido
- **Animaciones POV** - Video/imágenes POV

## 📁 Formato de Archivo .POV

Formato binario optimizado para almacenamiento:

```
[HEADER: 16 bytes]
  - Firma: 0x504F56 (POV)
  - Versión: 1
  - Número de LEDs
  - Número de frames
  - Velocidad recomendada

[DATA: Comprimido]
  - Frames RGB (3 bytes por LED)
  - Compresión RLE opcional
```

## 🔧 Configuración

Editar `firmware/esp32-c3/config.h`:

```cpp
#define NUM_LEDS         144
#define LED_PIN          8
#define BUTTON_PIN       3
#define SENSOR_HALL_PIN  4

#define FRAMES_PER_REV   240
#define MAX_IMAGES       10
#define MAX_BRIGHTNESS   255
```

## 📡 Comunicación

- **USB Serial**: Configuración y debug
- **ESP-NOW** (futuro): Sincronización maestro/esclavo
- **Sensor Hall/IMU**: Sincronización de rotación

## 🤝 Contribuciones

Las contribuciones son bienvenidas. Por favor:

1. Fork el proyecto
2. Crea una rama (`git checkout -b feature/AmazingFeature`)
3. Commit cambios (`git commit -m 'Add AmazingFeature'`)
4. Push (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## 📜 Licencia

MIT License - Véase `LICENSE` para detalles.

## 👥 Autor

**amazonhamlem-debug** - Desarrollo profesional de sistemas LED POV

## 🔗 Referencias

- [Arduino IDE](https://www.arduino.cc/en/software)
- [FastLED Documentation](https://fastled.io/)
- [ESP32-C3 Datasheet](https://www.espressif.com/en/products/socs/esp32-c3)
- [WS2812B LED Strip](https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf)

---

**¡Bienvenido al mundo del LED POV profesional!** 🎆✨