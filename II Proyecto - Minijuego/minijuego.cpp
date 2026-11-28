// ============================================================================
//  HALCONES DE NEON
//  Minijuego de naves para consola (80 x 25 caracteres)
//  Modelo B: Cazadores del espacio (juego de naves)
//  Lenguaje de Programacion II (C++) - Seccion A - Lapso 2026-II
//  IUP "Santiago Marino" - Ingenieria de Sistemas
//  Integrantes: [NOMBRE APELLIDO 1]  -  [NOMBRE APELLIDO 2]
//
//  Compilar: abrir en Dev-C++ y presionar F11
//            (o en consola: g++ minijuego.cpp -o minijuego.exe)
// ============================================================================
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>
using namespace std;

// ------------------------- CONSTANTES GLOBALES ------------------------------
// (las constantes globales SI estan permitidas; variables globales NO)

// Tiempo
const int SLEEP_MS = 40;              // pausa de cada vuelta del bucle (ms)
const int FPS = 25;                   // vueltas por segundo (1000 / 40)

// Area de juego
const int X_MIN = 1;                  // primera columna jugable
const int X_MAX = 78;                 // ultima columna jugable
const int Y_HUD = 0;                  // fila del HUD
const int Y_TOP = 2;                  // primera fila del area de juego
const int Y_NAVE = 20;                // fila de arriba de la nave (ocupa 20 y 21)
const int Y_FONDO = 21;               // ultima fila del area de juego

// Tamanos
const int NAVE_ANCHO = 5;
const int ENE_ANCHO = 3;
const int SEPARACION = 6;             // columnas entre enemigos de la formacion
const int JEFE_ANCHO = 15;
const int JEFE_ALTO = 3;
const int Y_JEFE = 3;                 // fila de arriba del jefe
const int RAYO_ANCHO = 7;

// Cantidades maximas de los arreglos
const int MAX_ENE = 20;               // enemigos en una formacion
const int MAX_BAL = 6;                // disparos de la nave al mismo tiempo
const int MAX_BAL_ENE = 24;           // disparos enemigos al mismo tiempo
const int ESCOLTAS = 2;               // escoltas del jefe final
const int MAX_AST = 6;                // asteroides del mapa 2

// Reglas del jefe y del duelo
const int VIDA_JEFE_CAMPANA = 30;     // impactos que aguanta el jefe final
const int VIDA_JEFE_DUELO = 20;       // impactos que aguanta el jefe en el duelo
const int AVISO_CAMPANA = 2 * FPS;    // 2 s de parpadeo antes del rayo
const int AVISO_DUELO = FPS;          // 1 s de parpadeo en el duelo
const int DURACION_RAYO = 38;         // 38 vueltas x 40 ms = 1,5 s
const int RECARGA_DUELO = 8;          // segundos entre ataques especiales del J2
const int VIDA_AST = 3;               // impactos que aguanta un asteroide

// Teclas: leerTecla() devuelve 300 + codigo cuando se pulsa una flecha
const int TEC_ESC = 27;
const int F_ARRIBA = 372;
const int F_ABAJO = 380;
const int F_IZQ = 375;
const int F_DER = 377;

// Colores de SetConsoleTextAttribute
const int NARANJA = 6, GRIS = 7, GRIS_OSC = 8, VERDE = 10, CELESTE = 11;
const int ROJO = 12, MORADO = 13, AMARILLO = 14, BLANCO = 15;

// Tabla de dificultad de la campana (el indice es el nivel; la casilla 0 no se usa)
const int ENEMIGOS_NIVEL[10]  = {0, 6, 8, 10, 12, 12, 14, 15, 16, 18};
const int VELOCIDAD_NIVEL[10] = {0, 10, 9, 8, 7, 6, 5, 4, 4, 3};        // vueltas entre pasos (menos = mas rapido)
const int BAJADA_NIVEL[10]    = {0, 1, 1, 1, 1, 2, 2, 2, 2, 2};         // filas que baja al tocar un borde
const int DISPARO_NIVEL[10]   = {0, 20, 25, 40, 45, 50, 55, 75, 85, 100}; // probabilidad (por mil) de disparo en cada vuelta


// =========================== HERRAMIENTAS BASICAS ===========================

// gotoxy: ubica el cursor de la consola.
// Recibe: x (columna 0-79), y (fila 0-24). Retorna: nada.
void gotoxy(int x, int y) {
    COORD posicion;
    posicion.X = x;
    posicion.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), posicion);
}

// color: cambia el color del texto que se escriba despues.
// Recibe: c (codigo de color 0-15). Retorna: nada.
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// leerTecla: lee una tecla (llamarla despues de kbhit o cuando se quiera esperar).
// Las flechas llegan como dos codigos (224 o 0, y luego 72/80/75/77); en ese caso
// se devuelve 300 + el segundo codigo para no confundirlas con letras.
// Recibe: nada. Retorna: el codigo de la tecla.
int leerTecla() {
    int tecla = getch();
    if (tecla == 0 || tecla == 224) tecla = 300 + getch();
    return tecla;
}

// vaciarTeclado: descarta las teclas que quedaron pendientes en el buffer.
// Recibe: nada. Retorna: nada.
void vaciarTeclado() {
    while (kbhit()) getch();
}

// limitar: obliga a un valor a quedar dentro de un rango.
// Recibe: valor, minimo y maximo. Retorna: el valor ajustado al rango.
int limitar(int valor, int minimo, int maximo) {
    if (valor < minimo) return minimo;
    if (valor > maximo) return maximo;
    return valor;
}

// leerOpcionMenu: lee un numero entero y lo valida (letras o fuera de rango
// muestran un mensaje y se vuelve a pedir).
// Recibe: minimo y maximo permitidos; x, y donde se escribe la respuesta.
// Retorna: la opcion valida.
int leerOpcionMenu(int minimo, int maximo, int x, int y) {
    int opcion = 0;
    bool valida = false;
    do {
        gotoxy(x, y);
        cout << "          ";
        gotoxy(x, y);
        color(BLANCO);
        cin >> opcion;
        if (cin.fail()) {              // se escribio una letra u otro simbolo
            cin.clear();
            cin.ignore(1000, '\n');
            valida = false;
        } else {
            cin.ignore(1000, '\n');    // descarta lo que sobre en la linea
            valida = (opcion >= minimo && opcion <= maximo);
        }
        gotoxy(10, y + 2);
        if (!valida) {
            color(ROJO);
            cout << "Opcion invalida: escriba un numero del " << minimo << " al " << maximo << ".        ";
        } else {
            cout << "                                                            ";
        }
        color(GRIS);
    } while (!valida);
    return opcion;
}


// ============================ PANTALLAS Y MENUS =============================

// dibujarEstrellas: pone estrellas al azar en la pantalla.
// Recibe: cantidad de estrellas, fila minima y fila maxima. Retorna: nada.
void dibujarEstrellas(int cantidad, int yMin, int yMax) {
    for (int i = 0; i < cantidad; i++) {
        gotoxy(rand() % 79, yMin + rand() % (yMax - yMin + 1));
        if (rand() % 4 == 0) {
            color(BLANCO);
            cout << '*';
        } else {
            color(GRIS_OSC);
            cout << '.';
        }
    }
    color(GRIS);
}

