#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <set>
#include <map>
#include <cstdlib>

//ACUERDATE QUE ES MIN HEAP 
using namespace std;

struct Tarea
{
    string task;
    int dificultad;
    char nota;
    int fecha;
    bool tareaCompletada;
    int prioridad;
    
    
    Tarea(string _tarea = "", int _dificultad = 0, char _nota = '\0', int _fecha = 0, bool tarea_Completada = false, int _prioridad = 0)
    : task(_tarea), dificultad(_dificultad), nota(_nota), fecha(_fecha), tareaCompletada(tarea_Completada), prioridad(_prioridad) {}

    Tarea(const Tarea& other) : task(other.task), prioridad(other.prioridad), nota(other.nota), fecha(other.fecha), tareaCompletada(other.tareaCompletada), dificultad(other.dificultad) {}

    Tarea& operator=(const Tarea& other) 
    {
        if (this != &other) 
        {
            task = other.task;
            nota = other.nota;
            fecha = other.fecha;
            tareaCompletada = other.tareaCompletada;
            dificultad = other.dificultad;
            prioridad = other.prioridad;
        }
        return *this;
    }

    bool operator==(const Tarea& other) const 
    {
        if(task == other.task)
        {return true;}

        else 
        {return false;}
        
    }

    friend ostream& operator<<(ostream& out, const Tarea& t)
    {
        out << "Tarea: " << t.task << "\nDificultad: " << t.dificultad << "\nNota: " << t.nota << "\nFecha: " << t.fecha
            << "\nCompletada: " << (t.tareaCompletada ? "Sí" : "No") << "\nPrioridad: " << t.prioridad << "\n";
        return out;
    }
    
    // bool operator<(const Tarea& other) const 
    // {
    //     if (fecha == fecha.other)
    //     { 
    //         return dificultad < other.dificultad;
    //     }

    //     return (fecha < other.fecha);
    // }

    // bool operator>(const Tarea& other) const 
    // {
    //     if (fecha == fecha.other)
    //     { 
    //         return dificultad > other.dificultad;
    //     }

    //     return (fecha > other.fecha);
    // }

    bool operator<(const Tarea& other) const 
    {
        return (prioridad < other.prioridad);
    }

    bool operator>(const Tarea& other) const 
    {
        return (prioridad > other.prioridad);
    }

};

template<typename object>
class PriorityQueue 
{
    
    public:

        // Constructor
        PriorityQueue() 
        {
            array.resize(5);
            SizeDelArreglo = 5;
            Conteo = 0;
        }

        // Destructor
        ~PriorityQueue() = default;

        // Copy Constructor
        PriorityQueue(const PriorityQueue& cpy)
        {
            Conteo = cpy.Conteo;
            array = cpy.array;
            SizeDelArreglo = cpy.SizeDelArreglo;
        }

        // Move Constructor
        PriorityQueue(PriorityQueue&& other)
        {
            Conteo = other.Conteo;
            array = std::move(other.array);
            other.Conteo = 0;
            SizeDelArreglo = other.SizeDelArreglo;
        }

        // Move Assignment Operator
        PriorityQueue& operator=(PriorityQueue&& other)
        {
            if (this != &other)
            {
                SizeDelArreglo = other.SizeDelArreglo;
                Conteo = other.Conteo;
                array = std::move(other.array);
                other.Conteo = 0;
            }
            return *this;
        }

