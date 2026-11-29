#pragma once
#include "Archivos.h"

namespace AlgoritmosProyectoFinal2 {

	using namespace System;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	// Muestra los 10 mejores puntajes guardados en puntajes.dat
	public ref class Marcador : public System::Windows::Forms::Form
	{
	private:
		Label^ lblTitulo;
		Label^ lblLista;
		Button^ btnCerrar;

	public:
		Marcador(void)
		{
			this->Text = "Marcador";
			this->ClientSize = System::Drawing::Size(560, 540);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->StartPosition = FormStartPosition::CenterScreen;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->BackColor = Color::FromArgb(20, 20, 32);

			lblTitulo = gcnew Label();
			lblTitulo->AutoSize = true;
			lblTitulo->Font = gcnew System::Drawing::Font("Comic Sans MS", 22.0f, FontStyle::Bold);
			lblTitulo->ForeColor = Color::Lime;
			lblTitulo->Text = "MARCADOR";
			lblTitulo->Location = System::Drawing::Point(170, 20);

			lblLista = gcnew Label();
			lblLista->AutoSize = true;
			lblLista->Font = gcnew System::Drawing::Font("Consolas", 14.0f);   // letra de ancho fijo para alinear las columnas
			lblLista->ForeColor = Color::White;
			lblLista->Text = ConstruirLista();
			lblLista->Location = System::Drawing::Point(40, 90);

			btnCerrar = gcnew Button();
			btnCerrar->Text = "CERRAR";
			btnCerrar->Font = gcnew System::Drawing::Font("Comic Sans MS", 14.0f, FontStyle::Bold);
			btnCerrar->BackColor = SystemColors::HotTrack;
			btnCerrar->UseVisualStyleBackColor = false;
			btnCerrar->Location = System::Drawing::Point(170, 465);
			btnCerrar->Size = System::Drawing::Size(220, 52);
			btnCerrar->Click += gcnew System::EventHandler(this, &Marcador::btnCerrar_Click);

			this->AcceptButton = btnCerrar;
			this->CancelButton = btnCerrar;

			this->Controls->Add(lblTitulo);
			this->Controls->Add(lblLista);
			this->Controls->Add(btnCerrar);
		}

	private:
		// Lee el binario ya ordenado de mayor a menor y arma el texto de las 10 primeras filas
		String^ ConstruirLista()
		{
			std::vector<RegistroPuntaje> lista = LeerPuntajesOrdenados();
			if (lista.size() == 0) return "Aun no hay puntajes guardados";

			int cuantos = (int)lista.size();
			if (cuantos > 10) cuantos = 10;

			String^ texto = "";
			for (int i = 0; i < cuantos; i++) {
				String^ posicion = System::Convert::ToString(i + 1)->PadLeft(2);
				String^ nombre = gcnew String(lista[i].nombre);
				String^ puntaje = System::Convert::ToString(lista[i].puntaje)->PadLeft(8);
				texto = texto + posicion + ".  " + nombre->PadRight(20) + puntaje + "\r\n";
			}
			return texto;
		}
		System::Void btnCerrar_Click(System::Object^ sender, System::EventArgs^ e)
		{
			this->Close();
		}
	private: System::Void InitializeComponent() {
		this->SuspendLayout();
		// 
		// Marcador
		// 
		this->ClientSize = System::Drawing::Size(284, 261);
		this->Name = L"Marcador";
		this->Load += gcnew System::EventHandler(this, &Marcador::Marcador_Load);
		this->ResumeLayout(false);
	}
	private: System::Void Marcador_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}