// dibujarMenu: dibuja el menu principal con fondo de estrellas.
// Recibe: record (mejor puntaje de la sesion). Retorna: nada.
void dibujarMenu(int record) {
    int i;
    system("cls");
    dibujarEstrellas(45, 0, 23);
    color(AMARILLO);
    gotoxy(22, 1);
    for (i = 0; i < 35; i++) cout << '=';
    gotoxy(22, 3);
    for (i = 0; i < 35; i++) cout << '=';
    color(CELESTE);
    gotoxy(24, 2);  cout << "H A L C O N E S   D E   N E O N";
    color(GRIS);
    gotoxy(22, 5);  cout << "- Modelo B: Cazadores del espacio -";

    color(AMARILLO); gotoxy(24, 8);  cout << "1.";
    color(BLANCO);   cout << " Campana - 10 niveles";
    color(AMARILLO); gotoxy(24, 9);  cout << "2.";
    color(BLANCO);   cout << " Duelo: Nave vs. Jefe (2 jugadores)";
    color(AMARILLO); gotoxy(24, 10); cout << "3.";
    color(BLANCO);   cout << " Instrucciones y controles";
    color(AMARILLO); gotoxy(24, 11); cout << "4.";
    color(BLANCO);   cout << " Salir";

    color(GRIS);
    gotoxy(24, 13); cout << "Record de la sesion: " << setfill('0') << setw(5) << record << setfill(' ');
    gotoxy(24, 15); cout << "Elija una opcion (1-4): ";

    // decoracion: enemigos y la nave
    gotoxy(24, 19);
    color(CELESTE);  cout << "{*}    ";
    color(MORADO);   cout << "[#]    ";
    color(AMARILLO); cout << "<+>    ";
    color(MORADO);   cout << "[#]    ";
    color(CELESTE);  cout << "{*}";
    color(VERDE);
    gotoxy(37, 21); cout << " .^. ";
    gotoxy(37, 22); cout << "<=H=>";
    color(GRIS);
}

// mostrarInstrucciones: muestra los controles y reglas y espera una tecla.
// Recibe: nada. Retorna: nada.
void mostrarInstrucciones() {
    system("cls");
    color(CELESTE);  gotoxy(2, 1);  cout << "INSTRUCCIONES Y CONTROLES - HALCONES DE NEON";
    color(AMARILLO); gotoxy(2, 3);  cout << "MODO 1: CAMPANA (1 jugador, 10 niveles)";
    color(GRIS);
    gotoxy(4, 4);  cout << "A / D o flechas izq/der: mover la nave    W o ESPACIO: disparar";
    gotoxy(4, 5);  cout << "Destruye toda la formacion para pasar de nivel. Tienes 3 vidas.";
    gotoxy(4, 6);  cout << "Pierdes una vida si te toca un disparo, un enemigo en picada o";
    gotoxy(4, 7);  cout << "si la formacion llega a tu fila. En el nivel 10 espera el JEFE.";
    gotoxy(4, 9);
    color(CELESTE);  cout << "{*}"; color(GRIS); cout << " Explorador: 1 disparo, 10 pts    ";
    color(MORADO);   cout << "[#]"; color(GRIS); cout << " Blindado: 2 disparos, 25 pts";
    gotoxy(4, 10);
    color(AMARILLO); cout << "<+>"; color(GRIS); cout << " Escolta del jefe: 3 disparos, 50 pts";
    gotoxy(4, 11); cout << "Si el jefe parpadea, sal de debajo: viene el RAYO BARREDOR.";

    color(AMARILLO); gotoxy(2, 13); cout << "MODO 2: DUELO NAVE vs JEFE (2 jugadores en el mismo teclado)";
    color(GRIS);
    gotoxy(4, 14); cout << "J1 (nave): A / D mover, W disparar. Tiene 3 vidas.";
    gotoxy(4, 15); cout << "J2 (jefe): flechas izq/der mover, flecha arriba = rafaga,";
    gotoxy(4, 16); cout << "           flecha abajo = RAYO (se recarga cada 8 segundos).";
    gotoxy(4, 17); cout << "Gana la nave si el jefe pierde sus 20 de vida; gana el jefe si";
    gotoxy(4, 18); cout << "la nave pierde sus 3 vidas. Mapa 2: asteroides que frenan disparos.";

    color(BLANCO); gotoxy(2, 20); cout << "ESC dentro de cualquier modo: volver al menu.";
    color(GRIS);   gotoxy(2, 22); cout << "Presione una tecla para volver al menu...";
    vaciarTeclado();
    leerTecla();
}

// elegirMapa: muestra los dos mapas del duelo y lee la eleccion.
// Recibe: nada. Retorna: 1 (Vacio profundo) o 2 (Campo de escombros).
int elegirMapa() {
    system("cls");
    dibujarEstrellas(25, 0, 23);
    color(CELESTE);  gotoxy(24, 3);  cout << "DUELO: NAVE (J1) vs JEFE (J2)";
    color(AMARILLO); gotoxy(10, 6);  cout << "1.";
    color(BLANCO);   cout << " Vacio profundo     - espacio abierto, sin obstaculos";
    color(AMARILLO); gotoxy(10, 8);  cout << "2.";
    color(BLANCO);   cout << " Campo de escombros - asteroides que frenan los disparos";
    color(GRIS);     gotoxy(10, 11); cout << "Elija el mapa (1-2): ";
    return leerOpcionMenu(1, 2, 31, 11);
}

// pantallaNivel: presenta el nivel antes de empezarlo.
// Recibe: nivel (1-10). Retorna: nada.
void pantallaNivel(int nivel) {
    system("cls");
    dibujarEstrellas(30, 0, 23);
    color(CELESTE);
    gotoxy(32, 9); cout << "  NIVEL " << nivel << " / 10  ";
    if (nivel == 10) {
        color(ROJO);
        gotoxy(29, 11); cout << "  ALERTA: JEFE FINAL  ";
    } else if (nivel == 3) {
        color(MORADO);
        gotoxy(20, 11); cout << "  Nuevo enemigo: [#] Blindado (2 disparos)  ";
    } else if (nivel == 7) {
        color(AMARILLO);
        gotoxy(21, 11); cout << "  Cuidado: ahora se lanzan en picada  ";
    }
    color(GRIS);
    gotoxy(32, 14); cout << "  Preparate...  ";
    Sleep(1500);
    vaciarTeclado();
}

