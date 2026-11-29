#pragma once
#include "Perseguidor.h"

class Gwen : public Perseguidor {
private:
    bool GwenPersigue;
public:
    Gwen(int x, int y, int velocidad, int alto, int ancho, bool existencia, int intervalo1) : Perseguidor(x, y, velocidad, alto, ancho, existencia) {
        GwenPersigue = false;
    }
    ~Gwen() {}

    bool GetPersigue() { return GwenPersigue; }
    void SetPersigue(bool persigue) { GwenPersigue = persigue; }
    void Dibujar(Graphics^ g, Bitmap^ bmp) override {
        System::Drawing::Rectangle sectionshow = System::Drawing::Rectangle(idX * anchura, idY * altura, anchura, altura);
        System::Drawing::Rectangle zoom = System::Drawing::Rectangle(x, y, anchura * 1.5, altura * 1.5);
        g->DrawImage(bmp, zoom, sectionshow, GraphicsUnit::Pixel);
    }
    void ProtaAnimacion() {
        idX++;
        if (idX > 15) idX = 0;
    }
    void Perseguir(Protagonista* protagonista, vector<Obstaculos*> obstaculos) override {
        if (!existencia) { return; }
        int movX = 0;
        int movY = 0;
        if (protagonista->GetPX() > x) {
            movX = dx; idY = 6;
        }
        else if (protagonista->GetPX() < x) {
            movX = -dx; idY = 7;
        }
        if (protagonista->GetPY() > y) {
            movY = dx; idY = 4;
        }
        else if (protagonista->GetPY() < y) {
            movY = -dx; idY = 5;
        }
        if (movY != 0) {
            Rectangle rectY(x, y + movY, anchura, altura);
            bool puedeMoverY = true;
            for (int i = 0; i < obstaculos.size(); i++) {
                if (obstaculos[i]->CrearRectangle().IntersectsWith(rectY)) {
                    puedeMoverY = false;
                    break;
                }
            }
            if (puedeMoverY)
                y += movY;
        }
        if (movX != 0) {
            Rectangle rectX(x + movX, y, anchura, altura);
            bool puedeMoverX = true;
            for (int i = 0; i < obstaculos.size(); i++) {
                if (obstaculos[i]->CrearRectangle().IntersectsWith(rectX)) {
                    puedeMoverX = false;
                    break;
                }
            }
            if (puedeMoverX)
                x += movX;
        }
    }
};