        void insertar(map<string, set<Tarea>> clases)
        {
            Tarea valornuevo;
            string clase;

            cout << "¿Cuantas tareas desea agregar?: ";
            int cantidad;
            cin >> cantidad;
            cin.ignore();

            for (int i = 0; i < cantidad; ++i) {
                cout << "\n--- Tarea #" << (i + 1) << " ---\n";

            cout << "\nInserte detalles de la tarea porfavor:\n " << endl;

            cout << "¿Para que clase es esta tarea?: ";
            getline(cin, clase);

            cout << "Diga el nombre de la tarea: ";
            getline(cin, valornuevo.task);

            cout << "Diga la dificultad de la Tarea: ";
            cin >> valornuevo.dificultad;
            cin.ignore();

            cout << "Diga cuantos dias faltan para la entrega de la tarea: ";
            cin >> valornuevo.fecha;
            cin.ignore();

            valornuevo.prioridad = (valornuevo.fecha * 100) + valornuevo.dificultad;

            insert(valornuevo);

            clases[clase].insert(valornuevo);
        }
    }

        
        void insert(const object &x) 
        {

            if( Conteo == SizeDelArreglo - 1) 
            {
                array.resize(array.size() * 2);
                SizeDelArreglo *= 2;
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

        //saber si el arreglo tiene el elemento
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


        // Delete min copia el primer elemento y lo saca del vector y lo devuelve
        // mezcla entre find min y delete min
        object deleteMin()
        {
            if( isEmpty( ) )
            {
                throw runtime_error("No hay mas elementos");
            }

            object minitem = array[1];

            array[1] = std::move(array[Conteo--]);
            PercolateDown( 1 );

            return (minitem);
        }

        // verificar si esta vacio el arreglo
        bool isEmpty() const 
        {
            if (Conteo == 0)
            {return true;}
            
            else 
            {return false;}
        }
        
        void deleteElement(const object &x) 
        {
            for (int i = 1; i <= Conteo; ++i) 
            {
                if (array[i] == x) {
                    array[i] = std::move(array[Conteo--]);
                    PercolateDown(i);
                    return;
                }
            }
            cout << "Tarea no encontrada." << endl;
        }

        void printQueueOrdenado() 
        {
            PriorityQueue<object> copia = *this;

            while (!copia.isEmpty()) 
            {
                cout << copia.deleteMin() << endl;
            }
        }

        auto extractQueueOrdenado() 
        {
            PriorityQueue<object> copia = *this;
            vector<Tarea> ordered;
            while (!copia.isEmpty()) 
            {
                ordered.push_back(copia.deleteMin());
            }

            return ordered;
        }
        
        void mostrarMenu() {
            cout << "\n========= MENU DE TAREAS =========" << endl;
            cout << "1. Agregar tarea" << endl;
            cout << "2. Mostrar tareas por clase" << endl;
            cout << "3. Marcar tarea como completada" << endl;
            cout << "4. Salir" << endl;
            cout << "Seleccione una opcion: ";
        }

    private :

        int SizeDelArreglo;
        int Conteo;
        vector<object> array;
        map<string,set<string>> cursos;

        void PercolateDown(int hole) 
        {
            object tmp = std::move(array[hole]);
            int child;

            for(; hole * 2 <= Conteo; hole = child) 
            {
                child = hole * 2; 

                if (child != Conteo && array[child + 1] < array[child])
                {  
                    ++child;
                }
            
                if (array[child] < tmp)
                {
                    array[hole] = std::move(array[child]);
                }

                else
                {
                    break;
                } 
            } 

            array[hole] = std::move(tmp);
        }

};

int main()
{
    int opcion;
    char find;
    int cant_Tareas;

    PriorityQueue<Tarea> pq;
    map<string, set<Tarea>> clases;

    do {
        pq.mostrarMenu();
        cin >> opcion;
        cin.ignore();

        switch(opcion) {
            case 1:
                pq.insertar(clases);
                break;
            case 2:
                pq.printQueueOrdenado();
                break;
            case 4:
                cout << "Gracias por usar el sistema de tareas. ¡Hasta luego!" << endl;
                break;
    
        vector<Tarea> tareasOrdenadas = pq.extractQueueOrdenado();
        pq.printQueueOrdenado();
        
        
        Tarea buscar;
        
        cout << "Deseas buscar una tarea? (y/n)";
        cin >> find;
        
        if (find == 'y') {
            cout << "Ingresa el nombre de la tarea que quieres buscar: ";
            getline(cin, buscar.task);

            if (pq.contain(buscar)) 
                {
                cout << "La tarea esta en la lista." << endl;
                }
            else
                {
                cout << "La tarea NO esta en la lista." << endl;
                }

            find = 'n';
        }


        // cout << "¿La tarea está completada? (1 = Sí, 0 = No): ";
        // cin >> valornuevo.tareaCompletada;
        // cin.ignore();

        // cout << "Nota estimada (A, B, C...): ";
        // cin >> valornuevo.nota;
        // cin.ignore();
        }

    } while (opcion != 4);
    
    return 0;
}