// pantallaFinal: muestra el resultado de la partida y espera una tecla.
// Recibe: resultado (1 victoria campana, 2 derrota campana, 3 gana J1, 4 gana J2),
//         puntos y nivel alcanzado. Retorna: nada.
void pantallaFinal(int resultado, int puntos, int nivel) {
    system("cls");
    dibujarEstrellas(30, 0, 23);
    switch (resultado) {
        case 1:
            color(VERDE);
            gotoxy(29, 8);  cout << "  V I C T O R I A  ";
            color(BLANCO);
            gotoxy(17, 11); cout << "  Derrotaste al jefe final. Eres un Halcon de Neon!  ";
            gotoxy(28, 13); cout << "  Puntos finales: " << setfill('0') << setw(5) << puntos << setfill(' ') << "  ";
            break;
        case 2:
            color(ROJO);
            gotoxy(24, 8);  cout << "  F I N   D E L   J U E G O  ";
            color(BLANCO);
            gotoxy(29, 11); cout << "  Llegaste al nivel " << nivel << "/10  ";
            gotoxy(28, 13); cout << "  Puntos finales: " << setfill('0') << setw(5) << puntos << setfill(' ') << "  ";
            break;
        case 3:
            color(VERDE);
            gotoxy(24, 8);  cout << "  GANA EL JUGADOR 1: LA NAVE  ";
            color(BLANCO);
            gotoxy(18, 11); cout << "  El jefe fue derribado. Buen pulso, piloto!  ";
            break;
        default:
            color(MORADO);
            gotoxy(24, 8);  cout << "  GANA EL JUGADOR 2: EL JEFE  ";
            color(BLANCO);
            gotoxy(17, 11); cout << "  La nave se quedo sin vidas. El jefe domina!  ";
            break;
    }
    color(GRIS);
    gotoxy(18, 17); cout << "  Presione una tecla para volver al menu...  ";
    Sleep(800);                 // evita que una tecla del juego cierre la pantalla
    vaciarTeclado();
    leerTecla();
}

// dibujarMarco: limpia la pantalla y dibuja las lineas del area de juego y
// la ayuda de controles. Recibe: modo (1 campana, 2 duelo). Retorna: nada.
void dibujarMarco(int modo) {
    int i;
    system("cls");
    color(GRIS_OSC);
    gotoxy(0, Y_TOP - 1);
    for (i = 0; i < 79; i++) cout << '-';
    gotoxy(0, Y_FONDO + 1);
    for (i = 0; i < 79; i++) cout << '-';
    gotoxy(1, Y_FONDO + 2);
    if (modo == 1) cout << "A/D o flechas: mover    W o espacio: disparar    ESC: volver al menu";
    else cout << "J1: A/D mover, W dispara | J2: flechas mover, arriba rafaga, abajo RAYO";
    color(GRIS);
}


// ================================== HUD =====================================

// dibujarVidas: escribe las 3 casillas de vida ([+] viva, [ ] perdida).
// Recibe: vidas que quedan. Retorna: nada.
void dibujarVidas(int vidas) {
    for (int i = 0; i < 3; i++) {
        if (i < vidas) {
            color(VERDE);
            cout << "[+]";
        } else {
            color(GRIS_OSC);
            cout << "[ ]";
        }
    }
    color(GRIS);
}

// dibujarBarra: escribe una barra de vida como [#####-----].
// Recibe: vida actual, vida maxima y largo de la barra. Retorna: nada.
void dibujarBarra(int vida, int maximo, int largo) {
    int llenos = 0, i;
    if (vida > 0) llenos = (vida * largo + maximo - 1) / maximo;   // redondeo hacia arriba
    color(GRIS);
    cout << '[';
    color(ROJO);
    for (i = 0; i < llenos; i++) cout << '#';
    color(GRIS_OSC);
    for (i = llenos; i < largo; i++) cout << '-';
    color(GRIS);
    cout << ']';
}

// dibujarHUD: HUD de los niveles 1 a 9.
// Recibe: nivel, puntos y vidas. Retorna: nada.
void dibujarHUD(int nivel, int puntos, int vidas) {
    color(BLANCO);
    gotoxy(1, Y_HUD);  cout << "NIVEL " << nivel << "/10";
    gotoxy(16, Y_HUD); cout << "PUNTOS: " << setfill('0') << setw(5) << puntos << setfill(' ');
    gotoxy(34, Y_HUD); cout << "VIDAS: ";
    dibujarVidas(vidas);
    color(GRIS_OSC);
    gotoxy(64, Y_HUD); cout << "[ESC] Menu";
    color(GRIS);
}

// dibujarHUDJefe: HUD del nivel 10 con la barra de vida del jefe.
// Recibe: puntos, vidas de la nave y vida del jefe. Retorna: nada.
void dibujarHUDJefe(int puntos, int vidas, int vidaJefe) {
    color(BLANCO);
    gotoxy(1, Y_HUD);  cout << "NIVEL 10/10 - JEFE";
    gotoxy(21, Y_HUD); cout << "PTS: " << setfill('0') << setw(5) << puntos << setfill(' ');
    gotoxy(33, Y_HUD); cout << "VIDAS: ";
    dibujarVidas(vidas);
    color(ROJO);
    gotoxy(51, Y_HUD); cout << "JEFE: ";
    dibujarBarra(vidaJefe, VIDA_JEFE_CAMPANA, 15);
}

// dibujarHUDDuelo: HUD del duelo (vidas de J1, vida de J2 y estado del especial).
// Recibe: mapa, vidas de la nave, vida del jefe y segundos que faltan para el
//         especial (0 = listo). Retorna: nada.
void dibujarHUDDuelo(int mapa, int vidas, int vidaJefe, int faltan) {
    color(BLANCO);
    gotoxy(1, Y_HUD);  cout << "DUELO-MAPA " << mapa;
    color(VERDE);
    gotoxy(15, Y_HUD); cout << "NAVE: ";
    dibujarVidas(vidas);
    color(MORADO);
    gotoxy(32, Y_HUD); cout << "JEFE: ";
    dibujarBarra(vidaJefe, VIDA_JEFE_DUELO, 10);
    gotoxy(52, Y_HUD);
    color(BLANCO);
    cout << "ESPECIAL: ";
    if (faltan <= 0) {
        color(VERDE);
        cout << "LISTO ";
    } else {
        color(AMARILLO);
        cout << setw(2) << faltan << " s  ";
    }
    color(GRIS);
}


// ================================ LA NAVE ===================================

// dibujarNave: dibuja la nave del jugador (2 filas). Lleva un espacio a cada
// lado que tapa el rastro cuando la nave se mueve una columna.
// Recibe: x (columna izquierda) y c (color). Retorna: nada.
void dibujarNave(int x, int c) {
    color(c);
    gotoxy(x - 1, Y_NAVE);     cout << "  .^.  ";
    gotoxy(x - 1, Y_NAVE + 1); cout << " <=H=> ";
    color(GRIS);
}

// efectoImpacto: hace parpadear la nave en rojo y blanco cuando pierde una vida.
// Recibe: x de la nave. Retorna: nada.
void efectoImpacto(int nx) {
    for (int i = 0; i < 3; i++) {
        dibujarNave(nx, ROJO);
        Sleep(120);
        dibujarNave(nx, BLANCO);
        Sleep(120);
    }
}


// ================================ DISPAROS ==================================

// apagarBalas: desactiva todos los disparos de un arreglo.
// Recibe: arreglo de activos y su tamano. Retorna: nada.
void apagarBalas(bool act[], int n) {
    for (int i = 0; i < n; i++) act[i] = false;
}

// crearBala: activa un disparo en la primera casilla libre del arreglo.
// Recibe: arreglos bx, by, act, su tamano y la posicion x, y.
// Retorna: true si se pudo crear (habia casilla libre y la fila es valida).
bool crearBala(int bx[], int by[], bool act[], int n, int x, int y) {
    if (y < Y_TOP || y > Y_FONDO) return false;
    for (int i = 0; i < n; i++) {
        if (!act[i]) {
            bx[i] = x;
            by[i] = y;
            act[i] = true;
            return true;
        }
    }
    return false;
}

