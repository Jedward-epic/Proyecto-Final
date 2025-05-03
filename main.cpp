#include <iostream>
#include "heap.h"

int main() {
  return 0;
}



#include <iostream>
#include <iomanip>
#include <string>




using namespace std;


template<typename object>

class PriorityQueue 
{

    private :

        struct Tarea
        {
            string task ;
            int difficultad;
            char nota;
            int fecha;

            Tarea(string _tarea, int _difficultad = 0, char _nota = '\0', int _fecha = 0): task(_tarea), difficultad(_difficultad), nota(_nota), fecha(_fecha) {}

        };

        int SizeDelArreglo;
        int Conteo;
        object* array;

        //Funcion resize

        void _Insert(const object & x)
        {
            if (Conteo == array.size() - 1)
            {
                array.rezise();
            }

            int hueco = Conteo++;

            object copia = x;

            array[0] = move(copy);

            for (; x < array[hueco/2], hueco /= 2 )
            {
                array[hueco] =  move[conteo/2]
            }
            
            array[hueco] = move(array [0];)


        }




        void resize()
        {
            SizeDelArreglo *= 2;

            object* newarr = new object[SizeDelArreglo]; 

            int ctr = 0;

            for (auto e: array)
            {
                newarr[ctr] = e;
                ctr ++;
            }

            delete[] array;
            array = newarr;

        }

    public:

    // constructor
    PriorityQueue() 
    {
        int cantidadInicial = 10;
        array = new object[cantidadInicial];
        Conteo = 0;
    }

    ~PriorityQueue()
    {
        delete[] array;
    }

    


};


int main()
{
    string st, palabra;
    int cantidad = 0, arrsize = array.size();

    getline(cin,st );
    

    for (auto a: st)
    {
        
        palabra += a;

        if (a != ' ')
        {
            arr[cantidad] = palabra;
        }
        else 
        {
            cantidad++;
            palabra.clear();
            
        }

        if {cantidad = arr.size() - 1}
        {
            string* newarray[] =  rezise(arr, arrsize);
        }

        if arr = 
    }
    
    for (auto a: arr)
    {cout << a << endl;} 
    
    
    
    return 0;
}
