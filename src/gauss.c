#include "gauss.h"
#include <math.h>
#define MIN_PIVOT 1e-12
/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */


int eliminate(Matrix *mat, Matrix *b){

    if (mat->c != mat->r || b->r != mat->r || b->c != 1)
        return 2; // bledna wielkosc macierzy
    
    for(int i = 0; i < mat->r; i++)
    {

		int max = i;
		for(int j = i+1; j<mat->r; j++)
		{
			if(fabs(mat->data[j][i]) > fabs(mat->data[max][i]))
				max = j;
		}

		if(max != i)
		{
			double *tmp = mat->data[i];
			mat->data[i] = mat->data[max];
			mat->data[max] = tmp;

			tmp = b->data[i];
			b->data[i] = b->data[max];
            b->data[max] = tmp;

		}

        double pivot = mat->data[i][i];
        
        if(pivot > -MIN_PIVOT && pivot<MIN_PIVOT)
            return 1; // bedzie dzielenie przez zero wiec returnujemy error
        
        for(int j = i+1; j<mat->r; j++)
        {
            double czynik = mat->data[j][i]/pivot;
            
            for(int k = i; k< mat->r; k++)
            {
                mat->data[j][k] -= czynik * mat->data[i][k];
            }
            
            b->data[j][0] -= czynik * b->data[i][0];
        }
    }

    return 0; // udalo sie wykonac algorytm
}




