#pragma once
#include "Objeto.h"
#include "Obstaculos.h"
#include "Protagonistas.h"
using namespace System::Drawing;

class NPC {
private:
    Objeto* objeto;
    Obstaculos* obstaculo;
    int radio;
    bool cerca;
    bool cercaAnterior;

public:
    NPC(int x, int y, int ancho, int alto, int radioAccion) {
        objeto = new Objeto(x, y, 0, alto, ancho, true);
        obstaculo = new Obstaculos(x, y, 0, alto, ancho, true);
        radio = radioAccion;
        cerca = false;
        cercaAnterior = false;
    }

    ~NPC() {
        delete objeto;
        delete obstaculo;
    }

    Objeto* GetObjeto() { return objeto; }
    Obstaculos* GetObstaculo() { return obstaculo; }
    int GetRadio() { return radio; }
    void SetRadio(int r) { radio = r; }

   
    Rectangle ZonaAccion() {
        Rectangle r(objeto->GetX(), objeto->GetY(), objeto->GetAncho(), objeto->GetAlto());
        r.Inflate(radio, radio);
        return r;
    }

    bool Actualizar(Protagonista* p) {
        cercaAnterior = cerca;
        cerca = ZonaAccion().IntersectsWith(p->CrearRectangle());
        return cerca;
    }

    bool EstaCerca() { return cerca; }
    bool AcabaDeAcercarse() { return cerca && !cercaAnterior; }
    bool AcabaDeAlejarse() { return !cerca && cercaAnterior; }

    void Dibujar(Graphics^ g, Bitmap^ bmp) {
        objeto->Dibujar(g, bmp);
    }

    void DibujarAviso(Graphics^ g) {
        if (!cerca) return;
        g->DrawString("[E] Hablar", SystemFonts::DefaultFont, Brushes::White,
            (float)objeto->GetX(), (float)(objeto->GetY() - 16));
    }

    void DibujarHitbox(Graphics^ g) {
        obstaculo->Dibujar(g);
        g->DrawRectangle(Pens::Cyan, ZonaAccion());
    }
};