// borrarBalas: borra de la pantalla los disparos activos.
// Recibe: arreglos bx, by, act y su tamano. Retorna: nada.
void borrarBalas(int bx[], int by[], bool act[], int n) {
    for (int i = 0; i < n; i++) {
        if (act[i]) {
            gotoxy(bx[i], by[i]);
            cout << ' ';
        }
    }
}

// moverBalas: avanza los disparos una fila; los que salen del area se apagan.
// Recibe: arreglos by, act, su tamano y dy (-1 sube, +1 baja). Retorna: nada.
void moverBalas(int by[], bool act[], int n, int dy) {
    for (int i = 0; i < n; i++) {
        if (act[i]) {
            by[i] += dy;
            if (by[i] < Y_TOP || by[i] > Y_FONDO) act[i] = false;
        }
    }
}

// dibujarBalas: dibuja los disparos activos.
// Recibe: arreglos bx, by, act, su tamano, el simbolo y el color. Retorna: nada.
void dibujarBalas(int bx[], int by[], bool act[], int n, char simbolo, int c) {
    color(c);
    for (int i = 0; i < n; i++) {
        if (act[i]) {
            gotoxy(bx[i], by[i]);
            cout << simbolo;
        }
    }
    color(GRIS);
}

// hayImpacto: indica si un disparo esta sobre una fila de un objeto.
// Recibe: posicion del disparo (bx, by), posicion del objeto (x, y) y su ancho.
// Retorna: true si el disparo lo toca.
bool hayImpacto(int bx, int by, int x, int y, int ancho) {
    return by == y && bx >= x && bx < x + ancho;
}

// balaTocaNave: revisa si un disparo enemigo toco la nave (y lo apaga).
// Recibe: arreglos de disparos enemigos y x de la nave. Retorna: true si la toco.
bool balaTocaNave(int ebx[], int eby[], bool ebact[], int nx) {
    for (int i = 0; i < MAX_BAL_ENE; i++) {
        if (ebact[i] && (hayImpacto(ebx[i], eby[i], nx, Y_NAVE, NAVE_ANCHO) ||
                         hayImpacto(ebx[i], eby[i], nx, Y_NAVE + 1, NAVE_ANCHO))) {
            ebact[i] = false;
            return true;
        }
    }
    return false;
}


// ================================ ENEMIGOS ==================================

// dibujarEnemigo: dibuja un enemigo segun su tipo (1 explorador, 2 blindado,
// 3 escolta) y la vida que le queda. Recibe: x, y, tipo y vida. Retorna: nada.
void dibujarEnemigo(int x, int y, int tipo, int vida) {
    gotoxy(x, y);
    switch (tipo) {
        case 1:
            color(CELESTE);
            cout << "{*}";
            break;
        case 2:
            if (vida >= 2) {
                color(MORADO);
                cout << "[#]";
            } else {
                color(ROJO);         // blindado danado
                cout << "[x]";
            }
            break;
        default:
            if (vida >= 2) color(AMARILLO);
            else color(ROJO);
            cout << "<+>";
            break;
    }
    color(GRIS);
}

// borrarEnemigo: borra un enemigo de la pantalla.
// Recibe: x, y del enemigo. Retorna: nada.
void borrarEnemigo(int x, int y) {
    gotoxy(x, y);
    cout << "   ";
}

// puntosEnemigo: puntos que da destruir un enemigo.
// Recibe: tipo de enemigo. Retorna: los puntos.
int puntosEnemigo(int tipo) {
    switch (tipo) {
        case 1:  return 10;
        case 2:  return 25;
        default: return 50;
    }
}

// crearFormacion: ubica a los enemigos del nivel en los arreglos.
// Recibe: nivel (1-9) y los arreglos ex, ey, tipo y vida.
// Retorna: la cantidad de enemigos creados.
int crearFormacion(int nivel, int ex[], int ey[], int tipo[], int vida[]) {
    int total = ENEMIGOS_NIVEL[nivel];
    int filas = (nivel <= 2) ? 1 : ((nivel <= 6) ? 2 : 3);
    int porFila = (total + filas - 1) / filas;      // redondeo hacia arriba
    int k = 0, f, c, enFila, inicioX;
    for (f = 0; f < filas; f++) {
        enFila = (f < filas - 1) ? porFila : total - porFila * (filas - 1);
        inicioX = (80 - enFila * SEPARACION) / 2 + 1;  // centra la fila
        for (c = 0; c < enFila; c++) {
            ex[k] = inicioX + c * SEPARACION;
            ey[k] = 4 + f * 2;
            if (nivel >= 7 && f <= 1) tipo[k] = 2;
            else if (nivel >= 3 && f == 0) tipo[k] = 2;
            else tipo[k] = 1;
            vida[k] = tipo[k];                         // tipo 1 = 1 vida, tipo 2 = 2 vidas
            k++;
        }
    }
    return total;
}

// dibujarFormacion: dibuja a todos los enemigos vivos.
// Recibe: arreglos ex, ey, tipo, vida y la cantidad n. Retorna: nada.
void dibujarFormacion(int ex[], int ey[], int tipo[], int vida[], int n) {
    for (int i = 0; i < n; i++) {
        if (vida[i] > 0 && ey[i] >= Y_TOP && ey[i] <= Y_FONDO) dibujarEnemigo(ex[i], ey[i], tipo[i], vida[i]);
    }
}

// moverFormacion: desplaza la formacion una columna; si iba a tocar un borde,
// baja "bajada" filas y cambia de direccion.
// Recibe: arreglos ex, ey, vida, cantidad n, dir (por referencia: 1 o -1) y bajada.
// Retorna: nada.
void moverFormacion(int ex[], int ey[], int vida[], int n, int &dir, int bajada) {
    int i, minX = X_MAX, maxX = X_MIN;
    bool hayVivos = false;
    for (i = 0; i < n; i++) {
        if (vida[i] > 0) {
            hayVivos = true;
            if (ex[i] < minX) minX = ex[i];
            if (ex[i] > maxX) maxX = ex[i];
        }
    }
    if (!hayVivos) return;
    for (i = 0; i < n; i++) {
        if (vida[i] > 0 && ey[i] <= Y_FONDO) borrarEnemigo(ex[i], ey[i]);
    }
    if ((dir == 1 && maxX + ENE_ANCHO > X_MAX) || (dir == -1 && minX - 1 < X_MIN)) {
        for (i = 0; i < n; i++) if (vida[i] > 0) ey[i] += bajada;
        dir = -dir;
    } else {
        for (i = 0; i < n; i++) if (vida[i] > 0) ex[i] += dir;
    }
}

// iniciarPicada: elige al azar un enemigo vivo para lanzarse en picada.
// Recibe: arreglo vida, cantidad n, picado y pasos (por referencia). Retorna: nada.
void iniciarPicada(int vida[], int n, int &picado, int &pasos) {
    int intento, i;
    for (intento = 0; intento < n && picado < 0; intento++) {
        i = rand() % n;
        if (vida[i] > 0) {
            picado = i;
            pasos = 0;
        }
    }
}

