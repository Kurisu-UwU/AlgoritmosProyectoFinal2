#pragma once
#include "VariablesGlobales.h"
#include "Archivos.h"
#include "Dialogos.h"
#include "Marcador.h"

namespace AlgoritmosProyectoFinal2 {

	using namespace System;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;

	// Parte final del juego (se abre cuando se completan los 3 niveles):
	//   etapa 0: animacion de las grietas y aparecen Spider Punk y Gwen
	//   etapa 1: dialogo final de todos          (Dialogos/escena14.txt)
	//   etapa 2: tarjetas de la pregunta         (Dialogos/escena22.txt)
	//   etapa 3: el jugador elige un personaje   (A / D para moverse, Z o Enter para elegir)
	//   etapa 4: dialogo del personaje elegido   (escena15 = Miles, 16 = Miguel, 17 = Punk)
	//   etapa 5: puntuacion final, se guarda en puntajes.dat y se abre el marcador con Enter
	public ref class NivelFinal : public System::Windows::Forms::Form
	{
	private:
		Panel^ pnlEscena;
		Panel^ pnlTexto;
		System::Windows::Forms::Timer^ timerFinal;
		NovelaVisual^ novela;

		Graphics^ gr;
		BufferedGraphicsContext^ space;
		BufferedGraphics^ buffer;

		Bitmap^ bmpMapa2;
		Bitmap^ bmpMiles;
		Bitmap^ bmpMiguel;
		Bitmap^ bmpPunk;
		Bitmap^ bmpGwen;

		System::Drawing::Font^ fuenteTitulo;
		System::Drawing::Font^ fuenteGrande;
		System::Drawing::Font^ fuenteMediana;
		System::Drawing::Font^ fuenteChica;

		int ANCHO;
		int ALTO;
		int CALLE;       // y donde empieza la calle (los pies de los personajes quedan justo encima)
		int etapa;
		int cuadros;     // cuenta los ticks del timer (se usa en la animacion)
		int opcion;      // 1 = Miles, 2 = Miguel, 3 = Punk
		bool guardado;
		bool nuevoRecord;

	public:
		NivelFinal(void)
		{
			ANCHO = 1280;
			ALTO = 720;
			CALLE = 560;
			etapa = 0;
			cuadros = 0;
			opcion = 1;
			guardado = false;
			nuevoRecord = false;

			this->Text = "Final";
			this->ClientSize = System::Drawing::Size(ANCHO, ALTO);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->StartPosition = FormStartPosition::CenterScreen;
			this->MaximizeBox = false;
			this->BackColor = Color::Black;
			this->KeyPreview = true;

			pnlEscena = gcnew Panel();
			pnlEscena->Location = System::Drawing::Point(0, 0);
			pnlEscena->Size = System::Drawing::Size(ANCHO, ALTO);

			pnlTexto = gcnew Panel();   // aqui dibuja los cuadros de texto la NovelaVisual (mismo tamano que en NivelPunk)
			pnlTexto->Location = System::Drawing::Point(32, 615);
			pnlTexto->Size = System::Drawing::Size(1215, 89);
			pnlTexto->Visible = false;

			this->Controls->Add(pnlEscena);
			this->Controls->Add(pnlTexto);   // se agrega despues para que quede encima de pnlEscena

			fuenteTitulo = gcnew System::Drawing::Font("Comic Sans MS", 60.0f, FontStyle::Bold);
			fuenteGrande = gcnew System::Drawing::Font("Comic Sans MS", 24.0f, FontStyle::Bold);
			fuenteMediana = gcnew System::Drawing::Font("Comic Sans MS", 18.0f, FontStyle::Bold);
			fuenteChica = gcnew System::Drawing::Font("Comic Sans MS", 12.0f);

			timerFinal = gcnew System::Windows::Forms::Timer();
			timerFinal->Interval = 30;
			timerFinal->Tick += gcnew System::EventHandler(this, &NivelFinal::timerFinal_Tick);

			this->Load += gcnew System::EventHandler(this, &NivelFinal::NivelFinal_Load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &NivelFinal::NivelFinal_KeyDown);
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &NivelFinal::NivelFinal_FormClosing);
		}

