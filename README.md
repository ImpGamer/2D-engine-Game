# Looping Rooms

Juego 2D hecho con C++ y SFML. La idea principal es recorrer un grafo de salas, elegir conexiones entre nodos y mover al jugador entre rooms con transiciones visuales y sonido.

El proyecto ya tiene una base funcional de engine ligero, renderizado por componentes, interacción con mouse, carga de JSON para rooms y un sistema de entidades para el jugador y NPCs.

## Lo que ya existe

- Grafo de salas con nodos conectados entre sí.
- Carga de salas desde JSON.
- Fondo por sala.
- Entradas fijas por sala, con rotación y posición.
- Interacción por click para moverse entre nodos.
- Transición visual entre salas.
- Sistema de componentes para sprites, formas, animación, audio e input.
- Entidades de gameplay separadas del sistema visual.
- Sonido para efectos como pasos.

## Arquitectura

El proyecto se divide en capas simples:

- `scripts/engine/`: base del engine, `GameObject`, `Component`, `Input`, `Time`.
- `scripts/components/`: componentes reutilizables de render, animación, interacción y audio.
- `scripts/graphics/`: ventana, escena, cursor y servicios de ventana.
- `scripts/gameplay/rooms/`: construcción del grafo, manager de rooms y transiciones.
- `scripts/gameplay/player/`: lógica del jugador.
- `scripts/gameplay/`: entidades y administración de gameplay.
- `scripts/utils/`: datos compartidos, debug, matemáticas, parser JSON y nodos del grafo.

## Flujo general del juego

1. `graphics.cpp` crea la ventana y la escena principal.
2. Se crean los objetos base: rooms, player y transición.
3. `RoomsConstructor` lee los JSON de `rooms/` y arma el grafo.
4. `RoomManager` toma la sala actual y actualiza fondo, entradas y estado del jugador.
5. `MouseInteractuable` detecta clicks sobre las entradas.
6. `RoomTransitioner` maneja el fade y pide el cambio de sala.
7. `PlayerEntity` y otras entidades reaccionan al room activo.

## Estructura de datos de una room

Cada room se describe con JSON. La estructura actual usa:

- `background`: ruta de la textura de fondo.
- `hasPlayer`: si el jugador debe estar activo en esa sala.
- `playerPosition`: posición del jugador.
- `next_rooms.min`: mínimo de conexiones deseadas.
- `next_rooms.entrances`: entradas fijas disponibles en la sala.

Cada entrada puede incluir:

- `rotation`: rotación de la entrada.
- `position`: posición en pantalla.

## Gameplay actual

El objetivo del juego no es un combate tradicional, sino un recorrido por nodos conectados. Las salas se sienten como un mapa navegable donde cada nodo representa un room y cada conexión es una puerta de salida.

El jugador aparece o no según la sala. La idea es que algunas rooms funcionen como nodos normales y otras puedan actuar como salas especiales o de acción.

## Sistemas principales

### Rooms

- `RoomsConstructor` construye el grafo desde los JSON.
- `NodeRoom` representa cada sala como nodo con conexiones.
- `RoomManager` toma la sala activa y actualiza el mundo visible.

### Interacción

- `MouseInteractuable` detecta hover y click sobre sprites.
- `EntranceBehaviour` usa esa interacción para pedir cambios de room.

### Entidades

- `PlayerEntity` representa al jugador.
- `PatrolEntity` representa una entidad de patrulla o comportamiento automático.
- `EntityManager` agrupa lógica común de gameplay y audio.

### Audio

- `AudioSource` maneja sonido corto y música.
- Se usa para efectos como pasos y audio asociado a eventos.

### Render

- `SpriteRenderer` dibuja texturas.
- `ShapeRenderer` dibuja formas para overlays y transiciones.
- `Animator` maneja secuencias de frames.

## Build y ejecución

Requisitos:

- CMake 3.31+
- vcpkg configurado
- SFML, fmt, nlohmann-json e ImGui-SFML

Comandos:

```bash
cmake --preset sfml_game
cmake --build build
./build/Graphics
```

## Assets en runtime

El ejecutable copia automáticamente estas carpetas al directorio de salida:

- `textures/`
- `rooms/`
- `sounds/`
- `shaders/`

Las rutas usadas en el código son relativas al ejecutable, por eso los assets deben existir dentro del build output.

## Estado actual

El proyecto ya tiene una base jugable y modular. Todavía es una versión en construcción, pero ya resuelve lo principal:

- cargar salas desde datos,
- navegar por un grafo,
- actualizar objetos visibles según la room actual,
- y preparar el terreno para gameplay más complejo.

## Notas

- El código prioriza composición por componentes.
- La estructura de rooms y nodos está pensada para crecer sin reescribir el flujo principal.
- La parte visual y la lógica de navegación ya están separadas, lo que facilita añadir más tipos de salas y entidades.