// moverPicada: baja una fila al enemigo en picada. Si pasa el fondo sin chocar,
// regresa a su puesto en la formacion (resta las filas que bajo).
// Recibe: arreglos ex, ey, vida, picado y pasos (por referencia). Retorna: nada.
void moverPicada(int ex[], int ey[], int vida[], int &picado, int &pasos) {
    if (picado < 0) return;
    if (vida[picado] <= 0) {
        picado = -1;
        return;
    }
    if (ey[picado] <= Y_FONDO) borrarEnemigo(ex[picado], ey[picado]);
    ey[picado]++;
    pasos++;
    if (ey[picado] > Y_FONDO) {
        ey[picado] -= pasos;
        picado = -1;
        pasos = 0;
    }
}

// picadaTocaNave: revisa si el enemigo en picada choco con la nave.
// Recibe: arreglos ex, ey, indice picado y x de la nave. Retorna: true si choco.
bool picadaTocaNave(int ex[], int ey[], int picado, int nx) {
    if (picado < 0) return false;
    return (ey[picado] == Y_NAVE || ey[picado] == Y_NAVE + 1) &&
           ex[picado] + ENE_ANCHO - 1 >= nx && ex[picado] <= nx + NAVE_ANCHO - 1;
}

// formacionLlegoANave: revisa si algun enemigo (que no este en picada) llego
// a la fila de la nave. Recibe: arreglos ey, vida, cantidad n y picado.
// Retorna: true si llego.
bool formacionLlegoANave(int ey[], int vida[], int n, int picado) {
    for (int i = 0; i < n; i++) {
        if (vida[i] > 0 && i != picado && ey[i] >= Y_NAVE) return true;
    }
    return false;
}

// subirFormacion: devuelve la formacion a la parte de arriba (despues de que
// llego a la fila de la nave). Recibe: arreglos ex, ey, vida, cantidad n,
// picado y pasos (por referencia). Retorna: nada.
void subirFormacion(int ex[], int ey[], int vida[], int n, int &picado, int &pasos) {
    int i, minY = 100, subir;
    for (i = 0; i < n; i++) {
        if (vida[i] > 0 && ey[i] <= Y_FONDO) borrarEnemigo(ex[i], ey[i]);
    }
    if (picado >= 0) {
        ey[picado] -= pasos;
        picado = -1;
        pasos = 0;
    }
    for (i = 0; i < n; i++) {
        if (vida[i] > 0 && ey[i] < minY) minY = ey[i];
    }
    subir = minY - 4;
    for (i = 0; i < n; i++) {
        if (vida[i] > 0) ey[i] -= subir;
    }
}

// dispararFormacion: con cierta probabilidad, un enemigo vivo al azar dispara.
// Recibe: arreglos ex, ey, vida, cantidad n, probabilidad (por mil) y los
// arreglos de disparos enemigos. Retorna: nada.
void dispararFormacion(int ex[], int ey[], int vida[], int n, int probabilidad, int ebx[], int eby[], bool ebact[]) {
    int intento, i;
    if (rand() % 1000 < probabilidad) {
        for (intento = 0; intento < n; intento++) {
            i = rand() % n;
            if (vida[i] > 0) {
                crearBala(ebx, eby, ebact, MAX_BAL_ENE, ex[i] + 1, ey[i] + 1);
                break;
            }
        }
    }
}

// revisarImpactosFormacion: revisa los disparos de la nave contra los enemigos.
// Resta vida, borra a los destruidos y suma sus puntos.
// Recibe: disparos de la nave, arreglos de enemigos, cantidad n y puntos (por ref.).
// Retorna: cuantos enemigos se destruyeron en esta vuelta.
int revisarImpactosFormacion(int bx[], int by[], bool bact[], int ex[], int ey[], int tipo[], int vida[], int n, int &puntos) {
    int b, i, destruidos = 0;
    for (b = 0; b < MAX_BAL; b++) {
        if (!bact[b]) continue;
        for (i = 0; i < n && bact[b]; i++) {
            if (vida[i] > 0 && hayImpacto(bx[b], by[b], ex[i], ey[i], ENE_ANCHO)) {
                bact[b] = false;
                vida[i]--;
                if (vida[i] == 0) {
                    borrarEnemigo(ex[i], ey[i]);
                    puntos += puntosEnemigo(tipo[i]);
                    destruidos++;
                }
            }
        }
    }
    return destruidos;
}


// ================================= EL JEFE ==================================

// crearEscoltas: prepara las 2 escoltas del jefe final.
// Recibe: arreglos ex, ey, tipo, vida y edir (direccion). Retorna: nada.
void crearEscoltas(int ex[], int ey[], int tipo[], int vida[], int edir[]) {
    ex[0] = 4;
    ex[1] = 73;
    for (int i = 0; i < ESCOLTAS; i++) {
        ey[i] = 8;
        tipo[i] = 3;
        vida[i] = 3;
    }
    edir[0] = 1;
    edir[1] = -1;
}

// moverEscoltas: cada escolta patrulla su lado de la pantalla.
// Recibe: arreglos ex, ey, vida y edir. Retorna: nada.
void moverEscoltas(int ex[], int ey[], int vida[], int edir[]) {
    int i, izq, der;
    for (i = 0; i < ESCOLTAS; i++) {
        if (vida[i] <= 0) continue;
        izq = (i == 0) ? X_MIN : 48;
        der = (i == 0) ? 30 : X_MAX - ENE_ANCHO + 1;
        borrarEnemigo(ex[i], ey[i]);
        if (ex[i] + edir[i] < izq || ex[i] + edir[i] > der) edir[i] = -edir[i];
        ex[i] += edir[i];
    }
}

// dibujarJefe: dibuja al jefe (3 filas) con el color indicado. Lleva un
// espacio a cada lado que tapa el rastro al moverse una columna.
// Recibe: x, y (esquina de arriba a la izquierda) y c (color). Retorna: nada.
void dibujarJefe(int x, int y, int c) {
    color(c);
    gotoxy(x - 1, y);     cout << "  /\\_=======_/\\  ";
    gotoxy(x - 1, y + 1); cout << " <|[ (@) (@) ]|> ";
    gotoxy(x - 1, y + 2); cout << "  \\===vVvVv===/  ";
    color(GRIS);
}

// colorJefe: color del jefe en esta vuelta. Durante el aviso alterna rojo y
// amarillo (parpadeo). Recibe: estado del rayo y vueltas de la fase.
// Retorna: el color.
int colorJefe(int estadoRayo, int frames) {
    if (estadoRayo == 1) {
        if ((frames / 3) % 2 == 0) return ROJO;
        return AMARILLO;
    }
    return MORADO;
}

// moverJefe: mueve al jefe una columna; rebota en los bordes y a veces cambia
// de direccion al azar. Recibe: jx y jdir (por referencia). Retorna: nada.
void moverJefe(int &jx, int &jdir) {
    if (rand() % 40 == 0) jdir = -jdir;
    if (jx + jdir < X_MIN || jx + jdir > X_MAX - JEFE_ANCHO + 1) jdir = -jdir;
    jx += jdir;
}

// rafagaJefe: ataque normal del jefe, 3 disparos a la vez.
// Recibe: jx y los arreglos de disparos enemigos. Retorna: nada.
void rafagaJefe(int jx, int ebx[], int eby[], bool ebact[]) {
    crearBala(ebx, eby, ebact, MAX_BAL_ENE, jx + 3, Y_JEFE + JEFE_ALTO);
    crearBala(ebx, eby, ebact, MAX_BAL_ENE, jx + 7, Y_JEFE + JEFE_ALTO);
    crearBala(ebx, eby, ebact, MAX_BAL_ENE, jx + 11, Y_JEFE + JEFE_ALTO);
}

