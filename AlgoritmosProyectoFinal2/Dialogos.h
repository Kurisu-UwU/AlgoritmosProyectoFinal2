#pragma once
#include "Archivos.h"

namespace AlgoritmosProyectoFinal2 {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;
	using namespace System::Windows::Forms;

	public ref class NovelaVisual {
	private:
		int MARG;
		int RET;

		Panel^ panel;
		System::Windows::Forms::Timer^ timer;

		// linea actual
		String^ nombreActual;
		int perfilActual;
		bool izqActual;
		String^ textoActual;
		int velActual;

		int escena;
		int indice;
		int visibles;
		double acum;
		int esperaAuto;
		int parteIntro;                 // escena 19: en que parte va (0 = contexto, 1 = canon, 2 = Miles con Spot)
		int elencoDesde, elencoHasta;   // narrador: que personajes del elenco se muestran en esta linea
		int anchoElenco;                // ancho que ocupan esos retratos
		bool activo;
		bool acelerado;
		ArchivoDialogos* dialogos;   // lineas de la escena actual (leidas de Dialogos/escenaNN.txt)
		String^ textoEnvuelto;

		Graphics^ grp;
		BufferedGraphicsContext^ space;
		BufferedGraphics^ buffer;

		Bitmap^ bmpPunk;
		Bitmap^ bmpSpot;
		Bitmap^ bmpGwen;
		Bitmap^ bmpMiles;
		Bitmap^ bmpMiguel;
		Bitmap^ bmpPeny;
		Bitmap^ bmpMargo;
		Bitmap^ bmpWoman;
		Bitmap^ bmpPeter;
		Bitmap^ bmpPavitr;
		Bitmap^ bmpNoir;

		System::Drawing::Font^ fuenteTexto;
		System::Drawing::Font^ fuenteNombre;
		System::Drawing::Font^ fuenteTitulo;
		System::Drawing::Font^ fuentePista;

	public:
		bool autoAvance;
		int pausaAuto;

		NovelaVisual(Panel^ p) {
			panel = p;
			MARG = 8; RET = 93;
			indice = 0; visibles = 0; acum = 0; esperaAuto = 0; escena = 0;
			activo = false; acelerado = false;
			dialogos = new ArchivoDialogos();
			autoAvance = false; pausaAuto = 1500;
			nombreActual = ""; textoActual = ""; textoEnvuelto = "";
			perfilActual = 0; izqActual = true; velActual = 40;
			parteIntro = 0; elencoDesde = 0; elencoHasta = 0; anchoElenco = 0;

			bmpPunk = gcnew Bitmap("Imagenes/SpiderPunk.png");
			bmpSpot = gcnew Bitmap("Imagenes/Spot.png");
			bmpGwen = gcnew Bitmap("Imagenes/Gwen.png");
			bmpMiles = gcnew Bitmap("Imagenes/MilesMorales.png");
			bmpMiguel = gcnew Bitmap("Imagenes/MiguelOhara.png");
			bmpPeny = gcnew Bitmap("Imagenes/PenyParker.png");
			bmpMargo = CargarBmp("Imagenes/MargoKees.png");
			bmpWoman = CargarBmp("Imagenes/SpiderWoman.png");
			bmpPeter = CargarBmp("Imagenes/PeterPorker.png");
			bmpPavitr = CargarBmp("Imagenes/Pavitr.png");
			bmpNoir = CargarBmp("Imagenes/Noir.png");

			fuenteTexto = gcnew System::Drawing::Font("Comic Sans MS", 14.0f);
			fuenteNombre = gcnew System::Drawing::Font("Comic Sans MS", 12.0f, FontStyle::Bold);
			fuenteTitulo = gcnew System::Drawing::Font("Comic Sans MS", 24.0f, FontStyle::Bold);
			fuentePista = gcnew System::Drawing::Font("Comic Sans MS", 8.0f);

			timer = gcnew System::Windows::Forms::Timer();
			timer->Interval = 20;
			timer->Tick += gcnew EventHandler(this, &NovelaVisual::Tick);
			panel->Click += gcnew EventHandler(this, &NovelaVisual::AlClick);

			int i = 0;
			while (i < panel->Controls->Count) { panel->Controls[i]->Visible = false; i++; }
			panel->Visible = false;
		}
		Bitmap^ CargarBmp(String^ ruta) {
			if (System::IO::File::Exists(ruta)) return gcnew Bitmap(ruta);
			return nullptr;
		}
		~NovelaVisual() { delete dialogos; }
		bool EstaActivo() { return activo; }

		// ---- reproducir un dialogo ------------------------------------------------------------------
		// 1 = Punk intro | 2 = Punk antes de Spot | 3 = Miles intro | 4 = Miles con Gwen | 5 = Miguel intro
		// 6 = Miguel 1 | 7 = Miguel 2 (llamada) | 8 = Miguel final | 9 = Peter Porker | 10 = Pavitr
		// 11 = Noir | 12 = Spider Woman | 13 = Spot escapa | 14 = Final (todos) | 15 = Final Miles
		// 16 = Final Miguel | 17 = Final Punk | 18 = Final nivel 3
		// 19 = Intro completa (narrador contexto + narrador canon + Miles con Spot) | 20 = solo narrador contexto | 21 = solo narrador canon
		void Iniciar(int numeroEscena) {
			escena = numeroEscena;
			indice = 0;
			parteIntro = 0;
			if (!dialogos->Cargar(ArchivoActual())) {
				MessageBox::Show("No se encontro el archivo de dialogo de la escena " + numeroEscena.ToString());
				return;
			}
			if (!CargarLinea()) return;
			acelerado = false; activo = true;

			panel->Visible = true;
			panel->BringToFront();

			if (buffer != nullptr) { delete buffer; buffer = nullptr; }
			if (grp != nullptr) { delete grp; grp = nullptr; }
			grp = panel->CreateGraphics();
			space = BufferedGraphicsManager::Current;
			buffer = space->Allocate(grp, panel->ClientRectangle);
			buffer->Graphics->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
			buffer->Graphics->InterpolationMode = InterpolationMode::NearestNeighbor;
			buffer->Graphics->PixelOffsetMode = PixelOffsetMode::Half;

			PrepararTexto();
			timer->Start();
		}
		// Devuelve true si la tecla fue consumida por el dialogo
		bool ProcesarTecla(Keys k) {
			if (!activo) return false;
			switch (k) {
			case Keys::Space:
			case Keys::Enter:
			case Keys::E:
				Avanzar();
				break;
			case Keys::Z:
				acelerado = true;
				break;
			case Keys::X:
				Terminar();
				break;
			default: break;
			}
			return true;
		}
		void Liberar() {
			timer->Stop();
			activo = false;
			if (buffer != nullptr) { delete buffer; buffer = nullptr; }
			if (grp != nullptr) { delete grp; grp = nullptr; }
		}

	private:
		// =====================  LOS DIALOGOS  =====================
		void Linea(String^ n, int perfil, bool izq, String^ t, int v) {
			nombreActual = n; perfilActual = perfil; izqActual = izq; textoActual = t->Trim(); velActual = v;
			elencoDesde = 0; elencoHasta = 0;
		}
		// Narrador (perfil 13): sin retrato propio; muestra los personajes del elenco desde..hasta-1 (ver PerfilElenco)
		void LineaNarrador(String^ t, int v, int desde, int hasta) {
			nombreActual = "Narrador"; perfilActual = 13; izqActual = true; textoActual = t->Trim(); velActual = v;
			elencoDesde = desde; elencoHasta = hasta;
		}
		// Orden del elenco: 0 Gwen | 1 Spider Punk | 2 Miguel | 3 Miles | 4 Spot
		int PerfilElenco(int i) {
			switch (i) {
			case 0: return 4;
			case 1: return 3;
			case 2: return 2;
			case 3: return 1;
			default: return 5;
			}
		}
		// Devuelve false cuando ya no hay mas lineas
		bool CargarLinea() {
			if (escena == 19) return LineaIntroCompleta();
			return LineaDeArchivo();
		}
		// Numero del archivo Dialogos/escenaNN.txt que le toca a la escena actual
		// (la 19 encadena tres archivos: 20 narrador contexto -> 21 narrador canon -> 3 Miles con Spot)
		int ArchivoActual() {
			if (escena != 19) return escena;
			if (parteIntro == 0) return 20;
			if (parteIntro == 1) return 21;
			return 3;
		}
		// Toma la linea "indice" del archivo ya cargado y la pasa a Linea / LineaNarrador
		bool LineaDeArchivo() {
			if (indice >= dialogos->Cantidad()) return false;
			LineaDialogo l = dialogos->Obtener(indice);
			String^ nombre = gcnew String(l.nombre.c_str());
			String^ texto = gcnew String(l.texto.c_str());
			if (l.perfil == 13) LineaNarrador(texto, l.velocidad, l.desde, l.hasta);
			else Linea(nombre, l.perfil, l.izq, texto, l.velocidad);
			return true;
		}
		// Escena 19: cuando se acaba una parte carga el archivo de la siguiente
		bool LineaIntroCompleta() {
			bool hay = LineaDeArchivo();
			while (!hay && parteIntro < 2) {
				parteIntro++;
				indice = 0;
				dialogos->Cargar(ArchivoActual());
				hay = LineaDeArchivo();
			}
			return hay;
		}
		// =========================================================

		void AlClick(Object^ sender, EventArgs^ e) { Avanzar(); }
		void Avanzar() {
			if (!activo) return;
			if (visibles < textoEnvuelto->Length) {
				visibles = textoEnvuelto->Length;
				return;
			}
			indice++;
			if (!CargarLinea()) { Terminar(); return; }
			PrepararTexto();
		}
		void Terminar() {
			timer->Stop();
			activo = false;
			acelerado = false;
			panel->Visible = false;
		}
		void PrepararTexto() {
			visibles = 0; acum = 0; esperaAuto = 0;
			int W = panel->ClientSize.Width;
			anchoElenco = (elencoHasta - elencoDesde) * 54;   // 48 de retrato + 6 de separacion
			if (perfilActual == 0) { textoEnvuelto = Envolver(textoActual, fuenteTitulo, W - 80.0f); }
			else if (perfilActual == 13) { textoEnvuelto = Envolver(textoActual, fuenteTexto, W - 64.0f - anchoElenco); }
			else { textoEnvuelto = Envolver(textoActual, fuenteTexto, W - (MARG + RET + 16) - 24.0f); }
		}
		// parte el texto en renglones segun el ancho disponible, palabra por palabra
		String^ Envolver(String^ t, System::Drawing::Font^ f, float ancho) {
			Graphics^ g = buffer->Graphics;
			String^ resultado = "";
			String^ linea = "";
			int pos = 0;
			while (pos <= t->Length) {
				int sig = t->IndexOf(' ', pos);
				if (sig < 0) sig = t->Length;
				String^ p = t->Substring(pos, sig - pos);
				pos = sig + 1;
				String^ prueba = (linea->Length == 0) ? p : (linea + " " + p);
				if (linea->Length > 0 && g->MeasureString(prueba, f).Width > ancho) {
					resultado = resultado + linea + "\n";
					linea = p;
				}
				else { linea = prueba; }
			}
			return resultado + linea;
		}
		// pausa DESPUES de mostrar la letra anterior (los puntos y signos hacen pausa dramatica)
		double RetardoDespuesDe(wchar_t anterior, int velocidad) {
			if (anterior == L'\n') return 0.0;
			if (anterior == L'.' || anterior == L',' || anterior == L'?' || anterior == L'!') return velocidad * 6.0;
			return (double)velocidad;
		}
		void Tick(Object^ sender, EventArgs^ e) {
			if (!activo) return;
			int total = textoEnvuelto->Length;

			if (visibles < total) {
				acum += timer->Interval * (acelerado ? 8.0 : 1.0);
				while (visibles < total) {
					double d = (visibles == 0) ? 0.0 : RetardoDespuesDe(textoEnvuelto[visibles - 1], velActual);
					if (acum < d) break;
					acum -= d;
					visibles++;
				}
			}
			else if (autoAvance) {
				esperaAuto += timer->Interval;
				if (esperaAuto >= pausaAuto) {
					Avanzar();
					if (!activo) return;
				}
			}
			Dibujar();
		}
		Color ColorDe(int perfil) {
			switch (perfil) {
			case 1:  return Color::FromArgb(220, 40, 70);
			case 2:  return Color::FromArgb(210, 30, 30);
			case 3:  return Color::FromArgb(235, 60, 60);
			case 4:  return Color::FromArgb(255, 105, 180);
			case 5:  return Color::FromArgb(235, 235, 235);
			case 6:  return Color::FromArgb(0, 200, 170);
			case 7:  return Color::FromArgb(255, 200, 40);
			case 8:  return Color::FromArgb(150, 110, 255);
			case 9:  return Color::FromArgb(255, 150, 170);
			case 10: return Color::FromArgb(60, 140, 255);
			case 11: return Color::FromArgb(140, 140, 150);
			case 12: return Color::FromArgb(255, 200, 40);
			case 13: return Color::FromArgb(230, 200, 120);
			default: return Color::FromArgb(255, 128, 0);
			}
		}
		Bitmap^ BmpDe(int perfil) {
			switch (perfil) {
			case 1:  return bmpMiles;
			case 2:  return bmpMiguel;
			case 3:  return bmpPunk;
			case 4:  return bmpGwen;
			case 5:  return bmpSpot;
			case 6:  return bmpMargo;
			case 7:  return bmpWoman;
			case 8:  return bmpPeny;
			case 9:  return bmpPeter;
			case 10: return bmpPavitr;
			case 11: return bmpNoir;
			default: return nullptr;
			}
		}
		void Dibujar() {
			Graphics^ g = buffer->Graphics;
			int W = panel->ClientSize.Width;
			int H = panel->ClientSize.Height;
			Color acento = ColorDe(perfilActual);
			bool lineaCompleta = (visibles >= textoEnvuelto->Length);

			g->Clear(Color::FromArgb(20, 20, 32));
			Pen^ penBorde = gcnew Pen(acento, 3.0f);
			g->DrawRectangle(penBorde, 1, 1, W - 3, H - 3);

			SolidBrush^ brTexto = gcnew SolidBrush(Color::White);
			SolidBrush^ brAcento = gcnew SolidBrush(acento);
			SolidBrush^ brPista = gcnew SolidBrush(Color::FromArgb(130, 130, 150));
			StringFormat^ fmtDer = gcnew StringFormat();
			fmtDer->Alignment = StringAlignment::Far;

			String^ visible = textoEnvuelto->Substring(0, visibles);

			if (perfilActual == 0) {
				// tarjeta de titulo: texto grande centrado
				StringFormat^ fmtCentro = gcnew StringFormat();
				fmtCentro->Alignment = StringAlignment::Center;
				fmtCentro->LineAlignment = StringAlignment::Center;
				g->DrawString(visible, fuenteTitulo, brAcento, RectangleF(0.0f, 0.0f, (float)W, (float)H), fmtCentro);
				delete fmtCentro;
			}
			else if (perfilActual == 13) {
				// narrador: texto a la izquierda y, a la derecha, los retratos de los personajes que aparecen
				int x0 = 24;
				int x1 = W - 24 - anchoElenco - 16;
				int cuantos = elencoHasta - elencoDesde;
				for (int i = 0; i < cuantos; i++) {
					int perfil = PerfilElenco(elencoDesde + i);
					int px = W - 24 - anchoElenco + i * 54;
					System::Drawing::Rectangle marco = System::Drawing::Rectangle(px, (H - 48) / 2, 48, 48);
					SolidBrush^ brFondo = gcnew SolidBrush(Color::FromArgb(120, 120, 150));
					g->FillRectangle(brFondo, marco);
					Bitmap^ bmp = BmpDe(perfil);
					if (bmp != nullptr) {
						g->DrawImage(bmp, marco, System::Drawing::Rectangle(12, 0, 40, 40), GraphicsUnit::Pixel);
					}
					Pen^ penRetrato = gcnew Pen(ColorDe(perfil), 2.0f);
					g->DrawRectangle(penRetrato, marco);
					delete penRetrato;
					delete brFondo;
				}
				g->DrawString(nombreActual, fuenteNombre, brAcento, (float)x0, 5.0f);
				g->DrawString(visible, fuenteTexto, brTexto, (float)x0, 32.0f);
				g->DrawString("Espacio: siguiente  |  Z: rapido  |  X: saltar", fuentePista, brPista,
					RectangleF((float)x0, 8.0f, (float)(x1 - x0), 18.0f), fmtDer);
			}
			else {
				// retrato
				int px = izqActual ? MARG : W - MARG - RET;
				System::Drawing::Rectangle marco = System::Drawing::Rectangle(px, MARG, RET, RET);
				SolidBrush^ brFondo = gcnew SolidBrush(Color::FromArgb(120, 120, 150));
				g->FillRectangle(brFondo, marco);
				Bitmap^ bmp = BmpDe(perfilActual);
				if (bmp != nullptr) {
					System::Drawing::Rectangle recorte = System::Drawing::Rectangle(12, 0, 40, 40);
					if (perfilActual == 8) recorte = System::Drawing::Rectangle(140, 45, 190, 190);
					g->DrawImage(bmp, marco, recorte, GraphicsUnit::Pixel);
				}
				g->DrawRectangle(penBorde, marco);
				delete brFondo;
				// nombre y texto
				int x0 = izqActual ? (MARG + RET + 16) : 24;
				int x1 = izqActual ? (W - 24) : (W - MARG - RET - 16);
				g->DrawString(nombreActual, fuenteNombre, brAcento, (float)x0, 5.0f);
				g->DrawString(visible, fuenteTexto, brTexto, (float)x0, 32.0f);
				g->DrawString("Espacio: siguiente  |  Z: rapido  |  X: saltar", fuentePista, brPista,
					RectangleF((float)x0, 8.0f, (float)(x1 - x0), 18.0f), fmtDer);
			}
			if (lineaCompleta && ((Environment::TickCount / 400) % 2 == 0)) {
				int tx = W - 40;
				int ty = H - 24;
				if (perfilActual == 13) tx = W - 24 - anchoElenco - 40;
				else if (perfilActual != 0 && !izqActual) tx = W - MARG - RET - 16 - 24;
				for (int i = 0; i < 10; i++) {
					g->FillRectangle(brAcento, tx + i, ty + i, 16 - 2 * i, 1);
				}
			}
			delete penBorde; delete brTexto; delete brAcento; delete brPista; delete fmtDer;
			buffer->Render(grp);
		}
	};
}