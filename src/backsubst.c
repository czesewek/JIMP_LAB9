#include "backsubst.h"
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int  backsubst(Matrix *x, Matrix *mat, Matrix *b) {
				if (x->c != 1 || x->r != mat->r || mat->c != mat->r || b->c != 1 || b->r != mat->r )
					return 2; // zle wielkosci macierzy
				int l_wierszy = mat->r;
				for (int i =l_wierszy-1; i >= 0; i--) {
					double ilepotrz = b->data[i][0];
					for (int j=i+1;j<l_wierszy;j++) {
						ilepotrz -= mat->data[i][j] * x->data[j][0];
					};
					
					if ( mat->data[i][i] < 1e-12 && mat->data[i][i] > -1e-12) return 1; // bedzie dzielenie przez zero

					x->data[i][0] = ilepotrz / mat->data[i][i];
				}

				return 0;
}


