#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

// cada linea del archivo == linea del dialogo/narracion
// nombre | perfil | izq(booleano) | velocidad | desde | hasta | texto
// impotante lo de arriba no vaya a ser que no sepan, sería el colmo noononon muy mal

using namespace std;
struct LineaDialogo {
	string nombre;
	int perfil;
	bool izq;
	int velocidad;
	int desde, hasta;
	string texto;
};
class ArchivoDialogos {
private:
	vector<LineaDialogo> lineas;
public:
	// Lee por cada |
	string TomarCampo(string& linea) {
		int pos = linea.find('|');
		if (pos < 0) {
			string todo = linea;
			linea = "";
			return todo;
		}
		string campo = linea.substr(0, pos);
		linea = linea.substr(pos + 1);
		return campo;
	}
	// Lee Dialogos/escena(numero).txt completo.
	bool Cargar(int numero) {
		lineas.clear();
		string ruta = "Dialogos/escena" + to_string(numero) + ".txt";

		ifstream archivo(ruta);
		if (!archivo.is_open()) return false;

		string linea;
		while (getline(archivo, linea)) {
			if (linea.size() > 0 && linea[linea.size() - 1] == '\r') linea = linea.substr(0, linea.size() - 1);
			if (linea.size() == 0) continue;   // ignora lineas vacias
			LineaDialogo l;
			l.nombre = TomarCampo(linea);
			l.perfil = atoi(TomarCampo(linea).c_str());
			l.izq = (TomarCampo(linea) == "1");
			l.velocidad = atoi(TomarCampo(linea).c_str());
			l.desde = atoi(TomarCampo(linea).c_str());
			l.hasta = atoi(TomarCampo(linea).c_str());
			l.texto = linea;   // lo que queda es el texto
			lineas.push_back(l);
		}
		archivo.close();
		return true;
	}
	int Cantidad() { return (int)lineas.size(); }
	LineaDialogo Obtener(int i) { return lineas[i]; }
};
//para puntajes
struct RegistroPuntaje {
	char nombre[20];
	int puntaje;
};
// Agrega un registro al final del archivo
inline void GuardarPuntaje(const char* nombre, int puntaje) {
	RegistroPuntaje r;
	int i = 0;
	while (i < 19 && nombre[i] != '\0') { r.nombre[i] = nombre[i]; i++; }
	r.nombre[i] = '\0';
	r.puntaje = puntaje;

	ofstream archivo("puntajes.dat", ios::binary | ios::app);
	archivo.write((char*)&r, sizeof(RegistroPuntaje));
	archivo.close();
}
// Lee todos registros
inline vector<RegistroPuntaje> LeerPuntajes() {
	vector<RegistroPuntaje> lista;
	ifstream archivo("puntajes.dat", ios::binary);
	RegistroPuntaje r;
	while (archivo.read((char*)&r, sizeof(RegistroPuntaje))) {
		lista.push_back(r);
	}
	archivo.close();
	return lista;
}
// Mayor puntaje guardado (0 si no hay ninguno)
inline int MejorPuntaje() {
	vector<RegistroPuntaje> lista = LeerPuntajes();
	int mejor = 0;
	for (int i = 0; i < (int)lista.size(); i++) {
		if (lista[i].puntaje > mejor) mejor = lista[i].puntaje;
	}
	return mejor;
}