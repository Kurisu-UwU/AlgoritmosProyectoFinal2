#pragma once
int tiempo = 0;
int puntuaciontotal = 0;

// ---- partida actual (la usan el menu, los niveles, el final y el marcador) ----
char nombreJugador[20] = "";        // nombre que se registra antes de entrar a los niveles
bool nivelMilesCompleto = false;    // se ponen en true cuando cada nivel termina bien
bool nivelMiguelCompleto = false;
bool nivelPunkCompleto = false;
