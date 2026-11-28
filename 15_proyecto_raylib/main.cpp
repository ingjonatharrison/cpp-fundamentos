// =====================================================
//  Estructuras de Datos II - Prueba del entorno grafico
//  Libreria: Raylib | Compilador: g++ (MSYS2 UCRT64)
// =====================================================

#include "raylib.h"
#include <string>

int main() {
    // ---------- 1. Ventana ----------
    const int ANCHO = 800;
    const int ALTO = 450;
    InitWindow(ANCHO, ALTO, "Iron Labyrinth - Prueba de entorno grafico");
    SetTargetFPS(60);

    // ---------- 2. Imagenes ----------
    // Deben estar en la misma carpeta que el .exe
    Texture2D fondo = LoadTexture("fondo.png");          // imagen de fondo
    Texture2D personaje = LoadTexture("personaje.png");  // imagen adicional
    bool imagenesOk = (fondo.id != 0 && personaje.id != 0);

    // ---------- 3. Botones (rectangulos) ----------
    Rectangle boton1 = { 60, 370, 300, 50 };   // mover personaje
    Rectangle boton2 = { 440, 370, 300, 50 };  // mostrar / ocultar

    // ---------- 4. Estado del programa ----------
    float personajeX = 340.0f;      // posicion horizontal del personaje
    const float PERSONAJE_Y = 212.0f;
    const float TAM = 120.0f;       // tamano con el que se dibuja
    bool personajeVisible = true;
    int clicsBoton1 = 0;
    int clicsBoton2 = 0;

    std::string mensaje = "Haz clic en un boton o presiona ESPACIO";
    Color colorMensaje = RAYWHITE;

    // ---------- 5. Ciclo principal ----------
    while (!WindowShouldClose()) {

        // --- Deteccion de eventos ---
        Vector2 mouse = GetMousePosition();
        bool sobre1 = CheckCollisionPointRec(mouse, boton1);
        bool sobre2 = CheckCollisionPointRec(mouse, boton2);

        // Evento: clic en el boton 1 -> mueve al personaje a la derecha
        if (sobre1 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            personajeX += 60.0f;
            if (personajeX > ANCHO - TAM - 20) personajeX = 20.0f;  // reinicia al llegar al borde
            clicsBoton1++;
            mensaje = "Boton 1: personaje movido (" + std::to_string(clicsBoton1) + " clics)";
            colorMensaje = SKYBLUE;
        }

        // Evento: clic en el boton 2 -> muestra u oculta al personaje
        if (sobre2 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            personajeVisible = !personajeVisible;
            clicsBoton2++;
            mensaje = personajeVisible ? "Boton 2: personaje visible" : "Boton 2: personaje oculto";
            colorMensaje = personajeVisible ? GREEN : ORANGE;
        }

        // Evento de teclado: tecla ESPACIO
        if (IsKeyPressed(KEY_SPACE)) {
            mensaje = "Tecla ESPACIO presionada";
            colorMensaje = YELLOW;
        }

        // --- Dibujo ---
        BeginDrawing();
        ClearBackground(BLACK);

        if (imagenesOk) {
            // Fondo ajustado al tamano de la ventana
            DrawTexturePro(fondo,
                { 0, 0, (float)fondo.width, (float)fondo.height },
                { 0, 0, (float)ANCHO, (float)ALTO },
                { 0, 0 }, 0.0f, WHITE);

            // Personaje (solo si esta visible)
            if (personajeVisible) {
                DrawTexturePro(personaje,
                    { 0, 0, (float)personaje.width, (float)personaje.height },
                    { personajeX, PERSONAJE_Y, TAM, TAM },
                    { 0, 0 }, 0.0f, WHITE);
            }
        } else {
            DrawText("No se encontraron fondo.png / personaje.png", 100, 190, 24, RED);
            DrawText("Ponlas junto al ejecutable y vuelve a abrirlo", 100, 225, 20, LIGHTGRAY);
        }

        // Barra de mensajes
        DrawRectangle(0, 0, ANCHO, 44, Fade(BLACK, 0.7f));
        DrawText(mensaje.c_str(), 16, 12, 22, colorMensaje);

        // Boton 1
        DrawRectangleRec(boton1, sobre1 ? SKYBLUE : DARKBLUE);
        DrawRectangleLinesEx(boton1, 3, RAYWHITE);
        DrawText("Mover personaje", 90, 383, 24, WHITE);

        // Boton 2
        DrawRectangleRec(boton2, sobre2 ? ORANGE : MAROON);
        DrawRectangleLinesEx(boton2, 3, RAYWHITE);
        DrawText("Mostrar / Ocultar", 470, 383, 24, WHITE);

        // Contadores
        DrawText(TextFormat("Clics B1: %d   Clics B2: %d", clicsBoton1, clicsBoton2),
                 ANCHO - 290, ALTO - 24, 18, LIGHTGRAY);

        EndDrawing();
    }

    // ---------- 6. Liberar recursos ----------
    UnloadTexture(fondo);
    UnloadTexture(personaje);
    CloseWindow();
    return 0;
}