// impactosAlJefe: cuenta los disparos de la nave que tocaron al jefe (y los apaga).
// Recibe: disparos de la nave y jx. Retorna: la cantidad de impactos.
int impactosAlJefe(int bx[], int by[], bool bact[], int jx) {
    int b, f, impactos = 0;
    for (b = 0; b < MAX_BAL; b++) {
        for (f = 0; f < JEFE_ALTO && bact[b]; f++) {
            if (hayImpacto(bx[b], by[b], jx, Y_JEFE + f, JEFE_ANCHO)) {
                bact[b] = false;
                impactos++;
            }
        }
    }
    return impactos;
}

// dibujarRayo: dibuja el rayo de RAYO_ANCHO columnas desde debajo del jefe
// hasta el fondo. Recibe: rx (columna izquierda) y frame (para animarlo).
// Retorna: nada.
void dibujarRayo(int rx, int frame) {
    int y, i;
    color(ROJO);
    for (y = Y_JEFE + JEFE_ALTO; y <= Y_FONDO; y++) {
        gotoxy(rx, y);
        for (i = 0; i < RAYO_ANCHO; i++) {
            if ((y + frame) % 2 == 0) cout << '|';
            else cout << ':';
        }
    }
    color(GRIS);
}

// borrarRayo: borra el rayo de la pantalla. Recibe: rx. Retorna: nada.
void borrarRayo(int rx) {
    int y, i;
    for (y = Y_JEFE + JEFE_ALTO; y <= Y_FONDO; y++) {
        gotoxy(rx, y);
        for (i = 0; i < RAYO_ANCHO; i++) cout << ' ';
    }
}

// rayoBarredor: avanza el ataque especial. estado 0 = inactivo, 1 = aviso
// (el jefe parpadea), 2 = rayo activo. Al terminar el aviso el rayo nace bajo
// el jefe; si "barre" es true se mueve hacia los lados mientras dura.
// Recibe (por referencia): estado, frames, rx, rdir, golpeo; y ademas jx,
// barre y framesAviso. Retorna: nada.
void rayoBarredor(int &estado, int &frames, int &rx, int &rdir, bool &golpeo, int jx, bool barre, int framesAviso) {
    if (estado == 1) {
        frames++;
        if (frames >= framesAviso) {            // termino el aviso: sale el rayo
            estado = 2;
            frames = 0;
            rx = jx + (JEFE_ANCHO - RAYO_ANCHO) / 2;
            rdir = (rand() % 2 == 0) ? 1 : -1;
            golpeo = false;
        }
    } else if (estado == 2) {
        if (barre && frames % 2 == 0) {         // rayo que barre hacia los lados
            borrarRayo(rx);
            if (rx + rdir < X_MIN || rx + rdir + RAYO_ANCHO - 1 > X_MAX) rdir = -rdir;
            rx += rdir;
        }
        frames++;
        if (frames >= DURACION_RAYO) {          // paso 1,5 s: se apaga
            borrarRayo(rx);
            estado = 0;
            frames = 0;
        }
    }
}

// rayoTocaNave: revisa si la nave esta debajo del rayo.
// Recibe: rx y nx. Retorna: true si se cruzan.
bool rayoTocaNave(int rx, int nx) {
    return nx + NAVE_ANCHO - 1 >= rx && nx <= rx + RAYO_ANCHO - 1;
}


// =============================== ASTEROIDES =================================

// crearAsteroides: ubica los asteroides del mapa 2 con su vida completa.
// Recibe: arreglos ax, ay, avida. Retorna: nada.
void crearAsteroides(int ax[], int ay[], int avida[]) {
    ax[0] = 7;  ay[0] = 12;
    ax[1] = 21; ay[1] = 15;
    ax[2] = 37; ay[2] = 11;
    ax[3] = 53; ay[3] = 14;
    ax[4] = 68; ay[4] = 12;
    ax[5] = 45; ay[5] = 17;
    for (int i = 0; i < MAX_AST; i++) avida[i] = VIDA_AST;
}

// dibujarAsteroides: dibuja los asteroides vivos; su forma cambia con la vida.
// Recibe: arreglos ax, ay, avida. Retorna: nada.
void dibujarAsteroides(int ax[], int ay[], int avida[]) {
    for (int i = 0; i < MAX_AST; i++) {
        if (avida[i] <= 0) continue;
        gotoxy(ax[i], ay[i]);
        switch (avida[i]) {
            case 3:  color(NARANJA);  cout << "(@@)"; break;
            case 2:  color(AMARILLO); cout << "(%%)"; break;
            default: color(GRIS_OSC); cout << "(..)"; break;
        }
    }
    color(GRIS);
}

// balasContraAsteroides: los disparos que tocan un asteroide se apagan y le
// restan vida; con 0 de vida el asteroide se borra.
// Recibe: arreglos de disparos, su tamano y arreglos de asteroides. Retorna: nada.
void balasContraAsteroides(int bx[], int by[], bool act[], int n, int ax[], int ay[], int avida[]) {
    int b, a;
    for (b = 0; b < n; b++) {
        for (a = 0; a < MAX_AST && act[b]; a++) {
            if (avida[a] > 0 && hayImpacto(bx[b], by[b], ax[a], ay[a], 4)) {
                act[b] = false;
                avida[a]--;
                if (avida[a] == 0) {
                    gotoxy(ax[a], ay[a]);
                    cout << "    ";
                }
            }
        }
    }
}


// ============================ BUCLES DE JUEGO ===============================

