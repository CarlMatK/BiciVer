# Proyecto lectura-sensor (cambiar nombre la verdad)
#### Trato de hacer un esfuerzo por hacer esta doc Beginner Friendly, hagan PR para ayudarme 

### Habilidades recomendadas:
- Agarrarle el gusto a leer (machin machin)
- Saber ingles
- Conocer C (nivel medio)
    - Directivas preprocesador
    - Entender estructuras y creacion de tipos propios
    - Picarle ctrl + click a los tipos queno conozcas
- Saber encontrar la documentacion pertinente

NOTA: INSTALAR EXTENSION CLANGD por llvm, 
(RECOMENDADA POR ESP-IDF) en vscode (en vez de utilizar c/c++ por microsoft)

## Ruta de lecturas recomendadas

1. ESP-IDF
2. Componentes
3. USB Device Stack
4. esp_tinyusb
5. HID
6. Implementación del proyecto

## Progreso del proyecto:
### Etiquetas de progreso: 
- **O** → Sin comenzar
- **1** → En proceso de implementación funcional clave
- **1.1** → Terminado la Implementación funcional clave 
- **2** → En proceso de implementación de logging recomendado
- **X** → Terminado

### Componentes y progreso
| Componente | Etiqueta |
|------------|----------|
| Manubrio   | O        |
| Pedales    | 1.1      |
| USB Device | 1        |
| MAIN       | 1        |

## Librerias externas utilizadas:
- espressif/esp_tinyusb 
(libreria para crear una capa de abstraccion entre: tinyusb y el ecosistema esp_idf)

## Terminos y Conceptos a tomar en cuenta:

USB-OTG, esto nos permite entender porque el esp32-s3 es el indicado para esta aplicacion

### Esp-idf 
La Version esp-idf utilizada es la v6.0.1
En Esp-idf se trabaja por componentes(Paradigma orientado a componentes) 
por ello se separan en diferentes "pedazos", inclusive la carpeta main se considera un componente.

otras aplicaciones de paradigmas orientado a componentes:
React-Vue-Angular (para Librerias y Frameworks front-end)
y Arquitecturas de Microservicios (en backend y asi)

### Esp_tinyusb
Es necesario comprender un poco del funcionamiento de esp_tinyusb y como es que maneja los dispositivos usb 
y por ello se presentan los siguientes terminos y conceptos recomendados a conocer:

- Usb device stack, que informacion se comparte al momento de crear una conexion fisica host(compu)-usb
    - HID
