# Halcones de Neón

**Modelo B: Cazadores del espacio (juego de naves)**
Lenguaje de Programación II (C++) · Sección A · Lapso 2026-II
IUP «Santiago Mariño» · Ingeniería de Sistemas

| Integrante | Usuario de GitHub |
|---|---|
| [Nombre Apellido 1] | [@usuario1] |
| [Nombre Apellido 2] | [@usuario2] |

---

## Descripción del proyecto

*Halcones de Neón* es un minijuego de naves para la consola de Windows (80 × 25 caracteres) hecho en C++ con `gotoxy`, `kbhit`, `getch`, `Sleep` y colores. El jugador pilota la nave `<=H=>` desde la parte de abajo de la pantalla y dispara hacia arriba. Desde el menú principal se elige entre dos modos.

**Modo 1: Campaña (1 jugador, 10 niveles).** En cada nivel baja una formación de enemigos que se mueve de lado a lado y desciende cada vez que toca un borde. Hay dos tipos de enemigos: el Explorador `{*}` (1 disparo, 10 puntos) y el Blindado `[#]` (2 disparos, 25 puntos; aparece desde el nivel 3). Cada nivel trae más enemigos, que se mueven y disparan más rápido; desde el nivel 7 algunos se lanzan en picada contra la nave. El jugador tiene 3 vidas y pierde una si le toca un disparo enemigo, si choca con un enemigo en picada o si la formación llega a su fila. En el nivel 10 aparece el **jefe final** (30 de vida) con dos escoltas `<+>` (3 disparos, 50 puntos). Cada 10 segundos el jefe parpadea 2 segundos y lanza el **Rayo barredor**, que dura 1,5 s. Cuando tiene menos de la mitad de vida, lo lanza cada 6 segundos y el rayo se mueve de lado a lado. **Se gana** al derrotar al jefe (bono de 500 puntos). **Se pierde** al quedarse sin vidas.

**Modo 2: Duelo Nave vs. Jefe (2 jugadores en el mismo teclado).** El Jugador 1 maneja la nave (3 vidas) y el Jugador 2 maneja al jefe (20 de vida). El jefe dispara ráfagas de 3 balas y puede lanzar el Rayo (1 s de aviso parpadeando), que se recarga cada 8 segundos; el HUD muestra cuánto falta. Antes de empezar se elige el mapa: *Vacío profundo* (espacio abierto) o *Campo de escombros* (asteroides que frenan los disparos de los dos jugadores y se rompen tras 3 impactos). **Gana la nave** si el jefe pierde toda su vida y **gana el jefe** si la nave pierde sus 3 vidas.

## Controles

| Jugador | Acción | Teclas |
|---|---|---|
| Campaña | Mover la nave | `A` / `D` o flechas ← → |
| Campaña | Disparar | `W` o `Espacio` |
| Duelo – J1 (nave) | Mover / Disparar | `A` / `D` · `W` |
| Duelo – J2 (jefe) | Mover | flechas ← → |
| Duelo – J2 (jefe) | Ráfaga de 3 disparos | flecha ↑ |
| Duelo – J2 (jefe) | Rayo (recarga de 8 s) | flecha ↓ |
| Todos | Volver al menú | `Esc` |

## Cómo compilar y ejecutar

1. Abrir `minijuego.cpp` en **Dev-C++**.
2. Presionar **F11** (compilar y ejecutar).
3. En el menú, escribir el número de la opción y presionar Enter.

También se puede compilar desde la consola con `g++ minijuego.cpp -o minijuego.exe`.

## Video pitch

