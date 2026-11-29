#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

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
	// corta de "linea" cuando | y lo devuelve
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
public:
	// Lee Dialogos/escenaNN.txt completo. Devuelve false si el archivo no existe.
	bool Cargar(int numero) {
		lineas.clear();
		string ruta = "Dialogos/escena";
		ruta = ruta + to_string(numero) + ".txt";

		ifstream archivo(ruta);
		if (!archivo.is_open()) return false;

		string linea;
		while (getline(archivo, linea)) {
			if (linea.size() > 0 && linea[linea.size() - 1] == '\r') linea = linea.substr(0, linea.size() - 1);
			if (linea.size() == 0) continue;
			LineaDialogo l;
			l.nombre = TomarCampo(linea);
			l.perfil = atoi(TomarCampo(linea).c_str());
			l.izq = (TomarCampo(linea) == "1");
			l.velocidad = atoi(TomarCampo(linea).c_str());
			l.desde = atoi(TomarCampo(linea).c_str());
			l.hasta = atoi(TomarCampo(linea).c_str());
			l.texto = linea;
			lineas.push_back(l);
		}
		archivo.close();
		return true;
	}
	int Cantidad() { return (int)lineas.size(); }
	LineaDialogo Obtener(int i) { return lineas[i]; }
};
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
// Lee todos los registros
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
//ordenado de mayor a menor
inline vector<RegistroPuntaje> LeerPuntajesOrdenados() {
	vector<RegistroPuntaje> lista = LeerPuntajes();
	int n = (int)lista.size();
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (lista[j].puntaje < lista[j + 1].puntaje) {
				RegistroPuntaje aux = lista[j];
				lista[j] = lista[j + 1];
				lista[j + 1] = aux;
			}
		}
	}
	return lista;
}
// Mayor puntaje guardado
inline int MejorPuntaje() {
	vector<RegistroPuntaje> lista = LeerPuntajes();
	int mejor = 0;
	for (int i = 0; i < (int)lista.size(); i++) {
		if (lista[i].puntaje > mejor) mejor = lista[i].puntaje;
	}
	return mejor;
}