	private:
		// ------------------------------------------------------------------ eventos
		System::Void NivelFinal_Load(System::Object^ sender, System::EventArgs^ e)
		{
			gr = pnlEscena->CreateGraphics();
			space = BufferedGraphicsManager::Current;
			buffer = space->Allocate(gr, pnlEscena->ClientRectangle);
			buffer->Graphics->InterpolationMode = InterpolationMode::NearestNeighbor;   // para que el pixel art no se vea borroso
			buffer->Graphics->PixelOffsetMode = PixelOffsetMode::Half;

			bmpMapa2 = gcnew Bitmap("Imagenes/MiguelMapa2.png");
			bmpMiles = gcnew Bitmap("Imagenes/MilesMorales.png");
			bmpMiguel = gcnew Bitmap("Imagenes/MiguelOhara.png");
			bmpPunk = gcnew Bitmap("Imagenes/SpiderPunk.png");
			bmpGwen = gcnew Bitmap("Imagenes/Gwen.png");

			novela = gcnew NovelaVisual(pnlTexto);
			timerFinal->Start();
		}
		System::Void NivelFinal_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
		{
			timerFinal->Stop();
			if (novela != nullptr) novela->Liberar();
		}
		System::Void NivelFinal_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			// mientras hay un dialogo, las teclas son para el dialogo (Espacio, Z, X...)
			if (novela != nullptr && novela->EstaActivo()) {
				novela->ProcesarTecla(e->KeyCode);
				return;
			}
			if (etapa == 3) {
				if (e->KeyCode == Keys::A || e->KeyCode == Keys::Left) {
					opcion--;
					if (opcion < 1) opcion = 3;
				}
				if (e->KeyCode == Keys::D || e->KeyCode == Keys::Right) {
					opcion++;
					if (opcion > 3) opcion = 1;
				}
				if (e->KeyCode == Keys::Z || e->KeyCode == Keys::Enter) {
					etapa = 4;
					novela->Iniciar(14 + opcion);   // 15 = Miles, 16 = Miguel, 17 = Punk
				}
			}
			else if (etapa == 5 && e->KeyCode == Keys::Enter) {
				Marcador^ frm = gcnew Marcador();
				frm->ShowDialog(this);
				this->DialogResult = System::Windows::Forms::DialogResult::OK;   // cierra el final
			}
		}
		System::Void timerFinal_Tick(System::Object^ sender, System::EventArgs^ e)
		{
			if (buffer == nullptr) return;
			cuadros++;
			Graphics^ g = buffer->Graphics;

			if (etapa == 0) {
				DibujarAnimacion(g);
				if (cuadros >= 20) {
					etapa = 1;
					novela->Iniciar(14);
				}
			}
			else if (etapa == 1) {
				DibujarEscena(g);
				if (!novela->EstaActivo()) {
					etapa = 2;
					novela->Iniciar(22);
				}
			}
			else if (etapa == 2) {
				g->Clear(Color::FromArgb(12, 12, 28));
				if (!novela->EstaActivo()) {
					etapa = 3;
					opcion = 1;
				}
			}
			else if (etapa == 3) {
				DibujarSeleccion(g);
			}
			else if (etapa == 4) {
				DibujarEleccion(g);
				if (!novela->EstaActivo()) {
					etapa = 5;
					GuardarResultado();
				}
			}
			else {
				DibujarResultado(g);
			}
			buffer->Render(gr);
		}

		//datos
		Bitmap^ BmpPersonaje(int n)
		{
			if (n == 1) return bmpMiles;
			if (n == 2) return bmpMiguel;
			return bmpPunk;
		}
		String^ NombrePersonaje(int n)
		{
			if (n == 1) return "MILES MORALES";
			if (n == 2) return "MIGUEL O'HARA";
			return "SPIDER PUNK";
		}
		// Se guarda una sola vez en puntajes.dat (archivo binario)
		void GuardarResultado()
		{
			if (guardado) return;
			guardado = true;
			int mejorAnterior = MejorPuntaje();
			nuevoRecord = (puntuaciontotal > mejorAnterior);
			GuardarPuntaje(nombreJugador, puntuaciontotal);
		}

		//dibujo
		void DibujarPersonaje(Graphics^ g, Bitmap^ bmp, int x, int y, int tam)
		{
			g->DrawImage(bmp, System::Drawing::Rectangle(x, y, tam, tam), System::Drawing::Rectangle(0, 0, 64, 64), GraphicsUnit::Pixel);
		}
		void DibujarFondo(Graphics^ g){
			buffer->Graphics->DrawImage(bmpMapa2, 0, 0, this->Width, this->Height);
		}
		void DibujarGrieta(Graphics^ g, int cx, int cy, double escala)
		{
		}
		// Miles y Miguel a la izquierda, Punk y Gwen a la derecha
		void DibujarEscena(Graphics^ g)
		{
			DibujarFondo(g);
			DibujarPersonaje(g, bmpMiles, 300, 300, 64 * 1.5);
			DibujarPersonaje(g, bmpMiguel, 470, 300, 64 * 1.5);
			DibujarPersonaje(g, bmpPunk, 800, 300, 64 * 1.5);
			DibujarPersonaje(g, bmpGwen, 970, 300, 64 * 1.5);
		}
		void DibujarAnimacion(Graphics^ g)
		{
		}
		void DibujarSeleccion(Graphics^ g)
		{
			g->Clear(Color::FromArgb(12, 12, 28));
			SolidBrush^ brTexto = gcnew SolidBrush(Color::White);
			SolidBrush^ brSel = gcnew SolidBrush(Color::FromArgb(50, 0, 255, 0));
			Pen^ penSel = gcnew Pen(Color::Lime, 4.0f);
			StringFormat^ centro = gcnew StringFormat();
			centro->Alignment = StringAlignment::Center;

			g->DrawString("Con cual de los 3 personajes te identificas mas?", fuenteGrande, brTexto, RectangleF(0.0f, 50.0f, (float)ANCHO, 60.0f), centro);
			for (int i = 1; i <= 3; i++) {
				int cx = 220 + (i - 1) * 420;   // centros: 220, 640 y 1060
				if (i == opcion) {
					g->FillRectangle(brSel, cx - 150, 190, 300, 380);
					g->DrawRectangle(penSel, cx - 150, 190, 300, 380);
				}
				DibujarPersonaje(g, BmpPersonaje(i), cx - 128, 220, 256);
				g->DrawString(NombrePersonaje(i), fuenteMediana, brTexto, RectangleF((float)(cx - 200), 500.0f, 400.0f, 40.0f), centro);
			}
			g->DrawString("A / D: moverte      Z o Enter: seleccionar", fuenteChica, brTexto, RectangleF(0.0f, 650.0f, (float)ANCHO, 30.0f), centro);

			delete brTexto;
			delete brSel;
			delete penSel;
			delete centro;
		}
		// Mientras se muestra el dialogo del personaje elegido
		void DibujarEleccion(Graphics^ g)
		{
			DibujarFondo(g);
			DibujarPersonaje(g, BmpPersonaje(opcion), ANCHO / 2 - 128, 330, 256);
		}
		void DibujarResultado(Graphics^ g)
		{
			g->Clear(Color::FromArgb(12, 12, 28));
			SolidBrush^ brTexto = gcnew SolidBrush(Color::White);
			SolidBrush^ brTitulo = gcnew SolidBrush(Color::Lime);
			SolidBrush^ brRecord = gcnew SolidBrush(Color::Gold);
			StringFormat^ centro = gcnew StringFormat();
			centro->Alignment = StringAlignment::Center;

			g->DrawString("FIN", fuenteTitulo, brTitulo, RectangleF(0.0f, 70.0f, (float)ANCHO, 110.0f), centro);
			g->DrawString("Jugador: " + gcnew String(nombreJugador), fuenteMediana, brTexto, RectangleF(0.0f, 250.0f, (float)ANCHO, 40.0f), centro);
			g->DrawString("Personaje elegido: " + NombrePersonaje(opcion), fuenteMediana, brTexto, RectangleF(0.0f, 310.0f, (float)ANCHO, 40.0f), centro);
			g->DrawString("Puntuacion final: " + System::Convert::ToString(puntuaciontotal), fuenteGrande, brTexto, RectangleF(0.0f, 380.0f, (float)ANCHO, 50.0f), centro);
			if (nuevoRecord) {
				g->DrawString("Nuevo mejor puntaje!", fuenteMediana, brRecord, RectangleF(0.0f, 450.0f, (float)ANCHO, 40.0f), centro);
			}
			g->DrawString("Presiona Enter para ver el marcador", fuenteChica, brTexto, RectangleF(0.0f, 620.0f, (float)ANCHO, 30.0f), centro);

			delete brTexto;
			delete brTitulo;
			delete brRecord;
			delete centro;
		}
	private: System::Void InitializeComponent() {
		this->SuspendLayout();
		// 
		// NivelFinal
		// 
		this->ClientSize = System::Drawing::Size(1241, 845);
		this->Name = L"NivelFinal";
		this->Load += gcnew System::EventHandler(this, &NivelFinal::NivelFinal_Load_1);
		this->ResumeLayout(false);

	}
private: System::Void NivelFinal_Load_1(System::Object^ sender, System::EventArgs^ e) {
	}
};
}
