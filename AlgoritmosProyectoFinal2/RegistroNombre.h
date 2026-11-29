#pragma once
#include "VariablesGlobales.h"

namespace AlgoritmosProyectoFinal2 {

	using namespace System;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	// Ventana que pide el nombre del jugador antes del menu de niveles.
	// Deja el nombre en la variable global nombreJugador (char[20]) para el marcador.
	// Devuelve DialogResult::OK si el jugador escribio un nombre.
	public ref class RegistroNombre : public System::Windows::Forms::Form
	{
	private:
		Label^ lblTitulo;
		Label^ lblError;
		TextBox^ txtNombre;
		Button^ btnAceptar;

	public:
		RegistroNombre(void)
		{
			this->Text = "Registro de jugador";
			this->ClientSize = System::Drawing::Size(560, 260);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->StartPosition = FormStartPosition::CenterScreen;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->BackColor = Color::FromArgb(20, 20, 32);

			lblTitulo = gcnew Label();
			lblTitulo->AutoSize = true;
			lblTitulo->Font = gcnew System::Drawing::Font("Comic Sans MS", 18.0f, FontStyle::Bold);
			lblTitulo->ForeColor = Color::Lime;
			lblTitulo->Text = "INGRESA TU NOMBRE";
			lblTitulo->Location = System::Drawing::Point(100, 30);

			txtNombre = gcnew TextBox();
			txtNombre->Font = gcnew System::Drawing::Font("Comic Sans MS", 18.0f);
			txtNombre->MaxLength = 19;   // el arreglo nombreJugador tiene 20 espacios (19 letras + el \0)
			txtNombre->Location = System::Drawing::Point(60, 100);
			txtNombre->Size = System::Drawing::Size(440, 40);

			lblError = gcnew Label();
			lblError->AutoSize = true;
			lblError->Font = gcnew System::Drawing::Font("Comic Sans MS", 10.0f);
			lblError->ForeColor = Color::OrangeRed;
			lblError->Text = "";
			lblError->Location = System::Drawing::Point(60, 148);

			btnAceptar = gcnew Button();
			btnAceptar->Text = "CONTINUAR";
			btnAceptar->Font = gcnew System::Drawing::Font("Comic Sans MS", 14.0f, FontStyle::Bold);
			btnAceptar->BackColor = SystemColors::HotTrack;
			btnAceptar->UseVisualStyleBackColor = false;
			btnAceptar->Location = System::Drawing::Point(170, 190);
			btnAceptar->Size = System::Drawing::Size(220, 52);
			btnAceptar->Click += gcnew System::EventHandler(this, &RegistroNombre::btnAceptar_Click);

			this->AcceptButton = btnAceptar;   // Enter = continuar

			this->Controls->Add(lblTitulo);
			this->Controls->Add(txtNombre);
			this->Controls->Add(lblError);
			this->Controls->Add(btnAceptar);
		}

	private:
		System::Void btnAceptar_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ nombre = txtNombre->Text->Trim();
			if (nombre->Length == 0) {
				lblError->Text = "Escribe un nombre para continuar";
				return;
			}
			// se copia letra por letra al arreglo de char (el binario no puede guardar un String^)
			int i = 0;
			while (i < nombre->Length && i < 19) {
				nombreJugador[i] = (char)nombre[i];
				i++;
			}
			nombreJugador[i] = '\0';
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
		}
	private: System::Void InitializeComponent() {
		this->SuspendLayout();
		// 
		// RegistroNombre
		// 
		this->ClientSize = System::Drawing::Size(284, 261);
		this->Name = L"RegistroNombre";
		this->Load += gcnew System::EventHandler(this, &RegistroNombre::RegistroNombre_Load);
		this->ResumeLayout(false);
	}
	private: System::Void RegistroNombre_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}