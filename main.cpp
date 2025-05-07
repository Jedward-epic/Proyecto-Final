#include <iostream>
#include <iomanip>
#include <string>
#include <bits/stdc++.h>
#include <vector>


/*
Big Five
- constructor                                       Done
- destructor                                        Done
- copy asssingment operrator                        Done
- copy construtor                                   Done
- move assigment operator                           Done
- move assigment constructor                        Done

struct Tarea:
- string loquehayquehacer                           Done
- int difficultad                                   Done
- char nota                                         Done
- int fecha                                         Done
- bool tareaCompletada                              Done


Funciones extras:
- Find                                              Done
- Insert                                            Done
- Delete                                                Jonathan
- Crear vector o arreglo de atreas completadas          Jonathan
- Prioridad                                         Done
- Crear arreglos 2D o vector de vectores para           Jedward
cada clase y poder sacar la nota
- Sacar mensaje de archivo positivo                     Jonathan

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
    int prioridad;
    char nota;
    int fecha;

    Tarea() : task(""), prioridad(0), nota('\0'), fecha(0) {}
    
    Tarea(string _tarea, int _prioridad = 0, char _nota = '\0', int _fecha = 0)
    {
        task = _tarea; 
        prioridad = _prioridad; 
        nota =_nota;
        fecha = _fecha;
    }

    Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha) {}

    Tarea& operator=(const Tarea& other) 
    {
        if (this != &other) 
        {
            task = other.task;
            prioridad = other.prioridad;
            nota = other.nota;
            fecha = other.fecha;
        }
        return *this;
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
        array.resize(5);
        Conteo = 0;
    }

    // destructor
    ~PriorityQueue() = default;


    PriorityQueue(const PriorityQueue& cpy)
    {
        Conteo = cpy.Conteo;
        array = copy(cpy.array);
    }

    // Move Constructor
    PriorityQueue(PriorityQueue&& other)
    {
        Conteo = other.Conteo;
        array = std::move(other.array);
        other.Conteo = 0;
    }

    // Move Assignment Operator
    PriorityQueue& operator=(PriorityQueue&& other)
    {
        if (this != &other)
        {
            Conteo = other.Conteo;
            array = std::move(other.array);
            other.Conteo = 0;
        }
        return *this;
    }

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
            for(int i = 1; i <= Conteo ; i++)  
            {
                if (array[i] == x)
                {
                    return true;
                }
                
            }
        
            return false;

        }

        // arreglar
        object find(const object &x)
        {
            if (!contain(x))
            {
                return object();
            }

            for(int i = 1; i <= Conteo; i++)  
            {
                if (array[i] == x)
                {
                    return array[i];
                }
                
            }

        }

        // Check if empty
        bool isEmpty() const {
            return Conteo == 0;
        }
    
        // View the top priority
        const object& findMin() const {
            return array[1]; // root of min-heap
        }
    

    


    private :


        int SizeDelArreglo;
        int Conteo;
        vector <object> array;
        
        //Funciones
    
        
        // copy function
        vector<object> copy (const vector<object>& oldarray)
        {
            vector <object> newarray;

            for (int i = 0; i < Conteo ; i++)
            {
                newarray.push_back(oldarray[i]);
            }

            return newarray;
        }

    

};

class CourseManager {
    public:

    void AddClass(const string& name) {
        classes.push_back(name);
    }

    void AddTaskToClass(const string& className, const Tarea& task) {
        for (auto& c: classes) {
            if (c.name == className) {
                c.task.insert(task);
                return;
            }
        }
    }

    private:
        struct ClassInfo {
            string name;
            PriorityQueue<Tarea> task;

            ClassInfo(const string& class_name) : name(class_name), task() {}
        };

        vector<ClassInfo> classes;
};


int main()
{
    cout << "hola";
    return 0;
}
