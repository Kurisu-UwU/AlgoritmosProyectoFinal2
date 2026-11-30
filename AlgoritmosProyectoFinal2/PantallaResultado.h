#pragma once
#include "VariablesGlobales.h"

namespace AlgoritmosProyectoFinal2 {

	using namespace System;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class PantallaResultado : public System::Windows::Forms::Form
	{
	private:
		bool victoria;
		String^ nivel;
		String^ personaje;
		String^ mensaje;
		int tickApertura;   // para ignorar las teclas de los primeros instantes

		System::Drawing::Font^ fuenteTitulo;
		System::Drawing::Font^ fuenteGrande;
		System::Drawing::Font^ fuenteMediana;
		System::Drawing::Font^ fuenteChica;

	public:
		PantallaResultado(bool gano, String^ nombreNivel, String^ nombrePersonaje, String^ texto){
			victoria = gano;
			nivel = nombreNivel;
			personaje = nombrePersonaje;
			mensaje = texto;
			tickApertura = Environment::TickCount;

			this->ClientSize = System::Drawing::Size(1000, 640);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->StartPosition = FormStartPosition::CenterParent;
			this->BackColor = Color::FromArgb(12, 12, 28);
			this->KeyPreview = true;
			this->DoubleBuffered = true;

			fuenteTitulo = gcnew System::Drawing::Font("Comic Sans MS", 60.0f, FontStyle::Bold);
			fuenteGrande = gcnew System::Drawing::Font("Comic Sans MS", 24.0f, FontStyle::Bold);
			fuenteMediana = gcnew System::Drawing::Font("Comic Sans MS", 18.0f, FontStyle::Bold);
			fuenteChica = gcnew System::Drawing::Font("Comic Sans MS", 12.0f);

			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &PantallaResultado::PantallaResultado_KeyDown);
		}
	protected:
		~PantallaResultado(){
			if (fuenteTitulo != nullptr) delete fuenteTitulo;
			if (fuenteGrande != nullptr) delete fuenteGrande;
			if (fuenteMediana != nullptr) delete fuenteMediana;
			if (fuenteChica != nullptr) delete fuenteChica;
		}

		virtual void OnPaint(PaintEventArgs^ e) override{
			Form::OnPaint(e);
			Graphics^ g = e->Graphics;
			float ancho = (float)this->ClientSize.Width;

			SolidBrush^ brTexto = gcnew SolidBrush(Color::White);
			SolidBrush^ brSuave = gcnew SolidBrush(Color::LightGray);
			SolidBrush^ brTitulo;
			if (victoria) brTitulo = gcnew SolidBrush(Color::Lime);
			else brTitulo = gcnew SolidBrush(Color::OrangeRed);
			StringFormat^ centro = gcnew StringFormat();
			centro->Alignment = StringAlignment::Center;

			String^ titulo;
			String^ ayuda;
			if (victoria) {
				titulo = "VICTORIA";
				ayuda = "Presiona Enter para continuar";
			}
			else {
				titulo = "DERROTA";
				ayuda = "Enter: reintentar          Esc: salir al menu";
			}

			g->DrawString(titulo, fuenteTitulo, brTitulo, RectangleF(0.0f, 50.0f, ancho, 110.0f), centro);
			g->DrawString(nivel, fuenteGrande, brTexto, RectangleF(0.0f, 190.0f, ancho, 50.0f), centro);
			g->DrawString(mensaje, fuenteMediana, brSuave, RectangleF(0.0f, 245.0f, ancho, 40.0f), centro);
			g->DrawString("Jugador: " + gcnew String(nombreJugador), fuenteMediana, brTexto, RectangleF(0.0f, 340.0f, ancho, 40.0f), centro);
			g->DrawString("Personaje: " + personaje, fuenteMediana, brTexto, RectangleF(0.0f, 400.0f, ancho, 40.0f), centro);
			g->DrawString("Puntuacion: " + System::Convert::ToString(puntuaciontotal), fuenteGrande, brTexto, RectangleF(0.0f, 470.0f, ancho, 50.0f), centro);
			g->DrawString(ayuda, fuenteChica, brTexto, RectangleF(0.0f, 585.0f, ancho, 30.0f), centro);

			delete brTexto;
			delete brSuave;
			delete brTitulo;
			delete centro;
		}
	private:
		System::Void PantallaResultado_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e){
			if (Environment::TickCount - tickApertura < 700) return;   // evita cerrarla sin querer con una tecla pulsada justo antes
			if (e->KeyCode == Keys::Enter || e->KeyCode == Keys::Z) {
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}
			else if (!victoria && (e->KeyCode == Keys::Escape || e->KeyCode == Keys::X)) {
				this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			}
		}
	private: System::Void InitializeComponent() {
		this->SuspendLayout();
		// 
		// PantallaResultado
		// 
		this->ClientSize = System::Drawing::Size(984, 601);
		this->MaximizeBox = false;
		this->MinimizeBox = false;
		this->Name = L"PantallaResultado";
		this->Text = L"Resultado";
		this->Load += gcnew System::EventHandler(this, &PantallaResultado::PantallaResultado_Load);
		this->ResumeLayout(false);

	}
	private: System::Void PantallaResultado_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}