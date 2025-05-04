#include <iostream>
#include <iomanip>
#include <string>
#include <bits/stdc++.h>


/*
Big Five
- constructor                                       Done
- destructor                                        Done
- copy asssingment operrator                        Jonathan
- copy construtor                                   Jonathan
- move assigment operator                           Jedward
- move assigment constructor                        Jedward

struct Tarea:
- string loquehayquehacer                           Done
- int difficultad                                   Done
- char nota                                         Done
- int fecha                                         Done
- bool tareaCompletada                              Done


Funciones extras:
- Find                                              Jonathan
- Insert                                            Jedward
- Delete                                            Jonathan
- Crear vector o arreglo de atreas completadas      Jonathan
- Prioridad                                         Jedward
- Crear arreglos 2D o vector de vectores para       Jedward
cada clase y poder sacar la nota
- Sacar mensaje de archivo positivo                 Jonathan

variables globales:                                 Done

- Vector                                            Done
- el contador de elementos                          Done
- size del arreglo                                  Done


*/

//ACUERDATE QUE ES MIN HEAP 
using namespace std;



struct Tarea
{
    string task ;
    int difficultad;
    char nota;
    int fecha;

    Tarea(string _tarea, int _difficultad = 0, char _nota = '\0', int _fecha = 0)
    {
        task = _tarea; 
        difficultad =_difficultad; 
        nota =_nota;
        fecha = _fecha;
    }

    bool operator<(const Tarea& other) const 
    {
        int accum = (10 - prioridad) + fecha;
        int accum_other = (10 - other.prioridad) + other.fecha;

        if (accum > accum_other)
        {return true;} 

        else
        {return false;}
    }

    bool operator>(const Tarea& other) const 
    {
        int accum = (10 - prioridad) + fecha;
        int accum_other = (10 - other.prioridad) + other.fecha;

        if (accum < accum_other)
        {return true;}

        else 
        {return false;}
    }

    bool operator==(const Tarea& other) const 
    {
        int accum = (10 - prioridad) + fecha;
        int accum_other = (10 - other.prioridad) + other.fecha;

        if (accum == accum_other)
        {return true;}

        else
        {return false;}
        
    }
};


template<typename object>
class PriorityQueue 
{
    public:

    // constructor
    PriorityQueue() 
    {
        int cantidadInicial = 10;
        array = new object[cantidadInicial];
        Conteo = 0;
    }

    // destructor
    ~PriorityQueue()
    {
        delete[] array;
    }

    private :


        int SizeDelArreglo;
        int Conteo;
        vector<object> array;
        
        //Funciones
    
        void insert(const object &x) 
        {

            if( Conteo == SizeDelArreglo - 1) 
            {
                array.resize(array.size() * 2);
            }
    
            // Percolate up
            int hole = ++Conteo;
            object copy = x;
    
            array[0] = std::move(copy);

            for(; x < array[hole / 2]; hole /= 2) 
            {
                array[hole] = std::move(array[hole / 2]);
            }

            array[hole] = std::move(array[0]);
        }



        bool contain(const object &x)
        {
            for(int i = 0; i <= Conteo - 1; i++)  
            {
                if (array[i] == x)
                {
                    return true;
                }
                
            }
        
            return false;

        }

        // arreglar
        Tarea find(const object &x,  const object* & arr, int size )
        {
            if (!contain(x, arr, size))
            {return Tarea();}

            for(int i = 0; i <=size - 1; i++)  
            {
                if (arr[i] == x)
                {
                    return arr[i];
                }
                
            }

        }

        // copy function
        object* copy (object * array,int size)
        {
            object* newarray = new object [size];
            for (int i = 0; i < size ; i++)
            {
                newarray [i] = array[i];
            }

            return newarray;
        }

    

};


int main()
{

    cout << "hola" << endl;
    return 0;
}
