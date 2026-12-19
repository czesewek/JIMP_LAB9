#include "gauss.h"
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

        int maxwiersz = i;
        for (int b = i+1; b < mat->r;b++) {
            double g = mat->data[b][i];
            double h = mat->data[maxwiersz][i];
            g = g < 0 ? -g : g;
            h = h < 0 ? -h : h;
            if (g > h)
                maxwiersz =b;
        }
            
        double *smat = mat->data[i];
        double *sb = b->data[i];
        mat->data[i] = mat->data[maxwiersz];
        mat->data[maxwiersz] = smat;

        b->data[i] = b->data[maxwiersz];
        b->data[maxwiersz] = sb;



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