// jugarNivel: bucle de un nivel de la campana (1 a 9).
// Orden de cada vuelta: leer teclas -> mover -> revisar choques -> dibujar -> Sleep.
// Recibe: nivel, vidas y puntos (por referencia).
// Retorna: 1 si se supero, 0 si se quedo sin vidas, -1 si se pulso ESC.
int jugarNivel(int nivel, int &vidas, int &puntos) {
    int ex[MAX_ENE], ey[MAX_ENE], tipo[MAX_ENE], vida[MAX_ENE];
    int bx[MAX_BAL], by[MAX_BAL], ebx[MAX_BAL_ENE], eby[MAX_BAL_ENE];
    bool bact[MAX_BAL], ebact[MAX_BAL_ENE];
    int n, vivos, nx = 37, dir = 1, frame = 0, recarga = 0;
    int picado = -1, pasos = 0, mov, tecla;
    bool golpe;

    n = crearFormacion(nivel, ex, ey, tipo, vida);
    vivos = n;
    apagarBalas(bact, MAX_BAL);
    apagarBalas(ebact, MAX_BAL_ENE);
    dibujarMarco(1);
    vaciarTeclado();

    while (vivos > 0 && vidas > 0) {
        // 1) LEER TECLAS (todas las pendientes, sin detener el juego)
        mov = 0;
        while (kbhit()) {
            tecla = leerTecla();
            switch (tecla) {
                case 'a': case 'A': case F_IZQ:
                    mov = -1;
                    break;
                case 'd': case 'D': case F_DER:
                    mov = 1;
                    break;
                case 'w': case 'W': case ' ':
                    if (recarga == 0 && crearBala(bx, by, bact, MAX_BAL, nx + 2, Y_NAVE - 1)) recarga = 6;
                    break;
                case TEC_ESC:
                    return -1;
                default:
                    break;                      // las demas teclas se ignoran
            }
        }

        // 2) MOVER
        nx = limitar(nx + mov, X_MIN, X_MAX - NAVE_ANCHO + 1);   // nunca sale de los bordes
        if (recarga > 0) recarga--;
        borrarBalas(bx, by, bact, MAX_BAL);
        moverBalas(by, bact, MAX_BAL, -1);
        if (frame % 2 == 0) {                   // los disparos enemigos van a mitad de velocidad
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            moverBalas(eby, ebact, MAX_BAL_ENE, 1);
        }
        if (frame % VELOCIDAD_NIVEL[nivel] == 0) moverFormacion(ex, ey, vida, n, dir, BAJADA_NIVEL[nivel]);
        if (nivel >= 7) {                       // niveles 7-9: ataques en picada
            if (picado < 0 && rand() % 1000 < 8) iniciarPicada(vida, n, picado, pasos);
            if (frame % 2 == 0) moverPicada(ex, ey, vida, picado, pasos);
        }
        dispararFormacion(ex, ey, vida, n, DISPARO_NIVEL[nivel], ebx, eby, ebact);

        // 3) REVISAR CHOQUES
        vivos -= revisarImpactosFormacion(bx, by, bact, ex, ey, tipo, vida, n, puntos);
        golpe = balaTocaNave(ebx, eby, ebact, nx);
        if (picadaTocaNave(ex, ey, picado, nx)) {
            golpe = true;
            borrarEnemigo(ex[picado], ey[picado]);
            vida[picado] = 0;                   // el kamikaze se destruye al chocar
            vivos--;
            picado = -1;
        }
        if (formacionLlegoANave(ey, vida, n, picado)) {
            golpe = true;
            subirFormacion(ex, ey, vida, n, picado, pasos);
        }
        if (golpe) {
            vidas--;
            efectoImpacto(nx);
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            apagarBalas(ebact, MAX_BAL_ENE);
        }

        // 4) DIBUJAR (solo lo que se mueve; sin system("cls"))
        dibujarFormacion(ex, ey, tipo, vida, n);
        dibujarNave(nx, VERDE);
        dibujarBalas(bx, by, bact, MAX_BAL, '|', AMARILLO);
        dibujarBalas(ebx, eby, ebact, MAX_BAL_ENE, '!', ROJO);
        dibujarHUD(nivel, puntos, vidas);
        gotoxy(0, 24);

        // 5) ESPERAR
        Sleep(SLEEP_MS);
        frame++;
    }

    if (vidas <= 0) return 0;
    color(VERDE);
    gotoxy(30, 12); cout << "  NIVEL SUPERADO!  ";
    color(GRIS);
    Sleep(1200);
    return 1;
}

// jugarJefe: bucle del nivel 10 (jefe final con 2 escoltas y Rayo barredor).
// Recibe: vidas y puntos (por referencia).
// Retorna: 1 si se derroto al jefe, 0 si se quedo sin vidas, -1 si se pulso ESC.
int jugarJefe(int &vidas, int &puntos) {
    int ex[ESCOLTAS], ey[ESCOLTAS], tipo[ESCOLTAS], vida[ESCOLTAS], edir[ESCOLTAS];
    int bx[MAX_BAL], by[MAX_BAL], ebx[MAX_BAL_ENE], eby[MAX_BAL_ENE];
    bool bact[MAX_BAL], ebact[MAX_BAL_ENE];
    int nx = 37, jx = 32, jdir = 1, vidaJefe = VIDA_JEFE_CAMPANA;
    int frame = 0, recarga = 0, rafaga = 0, mov, tecla, impactos, intervalo;
    int estadoRayo = 0, framesRayo = 0, rx = 0, rdir = 1;
    bool golpeoRayo = false, golpe, mitad;
    time_t ultimoAtaque = time(0);              // cronometro del ataque especial

    crearEscoltas(ex, ey, tipo, vida, edir);
    apagarBalas(bact, MAX_BAL);
    apagarBalas(ebact, MAX_BAL_ENE);
    dibujarMarco(1);
    vaciarTeclado();

    while (vidaJefe > 0 && vidas > 0) {
        // 1) LEER TECLAS
        mov = 0;
        while (kbhit()) {
            tecla = leerTecla();
            switch (tecla) {
                case 'a': case 'A': case F_IZQ:
                    mov = -1;
                    break;
                case 'd': case 'D': case F_DER:
                    mov = 1;
                    break;
                case 'w': case 'W': case ' ':
                    if (recarga == 0 && crearBala(bx, by, bact, MAX_BAL, nx + 2, Y_NAVE - 1)) recarga = 6;
                    break;
                case TEC_ESC:
                    return -1;
                default:
                    break;
            }
        }

        // 2) MOVER
        nx = limitar(nx + mov, X_MIN, X_MAX - NAVE_ANCHO + 1);
        if (recarga > 0) recarga--;
        if (rafaga > 0) rafaga--;
        borrarBalas(bx, by, bact, MAX_BAL);
        moverBalas(by, bact, MAX_BAL, -1);
        if (frame % 2 == 0) {
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            moverBalas(eby, ebact, MAX_BAL_ENE, 1);
        }
        if (frame % 3 == 0) moverJefe(jx, jdir);
        if (frame % 4 == 0) moverEscoltas(ex, ey, vida, edir);
        if (estadoRayo == 0 && rafaga == 0 && rand() % 100 < 5) {   // ataque normal
            rafagaJefe(jx, ebx, eby, ebact);
            rafaga = 25;
        }
        dispararFormacion(ex, ey, vida, ESCOLTAS, 35, ebx, eby, ebact);
        mitad = (vidaJefe < VIDA_JEFE_CAMPANA / 2);
        intervalo = mitad ? 6 : 10;             // con menos de la mitad: cada 6 s
        if (estadoRayo == 0 && time(0) - ultimoAtaque >= intervalo) {
            estadoRayo = 1;                     // empieza el aviso (parpadeo)
            framesRayo = 0;
            ultimoAtaque = time(0);
        }
        rayoBarredor(estadoRayo, framesRayo, rx, rdir, golpeoRayo, jx, mitad, AVISO_CAMPANA);

        // 3) REVISAR CHOQUES
        impactos = impactosAlJefe(bx, by, bact, jx);
        vidaJefe -= impactos;
        puntos += impactos * 5;
        revisarImpactosFormacion(bx, by, bact, ex, ey, tipo, vida, ESCOLTAS, puntos);
        golpe = balaTocaNave(ebx, eby, ebact, nx);
        if (estadoRayo == 2 && !golpeoRayo && rayoTocaNave(rx, nx)) {
            golpeoRayo = true;                  // un rayo quita como maximo 1 vida
            golpe = true;
        }
        if (golpe) {
            vidas--;
            efectoImpacto(nx);
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            apagarBalas(ebact, MAX_BAL_ENE);
        }

        // 4) DIBUJAR
        if (estadoRayo == 2) dibujarRayo(rx, framesRayo);
        dibujarJefe(jx, Y_JEFE, colorJefe(estadoRayo, framesRayo));
        dibujarFormacion(ex, ey, tipo, vida, ESCOLTAS);
        dibujarNave(nx, VERDE);
        dibujarBalas(bx, by, bact, MAX_BAL, '|', AMARILLO);
        dibujarBalas(ebx, eby, ebact, MAX_BAL_ENE, '!', ROJO);
        dibujarHUDJefe(puntos, vidas, vidaJefe);
        gotoxy(0, 24);

        // 5) ESPERAR
        Sleep(SLEEP_MS);
        frame++;
    }

    if (vidas <= 0) return 0;
    puntos += 500;                              // bono por derrotar al jefe
    return 1;
}

