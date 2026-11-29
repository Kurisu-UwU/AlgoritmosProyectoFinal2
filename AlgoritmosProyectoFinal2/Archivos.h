#pragma once
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

// =====================================================================
//  DIALOGOS: archivos de texto  (Dialogos/escenaNN.txt)
//  Cada linea del archivo es una linea de dialogo, con 7 campos separados por |
//     nombre|perfil|izq|velocidad|desde|hasta|texto
//  izq = 1 (retrato a la izquierda) o 0 (derecha)
//  desde/hasta solo los usa el narrador (perfil 13); en las demas lineas van en 0
//  Guardar los .txt en formato ANSI para que se vean las tildes y la enie
// =====================================================================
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

	// corta de "linea" el primer campo (hasta el |) y lo devuelve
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

// =====================================================================
//  PUNTAJES: archivo binario  (puntajes.dat)
//  Se guardan registros de tamano fijo, uno detras de otro.
//  No se puede usar String^ ni string dentro: por eso char[20].
// =====================================================================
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

// Lee todos los registros (si el archivo no existe devuelve la lista vacia)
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

// Igual que LeerPuntajes pero ordenado de mayor a menor (metodo burbuja)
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

// Mayor puntaje guardado (0 si no hay ninguno)
inline int MejorPuntaje() {
	vector<RegistroPuntaje> lista = LeerPuntajes();
	int mejor = 0;
	for (int i = 0; i < (int)lista.size(); i++) {
		if (lista[i].puntaje > mejor) mejor = lista[i].puntaje;
	}
	return mejor;
}
