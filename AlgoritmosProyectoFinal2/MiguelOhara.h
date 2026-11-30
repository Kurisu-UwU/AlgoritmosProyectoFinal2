#pragma once
#include "Protagonistas.h"

#define DANO_ENEMIGO_MIGUEL    20
#define FRAMES_INMUNIDAD_MIGUEL 20

class MiguelOhara : public Protagonista {
private:
	int tiempoInmunidad;
public:
	MiguelOhara() { tiempoInmunidad = 0; }
	MiguelOhara(int x1, int y1, int anch, int alt, float e1, float vx1, float vy1, float a1, float vi1, float car, string n1, char mira, int idx, int idy) : Protagonista() {
		x = x1;
		y = y1;
		energia = e1;
		dx = vx1;
		dy = vy1;
		ataque = a1;
		vida = vi1;
		carga = car;
		nombre = n1;
		direccion = mira;
		ancho = anch;
		alto = alt;
		idX = idx;
		idY = idy;
		tiempoInmunidad = 0;
	};
	~MiguelOhara() {}

	bool EstaInmune() { return tiempoInmunidad > 0; }
	int GetTiempoInmunidad() { return tiempoInmunidad; }

	void ActualizarEstados() {
		if (tiempoInmunidad > 0) tiempoInmunidad--;
	}

	void RecibirDanio(int danio) {
		if (tiempoInmunidad > 0) return;
		vida -= danio;
		if (vida < 0) vida = 0;
		tiempoInmunidad = FRAMES_INMUNIDAD_MIGUEL;
	}

	void Reaparecer() {
		vida = 100;
		tiempoInmunidad = FRAMES_INMUNIDAD_MIGUEL;
	}

	void Dibujar(Graphics^ g, Bitmap^ bmp) {
		if (EstaInmune() && (tiempoInmunidad / 2) % 2 == 0) return;
		Protagonista::Dibujar(g, bmp);
	}
};