// jugarDuelo: bucle del duelo. J1 maneja la nave (A/D/W) y J2 al jefe (flechas).
// Recibe: mapa (1 o 2).
// Retorna: 1 si gana la nave, 2 si gana el jefe, 0 si se pulso ESC.
int jugarDuelo(int mapa) {
    int bx[MAX_BAL], by[MAX_BAL], ebx[MAX_BAL_ENE], eby[MAX_BAL_ENE];
    bool bact[MAX_BAL], ebact[MAX_BAL_ENE];
    int ax[MAX_AST], ay[MAX_AST], avida[MAX_AST];
    int nx = 37, jx = 32, vidas = 3, vidaJefe = VIDA_JEFE_DUELO;
    int frame = 0, recargaNave = 0, recargaJefe = 0, movNave, movJefe, tecla, faltan, i;
    int estadoRayo = 0, framesRayo = 0, rx = 0, rdir = 1;
    bool golpeoRayo = false, golpe, pidioEspecial;
    time_t ultimoEspecial = time(0) - RECARGA_DUELO;    // empieza "LISTO"

    apagarBalas(bact, MAX_BAL);
    apagarBalas(ebact, MAX_BAL_ENE);
    if (mapa == 2) crearAsteroides(ax, ay, avida);
    else for (i = 0; i < MAX_AST; i++) avida[i] = 0;    // mapa 1: sin asteroides
    dibujarMarco(2);
    vaciarTeclado();

    while (vidaJefe > 0 && vidas > 0) {
        // 1) LEER TECLAS de los dos jugadores en la misma vuelta
        movNave = 0;
        movJefe = 0;
        pidioEspecial = false;
        while (kbhit()) {
            tecla = leerTecla();
            switch (tecla) {
                case 'a': case 'A':             // J1
                    movNave = -1;
                    break;
                case 'd': case 'D':
                    movNave = 1;
                    break;
                case 'w': case 'W':
                    if (recargaNave == 0 && crearBala(bx, by, bact, MAX_BAL, nx + 2, Y_NAVE - 1)) recargaNave = 6;
                    break;
                case F_IZQ:                     // J2
                    movJefe = -1;
                    break;
                case F_DER:
                    movJefe = 1;
                    break;
                case F_ARRIBA:
                    if (recargaJefe == 0 && estadoRayo == 0) {
                        rafagaJefe(jx, ebx, eby, ebact);
                        recargaJefe = 15;
                    }
                    break;
                case F_ABAJO:
                    pidioEspecial = true;
                    break;
                case TEC_ESC:
                    return 0;
                default:
                    break;
            }
        }

        // 2) MOVER
        nx = limitar(nx + movNave, X_MIN, X_MAX - NAVE_ANCHO + 1);
        jx = limitar(jx + movJefe, X_MIN, X_MAX - JEFE_ANCHO + 1);
        if (recargaNave > 0) recargaNave--;
        if (recargaJefe > 0) recargaJefe--;
        if (pidioEspecial && estadoRayo == 0 && time(0) - ultimoEspecial >= RECARGA_DUELO) {
            estadoRayo = 1;
            framesRayo = 0;
            ultimoEspecial = time(0);
        }
        borrarBalas(bx, by, bact, MAX_BAL);
        moverBalas(by, bact, MAX_BAL, -1);
        if (frame % 2 == 0) {
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            moverBalas(eby, ebact, MAX_BAL_ENE, 1);
        }
        rayoBarredor(estadoRayo, framesRayo, rx, rdir, golpeoRayo, jx, false, AVISO_DUELO);

        // 3) REVISAR CHOQUES
        balasContraAsteroides(bx, by, bact, MAX_BAL, ax, ay, avida);
        balasContraAsteroides(ebx, eby, ebact, MAX_BAL_ENE, ax, ay, avida);
        vidaJefe -= impactosAlJefe(bx, by, bact, jx);
        golpe = balaTocaNave(ebx, eby, ebact, nx);
        if (estadoRayo == 2 && !golpeoRayo && rayoTocaNave(rx, nx)) {
            golpeoRayo = true;
            golpe = true;
        }
        if (golpe) {
            vidas--;
            efectoImpacto(nx);
            borrarBalas(ebx, eby, ebact, MAX_BAL_ENE);
            apagarBalas(ebact, MAX_BAL_ENE);
        }

        // 4) DIBUJAR
        if (estadoRayo == 2) dibujarRayo(rx, framesRayo);
        dibujarAsteroides(ax, ay, avida);
        dibujarJefe(jx, Y_JEFE, colorJefe(estadoRayo, framesRayo));
        dibujarNave(nx, VERDE);
        dibujarBalas(bx, by, bact, MAX_BAL, '|', AMARILLO);
        dibujarBalas(ebx, eby, ebact, MAX_BAL_ENE, '!', ROJO);
        faltan = RECARGA_DUELO - (int)(time(0) - ultimoEspecial);
        if (faltan < 0) faltan = 0;
        dibujarHUDDuelo(mapa, vidas, vidaJefe, faltan);
        gotoxy(0, 24);

        // 5) ESPERAR
        Sleep(SLEEP_MS);
        frame++;
    }

    if (vidaJefe <= 0) return 1;
    return 2;
}

// jugarCampana: recorre los 10 niveles y muestra la pantalla final.
// Recibe: record de la sesion (por referencia, se actualiza). Retorna: nada.
void jugarCampana(int &record) {
    int nivel = 1, vidas = 3, puntos = 0, resultado = 1;
    while (nivel <= 10 && resultado == 1) {
        pantallaNivel(nivel);
        if (nivel < 10) resultado = jugarNivel(nivel, vidas, puntos);
        else resultado = jugarJefe(vidas, puntos);
        if (resultado == 1) nivel++;
    }
    if (puntos > record) record = puntos;
    if (resultado == -1) return;                // ESC: directo al menu
    if (resultado == 0) pantallaFinal(2, puntos, nivel);
    else pantallaFinal(1, puntos, 10);
}


// ================================== MAIN ====================================

int main() {
    int opcion, record = 0, mapa, ganador;
    srand(time(0));
    do {
        dibujarMenu(record);
        opcion = leerOpcionMenu(1, 4, 48, 15);
        switch (opcion) {
            case 1:
                jugarCampana(record);
                break;
            case 2:
                mapa = elegirMapa();
                ganador = jugarDuelo(mapa);
                if (ganador == 1) pantallaFinal(3, 0, 0);
                else if (ganador == 2) pantallaFinal(4, 0, 0);
                break;
            case 3:
                mostrarInstrucciones();
                break;
            case 4:
                system("cls");
                color(CELESTE);
                gotoxy(24, 11); cout << "Gracias por jugar HALCONES DE NEON!";
                color(GRIS);
                gotoxy(0, 14);
                break;
        }
    } while (opcion != 4);
    return 0;
}