▶ [Link del video en YouTube](https://youtube.com/...)

## Tabla de pruebas

| N.° | Modo | Acción o entrada | Resultado esperado | Resultado obtenido | ¿Pasó? |
|---|---|---|---|---|---|
| 1 | Menú | Escribir «x» en la opción | Mensaje de error y vuelve a pedir la opción | Muestra «Opción inválida: escriba un número del 1 al 4» y vuelve a pedirla | Sí |
| 2 | Menú | Escribir «9» en la opción | Mensaje de error y vuelve a pedir la opción | Muestra el mensaje de error y vuelve a pedirla | Sí |
| 3 | Menú | Escribir «3» | Se muestran las instrucciones y con una tecla vuelve al menú | Muestra controles y reglas; al pulsar una tecla regresa al menú | Sí |
| 4 | Campaña | Mantener la flecha izquierda en el borde | La nave se detiene en el borde y no sale de la pantalla | La nave queda en la columna 1 y no sale | Sí |
| 5 | Campaña | Mantener `D` en el borde derecho | La nave se detiene en el borde derecho | La nave queda en el borde derecho y no sale | Sí |
| 6 | Campaña | Pulsar teclas que no se usan (`Q`, `5`, `Enter`) | El juego las ignora y sigue normal | No pasa nada, el juego continúa | Sí |
| 7 | Campaña | Destruir a todos los enemigos del nivel 1 | Aparece «NIVEL SUPERADO» y empieza el nivel 2 | Mensaje de nivel superado y pantalla del nivel 2 | Sí |
| 8 | Campaña | Disparar 1 vez a un Blindado `[#]` (nivel 3) | Cambia a `[x]` rojo y no muere; con el 2.º disparo muere y suma 25 | Se daña con el 1.º disparo y muere con el 2.º; suma 25 puntos | Sí |
| 9 | Campaña | Recibir un disparo enemigo con 1 vida | La nave parpadea y sale «FIN DEL JUEGO» con nivel y puntos | Pantalla de fin del juego con nivel alcanzado y puntos | Sí |
| 10 | Jefe final | Llegar al nivel 10 (último nivel) | Aparece el jefe con dos escoltas y la barra de vida en el HUD | Jefe, 2 escoltas y barra «JEFE: [###...]» | Sí |
| 11 | Jefe final | Esperar 10 s sin dañar al jefe | El jefe parpadea 2 s en rojo/amarillo y luego sale el rayo | Parpadea y luego lanza el rayo debajo de él | Sí |
| 12 | Jefe final | Quedarse debajo del rayo barredor | La nave pierde una vida (solo una por rayo) | Pierde exactamente 1 vida | Sí |
| 13 | Jefe final | Esperar a que pase 1,5 s el rayo (fin del efecto) | El rayo se borra y el jefe vuelve a su color normal | El rayo desaparece y el jefe vuelve a morado | Sí |
| 14 | Jefe final | Bajar la vida del jefe a menos de 15 | Ataque cada 6 s y el rayo barre de lado a lado | El rayo se mueve a los lados y sale más seguido | Sí |
| 15 | Jefe final | Derrotar al jefe | Pantalla «VICTORIA» con puntos (+500 de bono) | Pantalla de victoria con el puntaje final | Sí |
| 16 | Duelo | Escribir «7» al elegir el mapa | Mensaje de error y vuelve a pedir el mapa | Muestra el error y vuelve a pedirlo | Sí |
| 17 | Duelo | J2 pulsa flecha abajo dos veces seguidas | El segundo especial no sale hasta que pasen 8 s | El 2.º especial no sale; el HUD muestra los segundos que faltan | Sí |
| 18 | Duelo | J1 y J2 pulsan sus teclas al mismo tiempo | Los dos se mueven en la misma vuelta | La nave y el jefe se mueven a la vez | Sí |
| 19 | Duelo (mapa 2) | Disparar 3 veces al mismo asteroide | El asteroide cambia de forma y desaparece al 3.er impacto | `(@@)` → `(%%)` → `(..)` → desaparece | Sí |
| 20 | Duelo | J1 baja la vida del jefe a 0 | Sale «GANA EL JUGADOR 1: LA NAVE» | Pantalla de ganador J1 | Sí |
| 21 | Cualquiera | Pulsar `Esc` durante la partida | Vuelve al menú principal | Regresa al menú | Sí |

## Ideas para escalar el juego

- **Nivel 11 o segundo jefe:** agregar una casilla más a las tablas `ENEMIGOS_NIVEL`, `VELOCIDAD_NIVEL`, `BAJADA_NIVEL` y `DISPARO_NIVEL` y cambiar el límite de 10 en `jugarCampana`. Un segundo jefe tendría su propia función de dibujo y otro ataque especial (por ejemplo, una lluvia de disparos en diagonal), reutilizando `moverJefe`, `impactosAlJefe` y el cronómetro con `time()`.
- **Objetos especiales:** cuando muere un enemigo, con cierta probabilidad cae un objeto (`D` disparo doble, `E` escudo) que baja como un disparo enemigo. Si toca la nave se activa una variable de estado con su duración en vueltas: el disparo doble llama dos veces a `crearBala` y el escudo ignora un golpe.
- **Modo cooperativo:** dos naves (J1 con `A/D/W`, J2 con las flechas) usando las mismas funciones `dibujarNave` y `balaTocaNave` con dos posiciones `nx1` y `nx2`, cada una con sus vidas, contra el jefe controlado por la computadora como en el nivel 10.
- **Tabla de mejores puntajes guardada:** usar archivos (`fstream`) para escribir los 5 mejores puntajes con su nombre en un `.txt` al terminar la partida y leerlos al abrir el programa, así el récord no se pierde al cerrarlo.
- **Reutilización para otro juego de naves:** las funciones de disparos (`crearBala`, `moverBalas`, `hayImpacto`), el HUD, `leerTecla` y la estructura del bucle (leer → mover → revisar choques → dibujar → `Sleep`) sirven para cualquier otro juego de consola.
